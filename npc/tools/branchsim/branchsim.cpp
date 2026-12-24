#include <algorithm>
#include <cctype>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <limits>
#include <sstream>
#include <string>
#include <vector>

// ==================== ANSI 终端配色（对齐 cachesim 风格） ====================
static bool g_use_color = true;
static inline const char *col(const char *code) { return g_use_color ? code : ""; }

#define C_RESET  col("\033[0m")
#define C_ACCENT col("\033[38;5;74m")
#define C_TITLE  col("\033[1;38;5;81m")
#define C_SEC    col("\033[1;38;5;75m")
#define C_RULE   col("\033[38;5;239m")
#define C_LABEL  col("\033[38;5;249m")
#define C_TEXT   col("\033[38;5;254m")
#define C_BOLD   col("\033[1;38;5;255m")
#define C_MUTED  col("\033[38;5;244m")
#define C_GREEN  col("\033[1;38;5;114m")
#define C_AMBER  col("\033[1;38;5;221m")
#define C_RED    col("\033[1;38;5;203m")

// ==================== 基础辅助函数 ====================
static inline bool is_pow2(uint32_t x) { return x != 0 && (x & (x - 1)) == 0; }

static inline uint32_t log2_u32(uint32_t x) {
    uint32_t r = 0;
    while ((1u << r) < x) r++;
    return r;
}

static std::string fmt_u64(uint64_t val) {
    std::string raw = std::to_string(val);
    std::string out;
    out.reserve(raw.size() + raw.size() / 3);
    for (size_t i = 0; i < raw.size(); i++) {
        if (i > 0 && (raw.size() - i) % 3 == 0) out.push_back(',');
        out.push_back(raw[i]);
    }
    return out;
}

static std::string basename_of(const std::string &path) {
    size_t pos = path.find_last_of("/\\");
    return (pos == std::string::npos) ? path : path.substr(pos + 1);
}

static int u8_width(const std::string &s) {
    int w = 0;
    const unsigned char *p = reinterpret_cast<const unsigned char *>(s.c_str());
    while (*p) {
        uint32_t cp = 0;
        if (*p < 0x80) { cp = *p++; }
        else if ((*p & 0xE0) == 0xC0 && p[1]) { cp = ((*p & 0x1Fu) << 6) | (p[1] & 0x3Fu); p += 2; }
        else if ((*p & 0xF0) == 0xE0 && p[1] && p[2]) { cp = ((*p & 0x0Fu) << 12) | ((p[1] & 0x3Fu) << 6) | (p[2] & 0x3Fu); p += 3; }
        else if ((*p & 0xF8) == 0xF0 && p[1] && p[2] && p[3]) { cp = ((*p & 0x07u) << 18) | ((p[1] & 0x3Fu) << 12) | ((p[2] & 0x3Fu) << 6) | (p[3] & 0x3Fu); p += 4; }
        else { p++; continue; }
        w += (cp >= 0x2E80u) ? 2 : 1;
    }
    return w;
}

static std::string pad_l(const std::string &s, int width) {
    int pad = width - u8_width(s);
    return (pad > 0) ? (s + std::string((size_t)pad, ' ')) : s;
}

static std::string pad_r(const std::string &s, int width) {
    int pad = width - u8_width(s);
    return (pad > 0) ? (std::string((size_t)pad, ' ') + s) : s;
}

static std::vector<std::string> split_csv(const std::string &s) {
    std::vector<std::string> res;
    std::stringstream ss(s);
    std::string item;
    while (std::getline(ss, item, ',')) {
        if (!item.empty()) res.push_back(item);
    }
    return res;
}

static void print_rule(int w = 112) {
    std::cout << C_RULE;
    for (int i = 0; i < w; i++) std::cout << "─";
    std::cout << C_RESET << "\n";
}

static void print_heavy_rule(int w = 112) {
    std::cout << C_ACCENT;
    for (int i = 0; i < w; i++) std::cout << "━";
    std::cout << C_RESET << "\n";
}

// ==================== RISC-V 控制流事件数据结构 ====================
enum class CFType : uint8_t {
    BRANCH    = 0, // B-type conditional branch
    JAL       = 1, // J-type unconditional direct jump (non-call)
    JAL_CALL  = 2, // JAL with rd in {x1, x5}
    JALR_RET  = 3, // JALR with !rd_link && rs1_link
    JALR_CALL = 4, // JALR with rd_link && (!rs1_link || rd == rs1)
    JALR_CORO = 5, // JALR with rd_link && rs1_link && rd != rs1 (pop then push)
    JALR_IND  = 6  // JALR with !rd_link && !rs1_link (indirect jump / switch table)
};

struct BranchEvent {
    uint32_t pc;
    uint32_t target;       // 实际跳转目标（Not-Taken 时为静态分支目标，Taken 时为 next_pc）
    uint32_t next_pc;      // 实际次态 PC
    CFType   type;
    bool     taken;
    bool     is_backward;  // 仅 BRANCH 有意义：B-imm < 0
};

struct TraceData {
    std::string              name;
    std::string              path;
    double                   weight      = 1.0;
    uint64_t                 total_insts = 0; // 已提交总指令数（用于 MPKI 和 CPI 计算）
    std::vector<BranchEvent> events;

    // 预统计摘要
    uint64_t n_branch    = 0;
    uint64_t n_br_taken  = 0;
    uint64_t n_br_back   = 0;
    uint64_t n_br_back_t = 0;
    uint64_t n_br_fwd    = 0;
    uint64_t n_br_fwd_t  = 0;
    uint64_t n_jal       = 0;
    uint64_t n_jalr_ret  = 0;
    uint64_t n_jalr_oth  = 0;
};

static inline int32_t decode_b_imm(uint32_t inst) {
    uint32_t raw = (((inst >> 31) & 0x1u) << 12) |
                   (((inst >> 7)  & 0x1u) << 11) |
                   (((inst >> 25) & 0x3fu) << 5) |
                   (((inst >> 8)  & 0xfu) << 1);
    if (raw & (1u << 12)) raw |= ~0x1fffu;
    return (int32_t)raw;
}

static inline int32_t decode_j_imm(uint32_t inst) {
    uint32_t raw = (((inst >> 31) & 0x1u) << 20) |
                   (((inst >> 12) & 0xffu) << 12) |
                   (((inst >> 20) & 0x1u) << 11) |
                   (((inst >> 21) & 0x3ffu) << 1);
    if (raw & (1u << 20)) raw |= ~0x1fffffu;
    return (int32_t)raw;
}

static inline bool is_link_reg(uint32_t r) {
    return (r == 1u || r == 5u);
}

static bool decode_cf_event(uint32_t pc, uint32_t inst, uint32_t next_pc, BranchEvent &ev) {
    uint32_t opcode = inst & 0x7fu;
    if (opcode == 0x63u) {
        int32_t imm = decode_b_imm(inst);
        uint32_t static_tgt = pc + (uint32_t)imm;
        bool taken = (next_pc != pc + 4u);
        // 排除异常打断（如中断/trap 导致的非分支跳转）
        if (taken && next_pc != static_tgt) return false;
        ev.pc          = pc;
        ev.target      = static_tgt;
        ev.next_pc     = next_pc;
        ev.type        = CFType::BRANCH;
        ev.taken       = taken;
        ev.is_backward = (imm < 0);
        return true;
    } else if (opcode == 0x6fu) {
        int32_t imm = decode_j_imm(inst);
        uint32_t rd = (inst >> 7) & 0x1fu;
        uint32_t static_tgt = pc + (uint32_t)imm;
        if (next_pc != static_tgt) return false;
        ev.pc          = pc;
        ev.target      = next_pc;
        ev.next_pc     = next_pc;
        ev.type        = is_link_reg(rd) ? CFType::JAL_CALL : CFType::JAL;
        ev.taken       = true;
        ev.is_backward = (imm < 0);
        return true;
    } else if (opcode == 0x67u) {
        uint32_t rd  = (inst >> 7)  & 0x1fu;
        uint32_t rs1 = (inst >> 15) & 0x1fu;
        bool rdl  = is_link_reg(rd);
        bool rs1l = is_link_reg(rs1);
        CFType t = CFType::JALR_IND;
        if (!rdl && rs1l)               t = CFType::JALR_RET;
        else if (rdl && !rs1l)          t = CFType::JALR_CALL;
        else if (rdl && rs1l && rd != rs1) t = CFType::JALR_CORO;
        else if (rdl && rs1l && rd == rs1) t = CFType::JALR_CALL;
        ev.pc          = pc;
        ev.target      = next_pc;
        ev.next_pc     = next_pc;
        ev.type        = t;
        ev.taken       = true;
        ev.is_backward = (next_pc < pc);
        return true;
    }
    return false;
}

static void summarize_trace(TraceData &td) {
    td.n_branch = td.n_br_taken = td.n_br_back = td.n_br_back_t = 0;
    td.n_br_fwd = td.n_br_fwd_t = td.n_jal = td.n_jalr_ret = td.n_jalr_oth = 0;
    for (const auto &ev : td.events) {
        if (ev.type == CFType::BRANCH) {
            td.n_branch++;
            if (ev.taken) td.n_br_taken++;
            if (ev.is_backward) {
                td.n_br_back++;
                if (ev.taken) td.n_br_back_t++;
            } else {
                td.n_br_fwd++;
                if (ev.taken) td.n_br_fwd_t++;
            }
        } else if (ev.type == CFType::JAL || ev.type == CFType::JAL_CALL) {
            td.n_jal++;
        } else if (ev.type == CFType::JALR_RET || ev.type == CFType::JALR_CORO) {
            td.n_jalr_ret++;
        } else {
            td.n_jalr_oth++;
        }
    }
    if (td.total_insts == 0) {
        // 若输入 trace 未携带总指令数，回退为控制流事件数（提示 MPKI/CPI 将按事件数计）
        td.total_insts = td.events.size();
    }
}

// ==================== ELF 镜像读取器（用于 pc_trace + elf 模式） ====================
struct ElfSegment {
    uint32_t             vaddr;
    std::vector<uint8_t> data;
};

struct ElfImage {
    std::vector<ElfSegment> segs;

    bool load(const std::string &path) {
        std::ifstream fin(path, std::ios::binary);
        if (!fin) {
            std::cerr << "[Error] Cannot open ELF file: " << path << "\n";
            return false;
        }
        uint8_t ehdr[52];
        fin.read(reinterpret_cast<char *>(ehdr), 52);
        if (fin.gcount() < 52 || ehdr[0] != 0x7f || ehdr[1] != 'E' || ehdr[2] != 'L' || ehdr[3] != 'F') {
            std::cerr << "[Error] Not a valid ELF file: " << path << "\n";
            return false;
        }
        if (ehdr[4] != 1) {
            std::cerr << "[Error] Only 32-bit ELF (RV32) is supported: " << path << "\n";
            return false;
        }
        auto rd32 = [](const uint8_t *p) -> uint32_t {
            return (uint32_t)p[0] | ((uint32_t)p[1] << 8) | ((uint32_t)p[2] << 16) | ((uint32_t)p[3] << 24);
        };
        auto rd16 = [](const uint8_t *p) -> uint16_t {
            return (uint16_t)((uint16_t)p[0] | ((uint16_t)p[1] << 8));
        };
        uint32_t phoff     = rd32(ehdr + 28);
        uint16_t phentsize = rd16(ehdr + 42);
        uint16_t phnum     = rd16(ehdr + 44);

        segs.clear();
        for (uint16_t i = 0; i < phnum; i++) {
            uint8_t ph[32];
            fin.seekg((std::streamoff)(phoff + (uint32_t)i * phentsize));
            fin.read(reinterpret_cast<char *>(ph), 32);
            if (fin.gcount() < 32) break;
            uint32_t p_type   = rd32(ph + 0);
            uint32_t p_offset = rd32(ph + 4);
            uint32_t p_vaddr  = rd32(ph + 8);
            uint32_t p_filesz = rd32(ph + 16);
            if (p_type == 1u && p_filesz > 0) {
                ElfSegment seg;
                seg.vaddr = p_vaddr;
                seg.data.resize(p_filesz);
                fin.seekg((std::streamoff)p_offset);
                fin.read(reinterpret_cast<char *>(seg.data.data()), (std::streamsize)p_filesz);
                segs.push_back(std::move(seg));
            }
        }
        if (segs.empty()) {
            std::cerr << "[Error] ELF has no PT_LOAD segments: " << path << "\n";
            return false;
        }
        return true;
    }

    bool read_inst(uint32_t pc, uint32_t &inst) const {
        for (const auto &s : segs) {
            if (pc >= s.vaddr && (uint64_t)(pc - s.vaddr) + 4ull <= s.data.size()) {
                size_t off = (size_t)(pc - s.vaddr);
                const uint8_t *p = s.data.data() + off;
                inst = (uint32_t)p[0] | ((uint32_t)p[1] << 8) |
                       ((uint32_t)p[2] << 16) | ((uint32_t)p[3] << 24);
                return true;
            }
        }
        return false;
    }
};

// ==================== Trace 加载器（支持 BTRC / TXT / PC+ELF） ====================
enum class TraceFormat { AUTO, BTRACE, TXT, PC_ELF };

struct BtraceHeader {
    char     magic[4];
    uint32_t version;
    uint64_t total_insts;
};

struct BtraceRec {
    uint32_t pc;
    uint32_t inst;
    uint32_t next_pc;
};

static bool load_trace_spec(const std::string &spec,
                            const std::string &default_elf,
                            TraceFormat fmt,
                            uint64_t limit,
                            TraceData &out) {
    // 语法支持: path[@elf_path][:weight]
    std::string rest = spec;
    double weight = 1.0;

    // 1. 解析末尾 :weight（兼容 Windows 盘符）
    size_t colon = rest.rfind(':');
    if (colon != std::string::npos && colon > 1 && colon + 1 < rest.size()) {
        std::string tail = rest.substr(colon + 1);
        bool all_num = true;
        for (char c : tail) {
            if (!std::isdigit((unsigned char)c) && c != '.') { all_num = false; break; }
        }
        if (all_num) {
            rest = rest.substr(0, colon);
            weight = std::stod(tail);
            if (weight <= 0.0) weight = 1.0;
        }
    }

    // 2. 解析 path@elf_path
    std::string path = rest;
    std::string elf_path = default_elf;
    size_t at = rest.find('@');
    if (at != std::string::npos) {
        path     = rest.substr(0, at);
        elf_path = rest.substr(at + 1);
    }

    out = TraceData{};
    out.path   = path;
    out.name   = basename_of(path);
    out.weight = weight;

    // 3. 检测文件格式
    TraceFormat actual_fmt = fmt;
    if (actual_fmt == TraceFormat::AUTO) {
        if (!elf_path.empty()) {
            actual_fmt = TraceFormat::PC_ELF;
        } else {
            std::ifstream fin(path, std::ios::binary);
            if (!fin) {
                std::cerr << "[Error] Cannot open trace: " << path << "\n";
                return false;
            }
            char magic[4] = {};
            fin.read(magic, 4);
            if (fin.gcount() == 4 && std::memcmp(magic, "BTRC", 4) == 0) {
                actual_fmt = TraceFormat::BTRACE;
            } else {
                actual_fmt = TraceFormat::TXT;
            }
        }
    }

    if (actual_fmt == TraceFormat::BTRACE) {
        std::ifstream fin(path, std::ios::binary | std::ios::ate);
        if (!fin) { std::cerr << "[Error] Cannot open btrace: " << path << "\n"; return false; }
        std::streamsize sz = fin.tellg();
        if (sz < (std::streamsize)sizeof(BtraceHeader)) {
            std::cerr << "[Error] Btrace file too small: " << path << "\n";
            return false;
        }
        fin.seekg(0);
        BtraceHeader hdr{};
        fin.read(reinterpret_cast<char *>(&hdr), sizeof(hdr));
        if (std::memcmp(hdr.magic, "BTRC", 4) != 0 || hdr.version != 1u) {
            std::cerr << "[Error] Invalid BTRC header in: " << path << "\n";
            return false;
        }
        uint64_t rec_cnt = (uint64_t)(sz - (std::streamsize)sizeof(hdr)) / sizeof(BtraceRec);
        if (limit > 0 && rec_cnt > limit) rec_cnt = limit;

        std::vector<BtraceRec> recs((size_t)rec_cnt);
        if (rec_cnt > 0) {
            fin.read(reinterpret_cast<char *>(recs.data()), (std::streamsize)(rec_cnt * sizeof(BtraceRec)));
        }
        out.events.reserve((size_t)rec_cnt);
        for (const auto &r : recs) {
            BranchEvent ev{};
            if (decode_cf_event(r.pc, r.inst, r.next_pc, ev)) {
                out.events.push_back(ev);
            }
        }
        out.total_insts = hdr.total_insts;
        if (limit > 0 && hdr.total_insts > 0) {
            uint64_t full_cnt = (uint64_t)(sz - (std::streamsize)sizeof(hdr)) / sizeof(BtraceRec);
            if (full_cnt > 0) {
                out.total_insts = (uint64_t)((double)hdr.total_insts * ((double)rec_cnt / (double)full_cnt));
            }
        }
    } else if (actual_fmt == TraceFormat::PC_ELF) {
        if (elf_path.empty()) {
            std::cerr << "[Error] PC+ELF mode requires --elf <file> or trace@elf syntax.\n";
            return false;
        }
        ElfImage elf;
        if (!elf.load(elf_path)) return false;

        std::ifstream fin(path, std::ios::binary | std::ios::ate);
        if (!fin) { std::cerr << "[Error] Cannot open PC trace: " << path << "\n"; return false; }
        std::streamsize sz = fin.tellg();
        if (sz < 8 || (sz % 4) != 0) {
            std::cerr << "[Error] Invalid PC trace size: " << path << "\n";
            return false;
        }
        uint64_t n_pcs = (uint64_t)sz / 4;
        if (limit > 0 && n_pcs > limit) n_pcs = limit;

        std::vector<uint32_t> pcs((size_t)n_pcs);
        fin.seekg(0);
        fin.read(reinterpret_cast<char *>(pcs.data()), (std::streamsize)(n_pcs * 4));

        out.events.reserve((size_t)(n_pcs / 4));
        uint64_t miss_pc = 0;
        uint64_t bad_jmp = 0;
        for (size_t i = 0; i + 1 < pcs.size(); i++) {
            uint32_t pc = pcs[i];
            uint32_t next_pc = pcs[i + 1];
            uint32_t inst = 0;
            if (!elf.read_inst(pc, inst)) {
                miss_pc++;
                continue;
            }
            uint32_t op = inst & 0x7fu;
            if (op == 0x63u || op == 0x6fu || op == 0x67u) {
                BranchEvent ev{};
                if (decode_cf_event(pc, inst, next_pc, ev)) {
                    out.events.push_back(ev);
                } else {
                    bad_jmp++;
                }
            } else if (next_pc != pc + 4u && op != 0x73u) {
                bad_jmp++;
            }
        }
        out.total_insts = n_pcs;
        if (miss_pc > 0 || bad_jmp > 0) {
            std::cerr << C_AMBER << "[Warning] " << out.name
                      << ": ELF mismatch check (miss_pc=" << miss_pc
                      << ", bad_jmp=" << bad_jmp
                      << "). Ensure ELF matches the trace or use NPC -B btrace!"
                      << C_RESET << "\n";
        }
    } else {
        // TXT 模式：支持两种格式
        // 1) 三列十六进制: "<pc> <inst> <next_pc>"
        // 2) NEMU itrace:  "0x80000000: 00 00 02 97 ..."（自动用下一行 PC 作为 next_pc）
        std::ifstream fin(path);
        if (!fin) { std::cerr << "[Error] Cannot open text trace: " << path << "\n"; return false; }

        struct RawLine { uint32_t pc; uint32_t inst; uint32_t next_pc; bool has_next; };
        std::vector<RawLine> lines;
        std::string line;
        while (std::getline(fin, line)) {
            const char *p = line.c_str();
            while (*p && std::isspace((unsigned char)*p)) p++;
            if (*p == '\0' || *p == '#' || (p[0] == '/' && p[1] == '/')) continue;

            // 检测 NEMU itrace 格式: "0x80000000: xx xx xx xx"
            const char *colon_pos = std::strchr(p, ':');
            if (colon_pos != nullptr) {
                char *endp = nullptr;
                uint32_t pc = (uint32_t)std::strtoul(p, &endp, 16);
                if (endp == p) continue;
                const char *q = colon_pos + 1;
                unsigned int b[4] = {};
                int got = std::sscanf(q, " %x %x %x %x", &b[0], &b[1], &b[2], &b[3]);
                if (got == 4 && b[0] <= 0xff && b[1] <= 0xff && b[2] <= 0xff && b[3] <= 0xff) {
                    // NEMU RISC-V itrace 按大端字节序打印 (inst[3] inst[2] inst[1] inst[0])
                    uint32_t inst = (b[0] << 24) | (b[1] << 16) | (b[2] << 8) | b[3];
                    lines.push_back({pc, inst, 0, false});
                } else if (got >= 1) {
                    lines.push_back({pc, (uint32_t)b[0], 0, false});
                }
            } else {
                unsigned int v0 = 0, v1 = 0, v2 = 0;
                int got = std::sscanf(p, "%x %x %x", &v0, &v1, &v2);
                if (got == 3) {
                    lines.push_back({v0, v1, v2, true});
                } else if (got == 2) {
                    lines.push_back({v0, v1, 0, false});
                }
            }
            if (limit > 0 && lines.size() >= limit) break;
        }

        out.events.reserve(lines.size() / 4 + 1);
        for (size_t i = 0; i < lines.size(); i++) {
            uint32_t npc = lines[i].has_next ? lines[i].next_pc
                                             : ((i + 1 < lines.size()) ? lines[i + 1].pc : (lines[i].pc + 4u));
            BranchEvent ev{};
            if (decode_cf_event(lines[i].pc, lines[i].inst, npc, ev)) {
                out.events.push_back(ev);
            }
        }
        out.total_insts = lines.size();
    }

    summarize_trace(out);
    if (out.events.empty()) {
        std::cerr << "[Error] Trace contains 0 branch/jump events: " << path << "\n";
        return false;
    }
    return true;
}

// ==================== 分支预测器配置与硬件位宽模型 ====================
enum class DirAlgo {
    NT,         // Always Not-Taken (无预测基线)
    AT,         // Always Taken
    BTFNT,      // Static Backward-Taken Forward-Not-Taken
    BIMODAL_1B, // 1-bit 饱和/历史计数器表
    BIMODAL_2B, // 2-bit 饱和计数器表 (PHT)
    GSHARE,     // GHR XOR PC -> 2-bit PHT
    GSELECT,    // GHR concat PC -> 2-bit PHT
    LOCAL,      // 两级局部历史 LHT + 2-bit PHT
    TOURNAMENT  // 竞争混合预测器 (Bimodal + GShare + 2-bit Choice)
};

enum class TargetMode {
    IDEAL,      // 理想目标（隔离评估方向预测准确率；RAS 仍用于 JALR 返回）
    PREDECODE,  // 零 BTB 预译码（B/JAL 直接算目标，JALR 用 RAS；可配 taken_penalty）
    BTB         // 真实 IF 级 BTB + 可选 RAS（0-bubble 命中，未命中则冲刷）
};

static const char *algo_name(DirAlgo a) {
    switch (a) {
        case DirAlgo::NT:         return "NT";
        case DirAlgo::AT:         return "AT";
        case DirAlgo::BTFNT:      return "BTFNT";
        case DirAlgo::BIMODAL_1B: return "1bit";
        case DirAlgo::BIMODAL_2B: return "2bit";
        case DirAlgo::GSHARE:     return "GShare";
        case DirAlgo::GSELECT:    return "GSelect";
        case DirAlgo::LOCAL:      return "Local";
        case DirAlgo::TOURNAMENT: return "Tourn";
    }
    return "Unknown";
}

static bool parse_algo(const std::string &s, DirAlgo &out) {
    std::string low;
    for (char c : s) low.push_back((char)std::tolower((unsigned char)c));
    if (low == "nt" || low == "not-taken")             { out = DirAlgo::NT;         return true; }
    if (low == "at" || low == "taken")                 { out = DirAlgo::AT;         return true; }
    if (low == "btfnt" || low == "static")             { out = DirAlgo::BTFNT;      return true; }
    if (low == "1bit" || low == "1b")                  { out = DirAlgo::BIMODAL_1B; return true; }
    if (low == "2bit" || low == "2b" || low == "bimodal") { out = DirAlgo::BIMODAL_2B; return true; }
    if (low == "gshare")                               { out = DirAlgo::GSHARE;     return true; }
    if (low == "gselect")                              { out = DirAlgo::GSELECT;    return true; }
    if (low == "local" || low == "lht")                { out = DirAlgo::LOCAL;      return true; }
    if (low == "tournament" || low == "tourn" || low == "hybrid") { out = DirAlgo::TOURNAMENT; return true; }
    return false;
}

static const char *tmode_name(TargetMode m) {
    switch (m) {
        case TargetMode::IDEAL:     return "IDEAL";
        case TargetMode::PREDECODE: return "PREDEC";
        case TargetMode::BTB:       return "BTB";
    }
    return "?";
}

static bool parse_tmode(const std::string &s, TargetMode &out) {
    std::string low;
    for (char c : s) low.push_back((char)std::tolower((unsigned char)c));
    if (low == "ideal")                        { out = TargetMode::IDEAL;     return true; }
    if (low == "predecode" || low == "predec") { out = TargetMode::PREDECODE; return true; }
    if (low == "btb")                          { out = TargetMode::BTB;       return true; }
    return false;
}

struct PredictorConfig {
    DirAlgo    algo        = DirAlgo::GSHARE;
    TargetMode target_mode = TargetMode::BTB;
    uint32_t   pht_entries = 64;   // 方向表项数 (2^k)
    uint32_t   ghr_bits    = 0;    // 0 = 自动取 log2(pht_entries)
    uint32_t   lht_entries = 32;   // 局部历史表项数 (LOCAL 用)
    uint32_t   btb_entries = 32;   // BTB 总项数 (0 = 无 BTB)
    uint32_t   btb_ways    = 1;    // BTB 相联度 (1=直映, 2/4=组相联 LRU)
    uint32_t   ras_depth   = 4;    // 返回地址栈深度 (0=无 RAS)

    bool is_static_dir() const {
        return algo == DirAlgo::NT || algo == DirAlgo::AT || algo == DirAlgo::BTFNT;
    }

    uint32_t eff_ghr_bits() const {
        if (algo != DirAlgo::GSHARE && algo != DirAlgo::GSELECT && algo != DirAlgo::TOURNAMENT) return 0;
        uint32_t pht_log = (pht_entries > 1) ? log2_u32(pht_entries) : 1;
        if (ghr_bits > 0) return std::min(ghr_bits, 20u);
        if (algo == DirAlgo::GSELECT) return std::max(1u, pht_log / 2);
        return pht_log;
    }

    uint32_t eff_lhr_bits() const {
        if (algo != DirAlgo::LOCAL) return 0;
        return (pht_entries > 1) ? std::min(log2_u32(pht_entries), 12u) : 1u;
    }

    bool valid() const {
        if (!is_static_dir() && !is_pow2(pht_entries)) return false;
        if (algo == DirAlgo::LOCAL && !is_pow2(lht_entries)) return false;
        if (target_mode == TargetMode::BTB && algo != DirAlgo::NT) {
            if (btb_entries > 0) {
                if (!is_pow2(btb_entries) || !is_pow2(btb_ways) || btb_entries < btb_ways) return false;
            }
        }
        return true;
    }

    uint64_t dir_bits() const {
        switch (algo) {
            case DirAlgo::NT:
            case DirAlgo::AT:
            case DirAlgo::BTFNT:      return 0;
            case DirAlgo::BIMODAL_1B: return (uint64_t)pht_entries * 1ull;
            case DirAlgo::BIMODAL_2B: return (uint64_t)pht_entries * 2ull;
            case DirAlgo::GSHARE:
            case DirAlgo::GSELECT:    return (uint64_t)pht_entries * 2ull + eff_ghr_bits();
            case DirAlgo::LOCAL:      return (uint64_t)lht_entries * eff_lhr_bits() + (uint64_t)pht_entries * 2ull;
            case DirAlgo::TOURNAMENT: return (uint64_t)pht_entries * 6ull + eff_ghr_bits();
        }
        return 0;
    }

    uint64_t btb_bits() const {
        if (algo == DirAlgo::NT || target_mode != TargetMode::BTB || btb_entries == 0) return 0;
        uint32_t sets = btb_entries / btb_ways;
        uint32_t idx_bits = (sets > 1) ? log2_u32(sets) : 0;
        uint32_t tag_bits = 30u - idx_bits; // PC[31:2]
        // 每项: valid(1) + tag + target[31:2](30) + type(2)
        uint64_t entry_bits = 1ull + tag_bits + 30ull + 2ull;
        uint64_t repl_bits  = (btb_ways > 1) ? (uint64_t)sets * (btb_ways * (btb_ways - 1) / 2) : 0ull;
        return (uint64_t)btb_entries * entry_bits + repl_bits;
    }

    uint64_t ras_bits() const {
        if (algo == DirAlgo::NT || ras_depth == 0) return 0;
        uint32_t ptr_bits = (ras_depth > 1) ? log2_u32(ras_depth) : 1u;
        return (uint64_t)ras_depth * 30ull + ptr_bits;
    }

    uint64_t total_bits() const {
        return dir_bits() + btb_bits() + ras_bits();
    }

    std::string label() const {
        if (algo == DirAlgo::NT) return "NT (Baseline)";
        std::ostringstream oss;
        oss << algo_name(algo);
        if (!is_static_dir()) {
            oss << "(" << pht_entries;
            if (algo == DirAlgo::GSHARE || algo == DirAlgo::GSELECT || algo == DirAlgo::TOURNAMENT) {
                oss << ",H" << eff_ghr_bits();
            } else if (algo == DirAlgo::LOCAL) {
                oss << ",L" << lht_entries;
            }
            oss << ")";
        }
        if (target_mode == TargetMode::BTB) {
            oss << "+BTB" << btb_entries;
            if (btb_ways > 1) oss << "x" << btb_ways << "W";
        } else if (target_mode == TargetMode::PREDECODE) {
            oss << "+PreDec";
        } else {
            oss << "+IdealTgt";
        }
        if (ras_depth > 0) oss << "+RAS" << ras_depth;
        return oss.str();
    }
};

struct PipeModel {
    double base_penalty    = 3.71;  // 当前 NPC 无预测每次冲刷均罚 (实测 3.71 拍)
    double mispred_penalty = 3.00;  // 预测错误冲刷惩罚 (EX 级冲刷=3.0 拍; LS 级=3.71 拍)
    double taken_penalty   = 0.00;  // 预测跳转命中代价 (IF 级 BTB=0; ID 级预译码=1.0)
    double base_cpi        = 4.097; // 基线总 CPI（用于换算整体 IPC 与加速比）
};

struct SimResult {
    uint64_t total_insts      = 0;
    uint64_t total_cf         = 0;
    uint64_t base_flushes     = 0; // Always-NT 下的冲刷次数

    // 条件分支方向预测统计（纯方向）
    uint64_t br_total         = 0;
    uint64_t br_dir_correct   = 0;
    uint64_t br_dir_wrong     = 0;

    // 完整前端（方向 + 目标）统计
    uint64_t br_full_wrong    = 0; // 包含方向错 + BTB 缺失/目标错
    uint64_t br_btb_miss      = 0; // 方向预测对了(Taken)但因 BTB 未命中导致错判
    uint64_t jal_total        = 0;
    uint64_t jal_wrong        = 0;
    uint64_t jalr_ret_total   = 0;
    uint64_t jalr_ret_wrong   = 0;
    uint64_t jalr_oth_total   = 0;
    uint64_t jalr_oth_wrong   = 0;

    uint64_t total_mispreds   = 0;
    uint64_t pred_taken_hits  = 0;

    // 衍生指标
    double   dir_acc          = 0.0; // 条件分支纯方向准确率
    double   br_full_acc      = 0.0; // 条件分支含目标准确率
    double   cf_acc           = 0.0; // 全控制流 (B+JAL+JALR) 准确率
    double   mpki             = 0.0; // 每千条指令误预测次数
    double   base_flush_cyc   = 0.0;
    double   pred_flush_cyc   = 0.0;
    double   flush_reduction  = 0.0; // 冲刷周期削减比例
    double   saved_cpi        = 0.0;
    double   est_cpi          = 0.0;
    double   est_speedup      = 1.0;
};

// ==================== 分支预测核心仿真引擎 ====================
enum class BtbType : uint8_t { BR = 0, JAL = 1, RET = 2, IND = 3 };

struct BtbEntry {
    bool     valid  = false;
    uint32_t tag    = 0;
    uint32_t target = 0;
    BtbType  type   = BtbType::BR;
    uint64_t stamp  = 0;
};

static SimResult simulate_branch(const PredictorConfig &cfg,
                                 const PipeModel &pipe,
                                 const TraceData &tr) {
    SimResult res;
    res.total_insts = tr.total_insts;
    res.total_cf    = tr.events.size();

    // 1. 方向预测表初始化
    const uint32_t pht_n    = cfg.is_static_dir() ? 1u : cfg.pht_entries;
    const uint32_t pht_mask = pht_n - 1u;
    const uint32_t pht_log  = (pht_n > 1u) ? log2_u32(pht_n) : 0u;
    const uint32_t ghr_w    = cfg.eff_ghr_bits();
    const uint32_t ghr_mask = (ghr_w >= 32u) ? 0xffffffffu : ((1u << ghr_w) - 1u);
    const uint32_t lht_n    = (cfg.algo == DirAlgo::LOCAL) ? cfg.lht_entries : 1u;
    const uint32_t lht_mask = lht_n - 1u;
    const uint32_t lhr_w    = cfg.eff_lhr_bits();
    const uint32_t lhr_mask = (lhr_w >= 32u) ? 0xffffffffu : ((1u << lhr_w) - 1u);

    std::vector<uint8_t>  pht1(pht_n, 0);        // 1-bit 或 Bimodal (Tournament)
    std::vector<uint8_t>  pht2(pht_n, 1);        // 2-bit 主表 (初值 WN=1)
    std::vector<uint8_t>  pht_choice(pht_n, 1);  // Tournament 选择表 (初值偏 Bimodal=1)
    std::vector<uint32_t> lht(lht_n, 0);         // Local History Table
    if (cfg.algo == DirAlgo::TOURNAMENT) {
        pht1.assign(pht_n, 1); // Tournament 中 pht1 用作 2-bit Bimodal
    }
    uint32_t ghr = 0;

    // 2. BTB 初始化
    const bool use_btb = (cfg.algo != DirAlgo::NT && cfg.target_mode == TargetMode::BTB && cfg.btb_entries > 0);
    const uint32_t btb_ways = use_btb ? cfg.btb_ways : 1u;
    const uint32_t btb_sets = use_btb ? (cfg.btb_entries / btb_ways) : 1u;
    const uint32_t btb_mask = btb_sets - 1u;
    const uint32_t btb_idx_bits = (btb_sets > 1u) ? log2_u32(btb_sets) : 0u;
    std::vector<BtbEntry> btb(use_btb ? cfg.btb_entries : 1u);
    uint64_t btb_tick = 0;

    auto btb_lookup = [&](uint32_t pc, BtbEntry &hit_out) -> bool {
        if (!use_btb) return false;
        uint32_t idx = (pc >> 2) & btb_mask;
        uint32_t tag = pc >> (2u + btb_idx_bits);
        size_t base = (size_t)idx * btb_ways;
        for (uint32_t w = 0; w < btb_ways; w++) {
            auto &e = btb[base + w];
            if (e.valid && e.tag == tag) {
                e.stamp = ++btb_tick;
                hit_out = e;
                return true;
            }
        }
        return false;
    };

    auto btb_update = [&](uint32_t pc, uint32_t target, BtbType type) {
        if (!use_btb) return;
        uint32_t idx = (pc >> 2) & btb_mask;
        uint32_t tag = pc >> (2u + btb_idx_bits);
        size_t base = (size_t)idx * btb_ways;
        uint32_t victim = 0;
        uint64_t oldest = std::numeric_limits<uint64_t>::max();
        for (uint32_t w = 0; w < btb_ways; w++) {
            auto &e = btb[base + w];
            if (e.valid && e.tag == tag) {
                e.target = target;
                e.type   = type;
                e.stamp  = ++btb_tick;
                return;
            }
            if (!e.valid) {
                victim = w;
                oldest = 0;
                break;
            }
            if (e.stamp < oldest) {
                oldest = e.stamp;
                victim = w;
            }
        }
        auto &v = btb[base + victim];
        v.valid  = true;
        v.tag    = tag;
        v.target = target;
        v.type   = type;
        v.stamp  = ++btb_tick;
    };

    // 3. RAS (环形返回地址栈)
    const bool use_ras = (cfg.algo != DirAlgo::NT && cfg.ras_depth > 0);
    std::vector<uint32_t> ras(use_ras ? cfg.ras_depth : 1u, 0);
    uint32_t ras_top = 0;
    uint32_t ras_cnt = 0;

    auto ras_push = [&](uint32_t ret_addr) {
        if (!use_ras) return;
        ras[ras_top] = ret_addr;
        ras_top = (ras_top + 1u) % cfg.ras_depth;
        if (ras_cnt < cfg.ras_depth) ras_cnt++;
    };

    auto ras_pop = [&](uint32_t &addr_out) -> bool {
        if (!use_ras || ras_cnt == 0) return false;
        ras_top = (ras_top + cfg.ras_depth - 1u) % cfg.ras_depth;
        ras_cnt--;
        addr_out = ras[ras_top];
        return true;
    };

    auto sat2_update = [](uint8_t &c, bool taken) {
        if (taken) { if (c < 3) c++; }
        else       { if (c > 0) c--; }
    };

    // 4. 遍历每条已提交控制流指令
    for (const auto &ev : tr.events) {
        if (ev.taken) res.base_flushes++;

        // Always Not-Taken 基线短路
        if (cfg.algo == DirAlgo::NT) {
            if (ev.type == CFType::BRANCH) {
                res.br_total++;
                if (ev.taken) { res.br_dir_wrong++; res.br_full_wrong++; res.total_mispreds++; }
                else          { res.br_dir_correct++; }
            } else if (ev.type == CFType::JAL || ev.type == CFType::JAL_CALL) {
                res.jal_total++;
                res.jal_wrong++;
                res.total_mispreds++;
            } else if (ev.type == CFType::JALR_RET || ev.type == CFType::JALR_CORO) {
                res.jalr_ret_total++;
                res.jalr_ret_wrong++;
                res.total_mispreds++;
            } else {
                res.jalr_oth_total++;
                res.jalr_oth_wrong++;
                res.total_mispreds++;
            }
            continue;
        }

        // ---- 情况 A: 条件分支 (B-type) ----
        if (ev.type == CFType::BRANCH) {
            res.br_total++;
            uint32_t pc_idx = (ev.pc >> 2) & pht_mask;
            bool dir_pred = false;

            // 方向预测索引与查询
            uint32_t idx_g = 0;
            uint32_t l_idx = 0;
            uint32_t l_pht_idx = 0;
            bool p_bi = false, p_gs = false;

            switch (cfg.algo) {
                case DirAlgo::AT:
                    dir_pred = true;
                    break;
                case DirAlgo::BTFNT:
                    dir_pred = ev.is_backward;
                    break;
                case DirAlgo::BIMODAL_1B:
                    dir_pred = (pht1[pc_idx] != 0);
                    break;
                case DirAlgo::BIMODAL_2B:
                    dir_pred = (pht2[pc_idx] >= 2);
                    break;
                case DirAlgo::GSHARE:
                    idx_g = ((ev.pc >> 2) ^ (ghr & ghr_mask)) & pht_mask;
                    dir_pred = (pht2[idx_g] >= 2);
                    break;
                case DirAlgo::GSELECT: {
                    uint32_t h = std::min(ghr_w, pht_log);
                    uint32_t pc_bits = pht_log - h;
                    uint32_t pc_part = (pc_bits > 0) ? ((ev.pc >> 2) & ((1u << pc_bits) - 1u)) : 0u;
                    idx_g = ((pc_part << h) | (ghr & ((1u << h) - 1u))) & pht_mask;
                    dir_pred = (pht2[idx_g] >= 2);
                    break;
                }
                case DirAlgo::LOCAL:
                    l_idx = (ev.pc >> 2) & lht_mask;
                    l_pht_idx = (lht[l_idx] & lhr_mask) & pht_mask;
                    dir_pred = (pht2[l_pht_idx] >= 2);
                    break;
                case DirAlgo::TOURNAMENT:
                    idx_g = ((ev.pc >> 2) ^ (ghr & ghr_mask)) & pht_mask;
                    p_bi = (pht1[pc_idx] >= 2);
                    p_gs = (pht2[idx_g] >= 2);
                    dir_pred = (pht_choice[pc_idx] >= 2) ? p_gs : p_bi;
                    break;
                case DirAlgo::NT:
                    break;
            }

            if (dir_pred == ev.taken) res.br_dir_correct++;
            else                      res.br_dir_wrong++;

            // 结合目标预测模式判定完整前端结果
            bool full_ok = false;
            bool pred_taken_eff = false;
            if (cfg.target_mode == TargetMode::IDEAL || cfg.target_mode == TargetMode::PREDECODE) {
                pred_taken_eff = dir_pred;
                full_ok = (dir_pred == ev.taken);
            } else {
                // BTB 模式：只有 BTB 命中且方向预测 Taken 才会预测跳转
                BtbEntry hit{};
                bool btb_hit = btb_lookup(ev.pc, hit);
                if (dir_pred && btb_hit) {
                    pred_taken_eff = true;
                    full_ok = ev.taken && (hit.target == ev.next_pc);
                } else {
                    pred_taken_eff = false;
                    full_ok = !ev.taken;
                    if (ev.taken && dir_pred && !btb_hit) {
                        res.br_btb_miss++;
                    }
                }
                if (ev.taken) {
                    btb_update(ev.pc, ev.next_pc, BtbType::BR);
                }
            }

            if (full_ok) {
                if (pred_taken_eff) res.pred_taken_hits++;
            } else {
                res.br_full_wrong++;
                res.total_mispreds++;
            }

            // 更新方向预测状态
            switch (cfg.algo) {
                case DirAlgo::BIMODAL_1B:
                    pht1[pc_idx] = ev.taken ? 1 : 0;
                    break;
                case DirAlgo::BIMODAL_2B:
                    sat2_update(pht2[pc_idx], ev.taken);
                    break;
                case DirAlgo::GSHARE:
                case DirAlgo::GSELECT:
                    sat2_update(pht2[idx_g], ev.taken);
                    ghr = ((ghr << 1) | (ev.taken ? 1u : 0u)) & ghr_mask;
                    break;
                case DirAlgo::LOCAL:
                    sat2_update(pht2[l_pht_idx], ev.taken);
                    lht[l_idx] = ((lht[l_idx] << 1) | (ev.taken ? 1u : 0u)) & lhr_mask;
                    break;
                case DirAlgo::TOURNAMENT:
                    if (p_gs != p_bi) {
                        sat2_update(pht_choice[pc_idx], p_gs == ev.taken);
                    }
                    sat2_update(pht1[pc_idx], ev.taken);
                    sat2_update(pht2[idx_g], ev.taken);
                    ghr = ((ghr << 1) | (ev.taken ? 1u : 0u)) & ghr_mask;
                    break;
                default:
                    break;
            }
            continue;
        }

        // ---- 情况 B: 无条件直接跳转 JAL / JAL_CALL ----
        if (ev.type == CFType::JAL || ev.type == CFType::JAL_CALL) {
            res.jal_total++;
            bool ok = false;
            if (cfg.target_mode == TargetMode::IDEAL || cfg.target_mode == TargetMode::PREDECODE) {
                ok = true;
            } else {
                BtbEntry hit{};
                if (btb_lookup(ev.pc, hit) && hit.target == ev.next_pc) {
                    ok = true;
                }
                btb_update(ev.pc, ev.next_pc, BtbType::JAL);
            }
            if (ok) res.pred_taken_hits++;
            else    { res.jal_wrong++; res.total_mispreds++; }

            if (ev.type == CFType::JAL_CALL) {
                ras_push(ev.pc + 4u);
            }
            continue;
        }

        // ---- 情况 C: 返回指令 JALR_RET / JALR_CORO ----
        if (ev.type == CFType::JALR_RET || ev.type == CFType::JALR_CORO) {
            res.jalr_ret_total++;
            uint32_t ras_pred = 0;
            bool has_ras = ras_pop(ras_pred);
            bool ok = false;

            if (cfg.target_mode == TargetMode::IDEAL) {
                ok = use_ras ? (has_ras && ras_pred == ev.next_pc) : true;
            } else if (cfg.target_mode == TargetMode::PREDECODE) {
                // 预译码可直接认出 jalr x0, 0(x1) 是 RET，然后从 RAS 弹出目标
                ok = use_ras && has_ras && (ras_pred == ev.next_pc);
            } else {
                // BTB 模式：先由 BTB 认出这是 RET（或用 BTB target 兜底）
                BtbEntry hit{};
                bool btb_hit = btb_lookup(ev.pc, hit);
                if (btb_hit) {
                    if (use_ras && hit.type == BtbType::RET) {
                        ok = has_ras && (ras_pred == ev.next_pc);
                    } else {
                        ok = (hit.target == ev.next_pc);
                    }
                }
                btb_update(ev.pc, ev.next_pc, BtbType::RET);
            }

            if (ok) res.pred_taken_hits++;
            else    { res.jalr_ret_wrong++; res.total_mispreds++; }

            if (ev.type == CFType::JALR_CORO) {
                ras_push(ev.pc + 4u);
            }
            continue;
        }

        // ---- 情况 D: 其他间接跳转 JALR_CALL / JALR_IND ----
        res.jalr_oth_total++;
        bool ok = false;
        if (cfg.target_mode == TargetMode::IDEAL) {
            ok = true;
        } else if (cfg.target_mode == TargetMode::PREDECODE) {
            // 无 BTB 时无法预译码寄存器间接目标
            ok = false;
        } else {
            BtbEntry hit{};
            if (btb_lookup(ev.pc, hit) && hit.target == ev.next_pc) {
                ok = true;
            }
            btb_update(ev.pc, ev.next_pc, BtbType::IND);
        }
        if (ok) res.pred_taken_hits++;
        else    { res.jalr_oth_wrong++; res.total_mispreds++; }

        if (ev.type == CFType::JALR_CALL) {
            ras_push(ev.pc + 4u);
        }
    }

    // 5. 汇总准确率、MPKI 与流水线收益
    res.dir_acc     = res.br_total ? (double)res.br_dir_correct / (double)res.br_total : 1.0;
    res.br_full_acc = res.br_total ? (double)(res.br_total - res.br_full_wrong) / (double)res.br_total : 1.0;
    res.cf_acc      = res.total_cf ? (double)(res.total_cf - res.total_mispreds) / (double)res.total_cf : 1.0;
    res.mpki        = res.total_insts ? (1000.0 * (double)res.total_mispreds / (double)res.total_insts) : 0.0;

    res.base_flush_cyc = (double)res.base_flushes * pipe.base_penalty;
    if (cfg.algo == DirAlgo::NT) {
        res.pred_flush_cyc = res.base_flush_cyc;
    } else {
        double t_pen = (cfg.target_mode == TargetMode::PREDECODE && pipe.taken_penalty == 0.0)
                       ? 0.0 : pipe.taken_penalty;
        res.pred_flush_cyc = (double)res.total_mispreds * pipe.mispred_penalty +
                             (double)res.pred_taken_hits * t_pen;
    }
    res.flush_reduction = (res.base_flush_cyc > 0.0)
                          ? (1.0 - res.pred_flush_cyc / res.base_flush_cyc) : 0.0;
    res.saved_cpi   = res.total_insts
                      ? ((res.base_flush_cyc - res.pred_flush_cyc) / (double)res.total_insts) : 0.0;
    res.est_cpi     = std::max(1.0, pipe.base_cpi - res.saved_cpi);
    res.est_speedup = pipe.base_cpi / res.est_cpi;
    return res;
}

// ==================== 报告渲染与帕累托前沿 ====================
struct EvalRow {
    PredictorConfig        cfg;
    std::vector<SimResult> per_trace;
    double avg_dir_acc     = 0.0;
    double avg_cf_acc      = 0.0;
    double avg_mpki        = 0.0;
    double avg_flush_red   = 0.0;
    double avg_saved_cpi   = 0.0;
    double geomean_speedup = 1.0;
    bool   is_pareto       = false;
};

static void print_single_report(const PredictorConfig &cfg,
                                const PipeModel &pipe,
                                const std::vector<TraceData> &traces,
                                const std::vector<SimResult> &results) {
    print_heavy_rule(96);
    std::cout << "  " << C_TITLE << "branchsim 单配置精准仿真报告" << C_RESET
              << "   " << C_MUTED << "[" << cfg.label() << "]" << C_RESET << "\n";
    print_heavy_rule(96);

    std::cout << "  " << C_LABEL << "硬件开销    " << C_TEXT
              << "方向表=" << fmt_u64(cfg.dir_bits()) << "b"
              << " · BTB=" << fmt_u64(cfg.btb_bits()) << "b"
              << " · RAS=" << fmt_u64(cfg.ras_bits()) << "b"
              << " → " << C_BOLD << "总计 " << fmt_u64(cfg.total_bits()) << " bits"
              << C_MUTED << " (" << std::fixed << std::setprecision(2)
              << ((double)cfg.total_bits() / 8.0) << " B)" << C_RESET << "\n";
    std::cout << "  " << C_LABEL << "流水线模型  " << C_TEXT
              << "基线罚=" << std::setprecision(2) << pipe.base_penalty << " 拍"
              << " · 误预测罚=" << pipe.mispred_penalty << " 拍"
              << " · 预测跳转代价=" << pipe.taken_penalty << " 拍"
              << " · 基线CPI=" << std::setprecision(3) << pipe.base_cpi << C_RESET << "\n";

    for (size_t i = 0; i < traces.size(); i++) {
        const auto &tr = traces[i];
        const auto &r  = results[i];
        double br_taken_pct = tr.n_branch ? 100.0 * (double)tr.n_br_taken / (double)tr.n_branch : 0.0;
        double back_t_pct   = tr.n_br_back ? 100.0 * (double)tr.n_br_back_t / (double)tr.n_br_back : 0.0;
        double fwd_t_pct    = tr.n_br_fwd ? 100.0 * (double)tr.n_br_fwd_t / (double)tr.n_br_fwd : 0.0;

        std::cout << "\n  " << C_SEC << "▸ Trace: " << tr.name << C_RESET
                  << C_MUTED << " (指令 " << fmt_u64(tr.total_insts)
                  << " · 控制流 " << fmt_u64(r.total_cf)
                  << ", 占比 " << std::setprecision(1)
                  << (tr.total_insts ? 100.0 * (double)r.total_cf / (double)tr.total_insts : 0.0)
                  << "%)" << C_RESET << "\n";
        print_rule(96);
        std::cout << "    " << C_LABEL << "指令画像    " << C_TEXT
                  << "Branch=" << fmt_u64(tr.n_branch) << " (Taken " << std::setprecision(1) << br_taken_pct
                  << "%, 后跳T=" << back_t_pct << "%, 前跳T=" << fwd_t_pct << "%) · "
                  << "JAL=" << fmt_u64(tr.n_jal)
                  << " · RET=" << fmt_u64(tr.n_jalr_ret)
                  << " · 其他JALR=" << fmt_u64(tr.n_jalr_oth) << C_RESET << "\n";
        std::cout << "    " << C_GREEN << "● 条件分支纯方向准确率  " << C_BOLD
                  << std::setw(6) << std::setprecision(2) << (r.dir_acc * 100.0) << "%" << C_RESET
                  << C_MUTED << "  (错 " << fmt_u64(r.br_dir_wrong) << " / " << fmt_u64(r.br_total)
                  << " · 含目标准确率 " << std::setprecision(2) << (r.br_full_acc * 100.0)
                  << "%, BTB缺失 " << fmt_u64(r.br_btb_miss) << ")" << C_RESET << "\n";
        std::cout << "    " << C_TITLE << "● 全控制流完整准确率    " << C_BOLD
                  << std::setw(6) << std::setprecision(2) << (r.cf_acc * 100.0) << "%" << C_RESET
                  << C_MUTED << "  (总错 " << fmt_u64(r.total_mispreds)
                  << " · MPKI=" << std::setprecision(2) << r.mpki << ")" << C_RESET << "\n";
        std::cout << "    " << C_LABEL << "错判分解    " << C_TEXT
                  << "Branch=" << C_RED << fmt_u64(r.br_full_wrong) << C_TEXT
                  << " · JAL=" << C_AMBER << fmt_u64(r.jal_wrong) << C_TEXT
                  << " · RET=" << C_AMBER << fmt_u64(r.jalr_ret_wrong) << C_TEXT
                  << " · 间接JALR=" << C_AMBER << fmt_u64(r.jalr_oth_wrong) << C_RESET << "\n";
        print_rule(96);
        std::cout << "    " << C_LABEL << "收益估算    " << C_TEXT
                  << "冲刷拍数 " << fmt_u64((uint64_t)r.base_flush_cyc) << " → "
                  << C_GREEN << fmt_u64((uint64_t)r.pred_flush_cyc) << C_TEXT
                  << " (削减 " << C_GREEN << std::setprecision(1) << (r.flush_reduction * 100.0) << "%" << C_TEXT << ") · "
                  << "降CPI=" << C_BOLD << std::setprecision(3) << r.saved_cpi << C_TEXT
                  << " → 预计CPI=" << C_TITLE << r.est_cpi << C_TEXT
                  << " (" << C_GREEN << std::setprecision(3) << r.est_speedup << "x" << C_TEXT << ")" << C_RESET << "\n";
    }
    print_heavy_rule(96);
}

static void print_help(const char *prog) {
    std::cout <<
        "Usage: " << prog << " [options] <trace1[@elf1][:weight]> [trace2 ...]\n\n"
        "Modes:\n"
        "  --sweep                 Run full branch predictor DSE sweep (default if no -a given)\n"
        "  --single                Run single configuration (auto-enabled when -a is set)\n\n"
        "Single Configuration Options:\n"
        "  -a, --algo <A>          nt | at | btfnt | 1bit | 2bit | gshare | gselect | local | tournament\n"
        "  -m, --target-mode <M>   btb | predecode | ideal (default: btb)\n"
        "  --pht <N>               PHT entries, power of 2 (default: 64)\n"
        "  --ghr <N>               GHR width in bits (default: 0 = auto)\n"
        "  --lht <N>               LHT entries for local predictor (default: 32)\n"
        "  --btb <N>               BTB total entries, power of 2 (default: 32)\n"
        "  --btb-ways <W>          BTB associativity (default: 1)\n"
        "  --ras <N>               RAS stack depth (default: 4)\n\n"
        "Sweep Space Options:\n"
        "  --algos <list>          Default: nt,btfnt,1bit,2bit,gshare,local,tournament\n"
        "  --phts <list>           Default: 16,64,256,1024\n"
        "  --btbs <list>           Default: 16,32,64,128 (ignored in ideal/predecode mode)\n"
        "  --rass <list>           Default: 0,4,8\n"
        "  --sort <key>            Sort table by: bits | acc | dir | mpki | speedup (default: bits)\n"
        "  --pareto-only           Only print Pareto-optimal configurations\n\n"
        "Pipeline Benefit Model Options:\n"
        "  --base-penalty <F>      Baseline (NT) flush penalty in cycles (default: 3.71)\n"
        "  --mispred-penalty <F>   Misprediction penalty in cycles (default: 3.00, EX-stage flush)\n"
        "  --taken-penalty <F>     Correctly predicted taken redirect cost (default: 0.00)\n"
        "  --base-cpi <F>          Baseline total CPI for speedup estimation (default: 4.097)\n\n"
        "I/O Options:\n"
        "  --elf <file>            Default RV32 ELF image for PC-trace + ELF decoding\n"
        "  --format <F>            Trace format: auto | btrace | txt | pc+elf (default: auto)\n"
        "  --limit <N>             Read at most N records/PCs per trace (default: 0 = unlimited)\n"
        "  --csv <file>            Export full sweep results to CSV\n"
        "  --no-color              Disable ANSI color output\n"
        "  -h, --help              Show this help\n";
}

int main(int argc, char **argv) {
    bool        force_single = false;
    bool        force_sweep  = false;
    bool        pareto_only  = false;
    TraceFormat fmt          = TraceFormat::AUTO;
    uint64_t    limit        = 0;
    std::string default_elf;
    std::string sort_key = "bits";
    std::string csv_path;

    PredictorConfig single_cfg;
    PipeModel       pipe;

    std::vector<DirAlgo>  sweep_algos = {
        DirAlgo::NT, DirAlgo::BTFNT, DirAlgo::BIMODAL_1B,
        DirAlgo::BIMODAL_2B, DirAlgo::GSHARE, DirAlgo::LOCAL, DirAlgo::TOURNAMENT
    };
    std::vector<uint32_t> sweep_phts  = {16, 64, 256, 1024};
    std::vector<uint32_t> sweep_btbs  = {16, 32, 64, 128};
    std::vector<uint32_t> sweep_rass  = {0, 4, 8};

    std::vector<std::string> trace_specs;

    for (int i = 1; i < argc; i++) {
        std::string arg = argv[i];
        auto need_val = [&](const std::string &flag) -> std::string {
            if (i + 1 >= argc) {
                std::cerr << "[Error] Missing value after " << flag << "\n";
                std::exit(1);
            }
            return argv[++i];
        };

        if (arg == "-h" || arg == "--help") {
            print_help(argv[0]);
            return 0;
        } else if (arg == "--single") {
            force_single = true;
        } else if (arg == "--sweep") {
            force_sweep = true;
        } else if (arg == "-a" || arg == "--algo") {
            if (!parse_algo(need_val(arg), single_cfg.algo)) {
                std::cerr << "[Error] Unknown predictor algorithm\n";
                return 1;
            }
            force_single = true;
        } else if (arg == "-m" || arg == "--target-mode") {
            if (!parse_tmode(need_val(arg), single_cfg.target_mode)) {
                std::cerr << "[Error] Unknown target mode\n";
                return 1;
            }
        } else if (arg == "--pht") {
            single_cfg.pht_entries = (uint32_t)std::stoul(need_val(arg));
        } else if (arg == "--ghr") {
            single_cfg.ghr_bits = (uint32_t)std::stoul(need_val(arg));
        } else if (arg == "--lht") {
            single_cfg.lht_entries = (uint32_t)std::stoul(need_val(arg));
        } else if (arg == "--btb") {
            single_cfg.btb_entries = (uint32_t)std::stoul(need_val(arg));
        } else if (arg == "--btb-ways") {
            single_cfg.btb_ways = (uint32_t)std::stoul(need_val(arg));
        } else if (arg == "--ras") {
            single_cfg.ras_depth = (uint32_t)std::stoul(need_val(arg));
        } else if (arg == "--algos") {
            sweep_algos.clear();
            for (const auto &t : split_csv(need_val(arg))) {
                DirAlgo a;
                if (!parse_algo(t, a)) { std::cerr << "[Error] Unknown algo: " << t << "\n"; return 1; }
                sweep_algos.push_back(a);
            }
            force_sweep = true;
        } else if (arg == "--phts") {
            sweep_phts.clear();
            for (const auto &t : split_csv(need_val(arg))) sweep_phts.push_back((uint32_t)std::stoul(t));
            force_sweep = true;
        } else if (arg == "--btbs") {
            sweep_btbs.clear();
            for (const auto &t : split_csv(need_val(arg))) sweep_btbs.push_back((uint32_t)std::stoul(t));
            force_sweep = true;
        } else if (arg == "--rass") {
            sweep_rass.clear();
            for (const auto &t : split_csv(need_val(arg))) sweep_rass.push_back((uint32_t)std::stoul(t));
            force_sweep = true;
        } else if (arg == "--base-penalty") {
            pipe.base_penalty = std::stod(need_val(arg));
        } else if (arg == "--mispred-penalty") {
            pipe.mispred_penalty = std::stod(need_val(arg));
        } else if (arg == "--taken-penalty") {
            pipe.taken_penalty = std::stod(need_val(arg));
        } else if (arg == "--base-cpi") {
            pipe.base_cpi = std::stod(need_val(arg));
        } else if (arg == "--elf") {
            default_elf = need_val(arg);
        } else if (arg == "--format") {
            std::string f = need_val(arg);
            if (f == "auto") fmt = TraceFormat::AUTO;
            else if (f == "btrace") fmt = TraceFormat::BTRACE;
            else if (f == "txt") fmt = TraceFormat::TXT;
            else if (f == "pc+elf") fmt = TraceFormat::PC_ELF;
            else { std::cerr << "[Error] Unknown format: " << f << "\n"; return 1; }
        } else if (arg == "--limit") {
            limit = std::stoull(need_val(arg));
        } else if (arg == "--sort") {
            sort_key = need_val(arg);
        } else if (arg == "--pareto-only") {
            pareto_only = true;
        } else if (arg == "--csv") {
            csv_path = need_val(arg);
        } else if (arg == "--no-color") {
            g_use_color = false;
        } else if (!arg.empty() && arg[0] == '-') {
            std::cerr << "[Error] Unknown option: " << arg << "\n";
            print_help(argv[0]);
            return 1;
        } else {
            trace_specs.push_back(arg);
        }
    }

    if (trace_specs.empty()) {
        print_help(argv[0]);
        return 1;
    }

    // 加载全部 Trace
    std::vector<TraceData> traces;
    traces.reserve(trace_specs.size());
    for (const auto &spec : trace_specs) {
        TraceData td;
        if (!load_trace_spec(spec, default_elf, fmt, limit, td)) return 1;
        traces.push_back(std::move(td));
    }

    if (force_single && !force_sweep) {
        if (!single_cfg.valid()) {
            std::cerr << "[Error] Invalid configuration: " << single_cfg.label() << "\n";
            return 1;
        }
        std::vector<SimResult> results;
        results.reserve(traces.size());
        for (const auto &tr : traces) results.push_back(simulate_branch(single_cfg, pipe, tr));
        print_single_report(single_cfg, pipe, traces, results);
        return 0;
    }

    // ==================== 设计空间扫描模式 (DSE Sweep) ====================
    std::vector<PredictorConfig> configs;
    TargetMode tmode = single_cfg.target_mode;
    std::vector<uint32_t> eff_btbs = (tmode == TargetMode::BTB) ? sweep_btbs : std::vector<uint32_t>{0};

    for (DirAlgo a : sweep_algos) {
        if (a == DirAlgo::NT) {
            PredictorConfig c;
            c.algo = DirAlgo::NT;
            c.target_mode = tmode;
            c.btb_entries = 0;
            c.ras_depth   = 0;
            configs.push_back(c);
            continue;
        }
        std::vector<uint32_t> phts = (a == DirAlgo::AT || a == DirAlgo::BTFNT)
                                     ? std::vector<uint32_t>{1} : sweep_phts;
        for (uint32_t pht : phts) {
            for (uint32_t btb : eff_btbs) {
                for (uint32_t ras : sweep_rass) {
                    PredictorConfig c;
                    c.algo        = a;
                    c.target_mode = tmode;
                    c.pht_entries = pht;
                    c.ghr_bits    = single_cfg.ghr_bits;
                    c.lht_entries = std::max(16u, std::min(pht, 128u));
                    c.btb_entries = btb;
                    c.btb_ways    = single_cfg.btb_ways;
                    c.ras_depth   = ras;
                    if (c.valid()) configs.push_back(c);
                }
            }
        }
    }

    double sum_weight = 0.0;
    for (const auto &tr : traces) sum_weight += tr.weight;

    std::vector<EvalRow> rows;
    rows.reserve(configs.size());

    for (const auto &c : configs) {
        EvalRow row;
        row.cfg = c;
        row.per_trace.reserve(traces.size());

        double w_dir = 0.0, w_cf = 0.0, w_mpki = 0.0, w_red = 0.0, w_scpi = 0.0, log_spd = 0.0;
        for (const auto &tr : traces) {
            SimResult r = simulate_branch(c, pipe, tr);
            double w = tr.weight;
            w_dir   += w * r.dir_acc;
            w_cf    += w * r.cf_acc;
            w_mpki  += w * r.mpki;
            w_red   += w * r.flush_reduction;
            w_scpi  += w * r.saved_cpi;
            log_spd += w * std::log(std::max(r.est_speedup, 1e-9));
            row.per_trace.push_back(r);
        }
        row.avg_dir_acc     = w_dir / sum_weight;
        row.avg_cf_acc      = w_cf / sum_weight;
        row.avg_mpki        = w_mpki / sum_weight;
        row.avg_flush_red   = w_red / sum_weight;
        row.avg_saved_cpi   = w_scpi / sum_weight;
        row.geomean_speedup = std::exp(log_spd / sum_weight);
        rows.push_back(std::move(row));
    }

    // 提取帕累托前沿（总存储 bits 越少越好，冲刷周期削减率越大 / MPKI 越低越好）
    std::vector<size_t> by_cost(rows.size());
    for (size_t i = 0; i < rows.size(); i++) by_cost[i] = i;
    std::sort(by_cost.begin(), by_cost.end(), [&](size_t a, size_t b) {
        if (rows[a].cfg.total_bits() != rows[b].cfg.total_bits())
            return rows[a].cfg.total_bits() < rows[b].cfg.total_bits();
        return rows[a].avg_mpki < rows[b].avg_mpki;
    });

    double best_mpki = std::numeric_limits<double>::infinity();
    std::vector<size_t> pareto_idx;
    for (size_t idx : by_cost) {
        if (rows[idx].avg_mpki < best_mpki - 1e-4) {
            rows[idx].is_pareto = true;
            best_mpki = rows[idx].avg_mpki;
            pareto_idx.push_back(idx);
        }
    }

    // CSV 导出
    if (!csv_path.empty()) {
        std::ofstream fout(csv_path);
        if (fout) {
            fout << "label,algo,target_mode,pht,ghr,btb,btb_ways,ras,dir_bits,btb_bits,ras_bits,total_bits,"
                    "dir_acc_pct,cf_acc_pct,mpki,flush_red_pct,saved_cpi,speedup,pareto\n";
            for (size_t idx : by_cost) {
                const auto &row = rows[idx];
                const auto &c   = row.cfg;
                fout << "\"" << c.label() << "\"," << algo_name(c.algo) << "," << tmode_name(c.target_mode) << ","
                     << c.pht_entries << "," << c.eff_ghr_bits() << "," << c.btb_entries << "," << c.btb_ways << ","
                     << c.ras_depth << "," << c.dir_bits() << "," << c.btb_bits() << "," << c.ras_bits() << ","
                     << c.total_bits() << "," << std::fixed << std::setprecision(4)
                     << (row.avg_dir_acc * 100.0) << "," << (row.avg_cf_acc * 100.0) << ","
                     << row.avg_mpki << "," << (row.avg_flush_red * 100.0) << ","
                     << row.avg_saved_cpi << "," << row.geomean_speedup << ","
                     << (row.is_pareto ? 1 : 0) << "\n";
            }
            std::cout << C_MUTED << "[CSV] Exported " << rows.size() << " configs to " << csv_path << C_RESET << "\n";
        }
    }

    // 排序
    std::vector<size_t> order = by_cost;
    if (sort_key == "acc") {
        std::sort(order.begin(), order.end(), [&](size_t a, size_t b) { return rows[a].avg_cf_acc > rows[b].avg_cf_acc; });
    } else if (sort_key == "dir") {
        std::sort(order.begin(), order.end(), [&](size_t a, size_t b) { return rows[a].avg_dir_acc > rows[b].avg_dir_acc; });
    } else if (sort_key == "mpki") {
        std::sort(order.begin(), order.end(), [&](size_t a, size_t b) { return rows[a].avg_mpki < rows[b].avg_mpki; });
    } else if (sort_key == "speedup") {
        std::sort(order.begin(), order.end(), [&](size_t a, size_t b) { return rows[a].geomean_speedup > rows[b].geomean_speedup; });
    }

    // ==================== 打印扫描总表 ====================
    print_heavy_rule(112);
    std::cout << "  " << C_TITLE << "branchsim 分支预测器设计空间探索 (DSE Sweep)" << C_RESET
              << "   " << C_MUTED << "共 " << rows.size() << " 组配置 · 目标模式="
              << tmode_name(tmode) << " · " << traces.size() << " 份 Trace" << C_RESET << "\n";
    print_heavy_rule(112);

    std::cout << "  " << C_LABEL << "流水线模型  " << C_TEXT
              << "基线罚=" << std::fixed << std::setprecision(2) << pipe.base_penalty
              << " · 误预测罚=" << pipe.mispred_penalty
              << " · 跳转命中代价=" << pipe.taken_penalty
              << " · 基线CPI=" << std::setprecision(3) << pipe.base_cpi << C_RESET << "\n";
    std::cout << "  " << C_LABEL << "输入 Trace  " << C_TEXT;
    for (size_t i = 0; i < traces.size(); i++) {
        if (i > 0) std::cout << C_MUTED << " | " << C_TEXT;
        const auto &tr = traces[i];
        std::cout << tr.name << "(" << fmt_u64(tr.total_insts) << "条, B=" << fmt_u64(tr.n_branch)
                  << ", JAL=" << fmt_u64(tr.n_jal) << ", RET=" << fmt_u64(tr.n_jalr_ret) << ")";
    }
    std::cout << C_RESET << "\n\n";

    std::cout << "  " << C_LABEL
              << pad_l("优", 3)
              << pad_l("预测器配置", 31)
              << pad_r("位宽(b)", 10)
              << pad_r("B方向%", 9)
              << pad_r("全CF%", 9)
              << pad_r("MPKI", 8)
              << pad_r("削减冲刷", 10)
              << pad_r("降CPI", 9)
              << pad_r("预计加速", 10)
              << C_RESET << "\n";
    print_rule(112);

    for (size_t idx : order) {
        const auto &row = rows[idx];
        if (pareto_only && !row.is_pareto) continue;
        const auto &c = row.cfg;
        const char *acc_col = (row.avg_cf_acc >= 0.90) ? C_GREEN :
                              (row.avg_cf_acc >= 0.75) ? C_AMBER : C_RED;

        std::cout << "  "
                  << (row.is_pareto ? C_GREEN : C_MUTED) << pad_l(row.is_pareto ? "★" : " ", 3) << C_RESET
                  << C_BOLD  << pad_l(c.label(), 31) << C_RESET
                  << C_MUTED << std::right << std::setw(10) << fmt_u64(c.total_bits()) << C_RESET
                  << C_TEXT  << std::setw(8) << std::fixed << std::setprecision(2) << (row.avg_dir_acc * 100.0) << "%"
                  << acc_col << std::setw(8) << (row.avg_cf_acc * 100.0) << "%" << C_RESET
                  << C_TEXT  << std::setw(8) << std::setprecision(2) << row.avg_mpki
                  << C_GREEN << std::setw(9) << std::setprecision(1) << (row.avg_flush_red * 100.0) << "%" << C_RESET
                  << C_TITLE << std::setw(9) << std::setprecision(3) << row.avg_saved_cpi << C_RESET
                  << C_AMBER << std::setw(9) << std::setprecision(3) << row.geomean_speedup << "x" << C_RESET
                  << "\n";
    }

    // ==================== 帕累托最优前沿 ====================
    std::cout << "\n  " << C_SEC << "▸ 帕累托最优前沿 (Pareto Frontier: 相同/更低硬件位宽下的最低 MPKI)" << C_RESET << "\n";
    print_rule(112);
    std::cout << "  " << C_LABEL
              << pad_l("配置", 32)
              << pad_r("总位宽(b)", 11)
              << pad_r("B方向%", 9)
              << pad_r("全CF%", 9)
              << pad_r("MPKI", 8)
              << pad_r("削减冲刷", 10)
              << pad_r("降CPI", 9)
              << pad_r("预计加速", 10)
              << C_RESET << "\n";
    print_rule(112);

    for (size_t idx : pareto_idx) {
        const auto &row = rows[idx];
        const auto &c   = row.cfg;
        std::cout << "  "
                  << C_BOLD  << pad_l(c.label(), 32) << C_RESET
                  << C_MUTED << std::right << std::setw(11) << fmt_u64(c.total_bits()) << C_RESET
                  << C_TEXT  << std::setw(8) << std::fixed << std::setprecision(2) << (row.avg_dir_acc * 100.0) << "%"
                  << C_GREEN << std::setw(8) << (row.avg_cf_acc * 100.0) << "%" << C_RESET
                  << C_TEXT  << std::setw(8) << std::setprecision(2) << row.avg_mpki
                  << C_GREEN << std::setw(9) << std::setprecision(1) << (row.avg_flush_red * 100.0) << "%" << C_RESET
                  << C_TITLE << std::setw(9) << std::setprecision(3) << row.avg_saved_cpi << C_RESET
                  << C_AMBER << std::setw(9) << std::setprecision(3) << row.geomean_speedup << "x" << C_RESET
                  << "\n";
    }
    print_heavy_rule(112);
    return 0;
}
