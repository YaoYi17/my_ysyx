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
#include <map>

// ==================== ANSI 终端配色 ====================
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

// ==================== 基础类型与工具函数 ====================
enum class ReplPolicy { LRU, PLRU, FIFO, RANDOM };

enum class WritePolicy { WB_WA, WT_WNA };

static const char *wpolicy_name(WritePolicy wp) {
    return (wp == WritePolicy::WB_WA) ? "WB-WA" : "WT-WNA";
}

static const char *policy_name(ReplPolicy p) {
    switch (p) {
        case ReplPolicy::LRU:    return "LRU";
        case ReplPolicy::PLRU:   return "PLRU";
        case ReplPolicy::FIFO:   return "FIFO";
        case ReplPolicy::RANDOM: return "RAND";
    }
    return "UNKNOWN";
}

static bool parse_policy(const std::string &s, ReplPolicy &out) {
    std::string low;
    low.reserve(s.size());
    for (char c : s) low.push_back((char)std::tolower((unsigned char)c));
    if (low == "lru") { out = ReplPolicy::LRU; return true; }
    if (low == "plru") { out = ReplPolicy::PLRU; return true; }
    if (low == "fifo") { out = ReplPolicy::FIFO; return true; }
    if (low == "rand" || low == "random") { out = ReplPolicy::RANDOM; return true; }
    return false;
}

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

static std::string fmt_size(uint32_t bytes) {
    if (bytes >= 1024 && bytes % 1024 == 0) {
        return std::to_string(bytes / 1024) + "KB";
    }
    return std::to_string(bytes) + "B";
}

static std::string basename_of(const std::string &path) {
    size_t pos = path.find_last_of("/\\");
    return (pos == std::string::npos) ? path : path.substr(pos + 1);
}

// 按终端显示宽度对齐 UTF-8 字符串（ASCII=1, CJK=2）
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

static uint32_t parse_size_u32(const std::string &s) {
    std::string t = s;
    for (char &c : t) c = (char)std::tolower((unsigned char)c);
    uint64_t mul = 1;
    if (t.size() >= 2 && t.substr(t.size() - 2) == "kb") {
        mul = 1024;
        t = t.substr(0, t.size() - 2);
    } else if (!t.empty() && t.back() == 'k') {
        mul = 1024;
        t.pop_back();
    } else if (!t.empty() && t.back() == 'b') {
        t.pop_back();
    }
    return (uint32_t)(std::stoull(t) * mul);
}

// 与 npc/vsrc/icache.v 第 60-63 行完全一致的可缓存地址区间判断
static inline bool is_cacheable_ysyxsoc(uint32_t addr) {
    uint32_t region = addr >> 28;
    return (region == 0x3u) ||                     // Flash (0x3000_0000)
           (region == 0x8u) || (region == 0x9u) || // PSRAM / riscv32e-npc 主存
           (region == 0xau) || (region == 0xbu);   // SDRAM (0xa000_0000)
}

static inline bool is_sdram_ysyxsoc(uint32_t addr) {
    uint32_t region = addr >> 28;
    return (region == 0xau) || (region == 0xbu);
}

// ==================== Trace 加载器 ====================
enum class TraceFormat { AUTO, BIN, TXT };

struct MemOp {
    uint32_t addr;
    bool     is_write;
};

struct TraceData {
    std::string name;
    std::string path;
    double weight = 1.0;
    std::vector<uint32_t> pcs;
    std::vector<MemOp>    mem_ops; // dCache 模式使用
};

static bool detect_is_binary(const std::string &path) {
    if (path.size() >= 4) {
        std::string ext = path.substr(path.size() - 4);
        for (char &c : ext) c = (char)std::tolower((unsigned char)c);
        if (ext == ".bin") return true;
        if (ext == ".txt" || ext == ".log") return false;
    }
    std::ifstream fin(path, std::ios::binary | std::ios::ate);
    if (!fin) return true;
    std::streamsize sz = fin.tellg();
    if (sz <= 0 || (sz % 4) != 0) return false;
    fin.seekg(0);
    unsigned char sample[256];
    std::streamsize n = std::min<std::streamsize>(sz, sizeof(sample));
    fin.read(reinterpret_cast<char *>(sample), n);
    int non_ascii = 0;
    for (std::streamsize i = 0; i < n; i++) {
        unsigned char c = sample[i];
        if (c == 0 || (c < 0x20 && c != '\n' && c != '\r' && c != '\t') || c >= 0x7f) {
            non_ascii++;
        }
    }
    return non_ascii > 0;
}

static bool load_trace(const std::string &spec, TraceFormat fmt, uint64_t limit, TraceData &out) {
    // 支持 path:weight 语法（兼容 Windows 盘符，仅当冒号后全是数字/小数点时视为权重）
    std::string path = spec;
    double weight = 1.0;
    size_t colon = spec.rfind(':');
    if (colon != std::string::npos && colon > 1 && colon + 1 < spec.size()) {
        std::string tail = spec.substr(colon + 1);
        bool all_num = true;
        for (char c : tail) {
            if (!std::isdigit((unsigned char)c) && c != '.') { all_num = false; break; }
        }
        if (all_num) {
            path = spec.substr(0, colon);
            weight = std::stod(tail);
            if (weight <= 0.0) weight = 1.0;
        }
    }

    out.path = path;
    out.name = basename_of(path);
    out.weight = weight;
    out.pcs.clear();

    bool is_bin = (fmt == TraceFormat::BIN) ||
                  (fmt == TraceFormat::AUTO && detect_is_binary(path));

    if (is_bin) {
        std::ifstream fin(path, std::ios::binary | std::ios::ate);
        if (!fin) {
            std::cerr << "[Error] Cannot open binary trace: " << path << "\n";
            return false;
        }
        std::streamsize bytes = fin.tellg();
        if (bytes < 0 || (bytes % 4) != 0) {
            std::cerr << "[Error] Invalid binary trace size (" << bytes << " bytes): " << path << "\n";
            return false;
        }
        uint64_t count = (uint64_t)bytes / 4;
        if (limit > 0 && count > limit) count = limit;
        out.pcs.resize((size_t)count);
        fin.seekg(0);
        if (count > 0) {
            fin.read(reinterpret_cast<char *>(out.pcs.data()), (std::streamsize)(count * 4));
        }
    } else {
        std::ifstream fin(path);
        if (!fin) {
            std::cerr << "[Error] Cannot open text trace: " << path << "\n";
            return false;
        }
        std::string line;
        while (std::getline(fin, line)) {
            const char *p = line.c_str();
            while (*p && std::isspace((unsigned char)*p)) p++;
            if (*p == '\0' || *p == '#' || (p[0] == '/' && p[1] == '/')) continue;
            // 兼容 NEMU itrace 格式 "0x80000000: ..." 或纯十六进制 "80000000"
            if (p[0] == '0' && (p[1] == 'x' || p[1] == 'X')) p += 2;
            char *endp = nullptr;
            unsigned long val = std::strtoul(p, &endp, 16);
            if (endp == p) continue;
            out.pcs.push_back((uint32_t)val);
            if (limit > 0 && out.pcs.size() >= limit) break;
        }
    }

    if (out.pcs.empty()) {
        std::cerr << "[Error] Trace contains 0 PC entries: " << path << "\n";
        return false;
    }
    return true;
}

static bool load_mtrace(const std::string &spec, uint64_t limit, TraceData &out) {
    std::string path = spec;
    double weight = 1.0;
    size_t colon = spec.rfind(':');
    if (colon != std::string::npos && colon > 1 && colon + 1 < spec.size()) {
        std::string tail = spec.substr(colon + 1);
        bool all_num = true;
        for (char c : tail) if (!std::isdigit((unsigned char)c) && c != '.') { all_num = false; break; }
        if (all_num) { path = spec.substr(0, colon); weight = std::stod(tail); if (weight <= 0.0) weight = 1.0; }
    }

    out.path = path;
    out.name = basename_of(path);
    out.weight = weight;
    out.mem_ops.clear();

    std::ifstream fin(path, std::ios::binary | std::ios::ate);
    if (!fin) { std::cerr << "[Error] Cannot open mtrace: " << path << "\n"; return false; }
    std::streamsize bytes = fin.tellg();
    if (bytes <= 0 || (bytes % 8) != 0) {
        std::cerr << "[Error] Invalid binary mtrace size (" << bytes << " bytes): " << path << "\n";
        return false;
    }
    uint64_t count = (uint64_t)bytes / 8;
    if (limit > 0 && count > limit) count = limit;
    fin.seekg(0);

    struct RawRec { uint32_t addr; uint32_t flags; };
    std::vector<RawRec> raw((size_t)count);
    fin.read(reinterpret_cast<char *>(raw.data()), (std::streamsize)(count * 8));
    out.mem_ops.reserve((size_t)count);
    for (const auto &r : raw) {
        out.mem_ops.push_back({ r.addr, (r.flags & 1u) != 0 });
    }
    return !out.mem_ops.empty();
}

// ==================== Cache 参数、延迟与面积模型 ====================
struct CacheConfig {
    uint32_t size_bytes  = 64;   // 总数据容量 (Bytes)
    uint32_t block_bytes = 4;    // 块大小 (Bytes)
    uint32_t ways        = 1;    // 相联度
    ReplPolicy policy    = ReplPolicy::LRU;
    bool region_filter   = true; // true = 按 ysyxSoC 过滤可缓存区域
    bool sdram_only      = false;

    bool is_dcache       = false;
    WritePolicy wpolicy  = WritePolicy::WB_WA;

    uint64_t dirty_bits() const {
        return (is_dcache && wpolicy == WritePolicy::WB_WA) ? (uint64_t)num_blocks() : 0;
    }
    uint64_t total_bits() const {
        return data_bits() + tag_bits_total() + valid_bits() + dirty_bits() + repl_bits();
    }

    uint32_t num_blocks() const { return size_bytes / block_bytes; }
    uint32_t num_sets()   const { return num_blocks() / ways; }
    uint32_t offset_bits() const { return log2_u32(block_bytes); }
    uint32_t index_bits()  const { return log2_u32(num_sets()); }
    uint32_t tag_bits()    const { return 32u - offset_bits() - index_bits(); }

    bool valid() const {
        if (!is_pow2(size_bytes) || !is_pow2(block_bytes) || !is_pow2(ways)) return false;
        if (block_bytes < 4) return false;
        if (size_bytes < (uint64_t)block_bytes * ways) return false;
        if (offset_bits() + index_bits() >= 32) return false;
        return true;
    }

    // 硬件存储位宽估算 (Data + Tag + Valid + Replacement Metadata)
    uint64_t data_bits()  const { return (uint64_t)size_bytes * 8ull; }
    uint64_t tag_bits_total() const { return (uint64_t)num_blocks() * tag_bits(); }
    uint64_t valid_bits() const { return (uint64_t)num_blocks(); }
    uint64_t repl_bits()  const {
        if (ways <= 1) return 0;
        switch (policy) {
            case ReplPolicy::RANDOM: return 0; // 仅需一个全局共享 LFSR，可忽略
            case ReplPolicy::FIFO:   return (uint64_t)num_sets() * log2_u32(ways);
            case ReplPolicy::PLRU:   return (uint64_t)num_sets() * (ways - 1);
            case ReplPolicy::LRU:    return (uint64_t)num_sets() * (ways * (ways - 1) / 2);
        }
        return 0;
    }
    std::string label() const {
        std::ostringstream oss;
        oss << fmt_size(size_bytes) << " / " << block_bytes << "B / "
            << ways << "W / " << (ways == 1 ? "DIR" : policy_name(policy));
        if (is_dcache) oss << " / " << wpolicy_name(wpolicy);
        return oss.str();
    }
    
};

struct LatencyModel {
    double hit_time     = 2.0;
    double miss_penalty = 30.0;
    double burst_beat   = 2.0;
    double write_penalty = 20.0; // WT 单次写主存均耗
    double wb_penalty    = 20.0; // WB 写回首字代价
    double wb_burst_beat = 2.0;  // WB 写回每多 1 字增量
    std::map<uint32_t, double> penalty_table; // block_bytes -> 实测平均缺失代价 (拍)

    double effective_miss_penalty(uint32_t block_bytes) const {
        auto it = penalty_table.find(block_bytes);
        if (it != penalty_table.end()) return it->second;
        uint32_t words = block_bytes / 4;
        return miss_penalty + (double)(words - 1) * burst_beat;
    }

    double effective_wb_penalty(uint32_t block_bytes) const {
        uint32_t words = block_bytes / 4;
        return wb_penalty + (double)(words - 1) * wb_burst_beat;
    }
};

struct SimResult {
    uint64_t total_fetches = 0;
    uint64_t hits          = 0;
    uint64_t misses        = 0;
    uint64_t bypasses      = 0;
    double   hit_rate      = 0.0;
    double   miss_rate     = 0.0;
    double   eff_penalty   = 0.0;
    double   tmt           = 0.0; // Total Miss Time = misses * eff_penalty
    double   amat          = 0.0;

    uint64_t read_hits    = 0;
    uint64_t read_misses  = 0;
    uint64_t write_hits   = 0;
    uint64_t write_misses = 0;
    uint64_t writebacks   = 0;
    double   total_cycles = 0.0;
};

// ==================== 高性能 Cache 模拟核心 ====================
static SimResult simulate_cache(const CacheConfig &cfg,
                                const LatencyModel &lat,
                                const std::vector<uint32_t> &pcs,
                                uint32_t rng_seed) {
    const uint32_t num_sets    = cfg.num_sets();
    const uint32_t ways        = cfg.ways;
    const uint32_t offset_bits = cfg.offset_bits();
    const uint32_t index_bits  = cfg.index_bits();
    const uint32_t index_mask  = num_sets - 1;
    const uint32_t tag_shift   = offset_bits + index_bits;
    const uint32_t way_levels  = log2_u32(ways);

    // 扁平化数组提升主机 L1 Cache 局部性
    std::vector<uint32_t> tags((size_t)num_sets * ways, 0);
    std::vector<uint8_t>  valids((size_t)num_sets * ways, 0);

    // 替换状态存储（按需分配）
    std::vector<uint64_t> lru_stamp;
    std::vector<uint8_t>  plru_bits; // 每组 ways-1 bit（仅 ways > 1 时使用）
    std::vector<uint32_t> fifo_ptr;

    if (ways > 1) {
        if (cfg.policy == ReplPolicy::LRU) {
            lru_stamp.assign((size_t)num_sets * ways, 0);
        } else if (cfg.policy == ReplPolicy::PLRU) {
            plru_bits.assign((size_t)num_sets * (ways - 1), 0);
        } else if (cfg.policy == ReplPolicy::FIFO) {
            fifo_ptr.assign(num_sets, 0);
        }
    }

    uint64_t tick      = 0;
    uint32_t rng_state = (rng_seed == 0) ? 0x25110285u : rng_seed;

    auto next_rand = [&rng_state]() -> uint32_t {
        uint32_t x = rng_state;
        x ^= x << 13;
        x ^= x >> 17;
        x ^= x << 5;
        rng_state = x;
        return x;
    };

    auto plru_update = [&](uint32_t set_idx, uint32_t way) {
        uint8_t *tree = &plru_bits[(size_t)set_idx * (ways - 1)];
        uint32_t node = 1; // 1-based 二叉树堆索引
        for (int lv = (int)way_levels - 1; lv >= 0; lv--) {
            uint32_t dir = (way >> lv) & 1u;
            tree[node - 1] = (uint8_t)(dir ^ 1u); // 指向另一侧
            node = (node << 1) | dir;
        }
    };

    auto plru_victim = [&](uint32_t set_idx) -> uint32_t {
        const uint8_t *tree = &plru_bits[(size_t)set_idx * (ways - 1)];
        uint32_t node = 1;
        uint32_t way  = 0;
        for (int lv = (int)way_levels - 1; lv >= 0; lv--) {
            uint32_t dir = tree[node - 1];
            way  = (way << 1) | dir;
            node = (node << 1) | dir;
        }
        return way;
    };

    SimResult res;
    res.total_fetches = pcs.size();

    // 直接映射 (ways == 1) 专用极速路径
    if (ways == 1) {
        for (uint32_t pc : pcs) {
            if (cfg.sdram_only ? !is_sdram_ysyxsoc(pc)
                               : (cfg.region_filter && !is_cacheable_ysyxsoc(pc))) {
                res.bypasses++;
                continue;
            }
            uint32_t idx = (pc >> offset_bits) & index_mask;
            uint32_t tag = pc >> tag_shift;
            if (valids[idx] && tags[idx] == tag) {
                res.hits++;
            } else {
                res.misses++;
                valids[idx] = 1;
                tags[idx]   = tag;
            }
        }
    } else {
        for (uint32_t pc : pcs) {
            if (cfg.sdram_only ? !is_sdram_ysyxsoc(pc)
                               : (cfg.region_filter && !is_cacheable_ysyxsoc(pc))) {
                res.bypasses++;
                continue;
            }
            uint32_t idx  = (pc >> offset_bits) & index_mask;
            uint32_t tag  = pc >> tag_shift;
            size_t   base = (size_t)idx * ways;

            // 1. 查找命中与空闲路
            uint32_t hit_way   = ways;
            uint32_t empty_way = ways;
            for (uint32_t w = 0; w < ways; w++) {
                if (valids[base + w]) {
                    if (tags[base + w] == tag) {
                        hit_way = w;
                        break;
                    }
                } else if (empty_way == ways) {
                    empty_way = w;
                }
            }

            if (hit_way < ways) {
                res.hits++;
                if (cfg.policy == ReplPolicy::LRU) {
                    lru_stamp[base + hit_way] = ++tick;
                } else if (cfg.policy == ReplPolicy::PLRU) {
                    plru_update(idx, hit_way);
                }
            } else {
                res.misses++;
                uint32_t victim = empty_way;
                if (victim == ways) {
                    // 组已满，按替换策略选择牺牲路
                    switch (cfg.policy) {
                        case ReplPolicy::LRU: {
                            uint64_t best_t = std::numeric_limits<uint64_t>::max();
                            victim = 0;
                            for (uint32_t w = 0; w < ways; w++) {
                                if (lru_stamp[base + w] < best_t) {
                                    best_t = lru_stamp[base + w];
                                    victim = w;
                                }
                            }
                            break;
                        }
                        case ReplPolicy::PLRU:
                            victim = plru_victim(idx);
                            break;
                        case ReplPolicy::FIFO:
                            victim = fifo_ptr[idx];
                            fifo_ptr[idx] = (victim + 1) & (ways - 1);
                            break;
                        case ReplPolicy::RANDOM:
                            victim = next_rand() & (ways - 1);
                            break;
                    }
                }
                valids[base + victim] = 1;
                tags[base + victim]   = tag;
                if (cfg.policy == ReplPolicy::LRU) {
                    lru_stamp[base + victim] = ++tick;
                } else if (cfg.policy == ReplPolicy::PLRU) {
                    plru_update(idx, victim);
                }
            }
        }
    }

    uint64_t cacheable = res.hits + res.misses;
    res.hit_rate    = (cacheable > 0) ? (double)res.hits   / (double)cacheable : 0.0;
    res.miss_rate   = (cacheable > 0) ? (double)res.misses / (double)cacheable : 0.0;
    res.eff_penalty = lat.effective_miss_penalty(cfg.block_bytes);
    res.tmt         = (double)res.misses * res.eff_penalty;    
    res.amat        = lat.hit_time + res.miss_rate * res.eff_penalty;
    return res;
}

static SimResult simulate_dcache(const CacheConfig &cfg,
                                 const LatencyModel &lat,
                                 const std::vector<MemOp> &ops,
                                 uint32_t rng_seed) {
    const uint32_t num_sets    = cfg.num_sets();
    const uint32_t ways        = cfg.ways;
    const uint32_t offset_bits = cfg.offset_bits();
    const uint32_t index_bits  = cfg.index_bits();
    const uint32_t index_mask  = num_sets - 1;
    const uint32_t tag_shift   = offset_bits + index_bits;
    const uint32_t way_levels  = log2_u32(ways);

    std::vector<uint32_t> tags((size_t)num_sets * ways, 0);
    std::vector<uint8_t>  valids((size_t)num_sets * ways, 0);
    std::vector<uint8_t>  dirtys((size_t)num_sets * ways, 0);

    std::vector<uint64_t> lru_stamp;
    std::vector<uint8_t>  plru_bits;
    std::vector<uint32_t> fifo_ptr;
    if (ways > 1) {
        if (cfg.policy == ReplPolicy::LRU)       lru_stamp.assign((size_t)num_sets * ways, 0);
        else if (cfg.policy == ReplPolicy::PLRU) plru_bits.assign((size_t)num_sets * (ways - 1), 0);
        else if (cfg.policy == ReplPolicy::FIFO) fifo_ptr.assign(num_sets, 0);
    }

    uint64_t tick      = 0;
    uint32_t rng_state = (rng_seed == 0) ? 0x25110285u : rng_seed;
    auto next_rand = [&]() -> uint32_t {
        uint32_t x = rng_state; x ^= x << 13; x ^= x >> 17; x ^= x << 5; rng_state = x; return x;
    };
    auto plru_update = [&](uint32_t set_idx, uint32_t way) {
        uint8_t *tree = &plru_bits[(size_t)set_idx * (ways - 1)];
        uint32_t node = 1;
        for (int lv = (int)way_levels - 1; lv >= 0; lv--) {
            uint32_t dir = (way >> lv) & 1u;
            tree[node - 1] = (uint8_t)(dir ^ 1u);
            node = (node << 1) | dir;
        }
    };
    auto plru_victim = [&](uint32_t set_idx) -> uint32_t {
        const uint8_t *tree = &plru_bits[(size_t)set_idx * (ways - 1)];
        uint32_t node = 1, way = 0;
        for (int lv = (int)way_levels - 1; lv >= 0; lv--) {
            uint32_t dir = tree[node - 1];
            way = (way << 1) | dir;
            node = (node << 1) | dir;
        }
        return way;
    };

    const double eff_read_pen = lat.effective_miss_penalty(cfg.block_bytes);
    const double eff_wb_pen   = lat.effective_wb_penalty(cfg.block_bytes);
    const bool   is_wb        = (cfg.wpolicy == WritePolicy::WB_WA);

    SimResult res;
    res.total_fetches = ops.size();
    res.eff_penalty   = eff_read_pen;

    for (const auto &op : ops) {
        if (cfg.sdram_only ? !is_sdram_ysyxsoc(op.addr)
                           : (cfg.region_filter && !is_cacheable_ysyxsoc(op.addr))) {
            res.bypasses++;
            continue;
        }

        uint32_t idx  = (op.addr >> offset_bits) & index_mask;
        uint32_t tag  = op.addr >> tag_shift;
        size_t   base = (size_t)idx * ways;

        uint32_t hit_way = ways, empty_way = ways;
        for (uint32_t w = 0; w < ways; w++) {
            if (valids[base + w]) {
                if (tags[base + w] == tag) { hit_way = w; break; }
            } else if (empty_way == ways) {
                empty_way = w;
            }
        }

        if (hit_way < ways) {
            res.hits++;
            if (ways > 1) {
                if (cfg.policy == ReplPolicy::LRU)       lru_stamp[base + hit_way] = ++tick;
                else if (cfg.policy == ReplPolicy::PLRU) plru_update(idx, hit_way);
            }
            if (!op.is_write) {
                res.read_hits++;
                res.total_cycles += lat.hit_time;
            } else {
                res.write_hits++;
                if (is_wb) {
                    dirtys[base + hit_way] = 1;
                    res.total_cycles += lat.hit_time;
                } else {
                    res.total_cycles += lat.write_penalty; // WT: 直写主存
                }
            }
        } else {
            res.misses++;
            if (op.is_write && !is_wb) {
                // WT-WNA: 写缺失不分配，直接写主存
                res.write_misses++;
                res.total_cycles += lat.write_penalty;
                continue;
            }

            // 选牺牲路（Read Miss 或 WB-WA 的 Write Miss）
            uint32_t victim = (ways == 1) ? 0 : empty_way;
            if (ways > 1 && victim == ways) {
                switch (cfg.policy) {
                    case ReplPolicy::LRU: {
                        uint64_t best_t = std::numeric_limits<uint64_t>::max();
                        victim = 0;
                        for (uint32_t w = 0; w < ways; w++)
                            if (lru_stamp[base + w] < best_t) { best_t = lru_stamp[base + w]; victim = w; }
                        break;
                    }
                    case ReplPolicy::PLRU:   victim = plru_victim(idx); break;
                    case ReplPolicy::FIFO:   victim = fifo_ptr[idx]; fifo_ptr[idx] = (victim + 1) & (ways - 1); break;
                    case ReplPolicy::RANDOM: victim = next_rand() & (ways - 1); break;
                }
            }

            // WB-WA 脏块先写回
            if (is_wb && valids[base + victim] && dirtys[base + victim]) {
                res.writebacks++;
                res.total_cycles += eff_wb_pen;
            }

            // 填充新块
            valids[base + victim] = 1;
            tags[base + victim]   = tag;
            dirtys[base + victim] = (is_wb && op.is_write) ? 1 : 0;
            if (ways > 1) {
                if (cfg.policy == ReplPolicy::LRU)       lru_stamp[base + victim] = ++tick;
                else if (cfg.policy == ReplPolicy::PLRU) plru_update(idx, victim);
            }

            res.total_cycles += lat.hit_time + eff_read_pen;
            if (op.is_write) res.write_misses++;
            else             res.read_misses++;
        }
    }

    uint64_t cacheable = res.hits + res.misses;
    res.hit_rate  = (cacheable > 0) ? (double)res.hits   / (double)cacheable : 0.0;
    res.miss_rate = (cacheable > 0) ? (double)res.misses / (double)cacheable : 0.0;
    res.amat      = (cacheable > 0) ? (res.total_cycles  / (double)cacheable) : 0.0;
    res.tmt       = res.total_cycles - (double)cacheable * lat.hit_time;
    return res;
}

// ==================== 报表打印与汇总结构 ====================
struct EvalRow {
    CacheConfig            cfg;
    std::vector<SimResult> per_trace;
    double                 geomean_amat    = 0.0;
    double                 geomean_speedup = 1.0; // 相对基准的 AMAT 加速比
    double                 avg_hit_rate    = 0.0; // 加权平均命中率
    double                 worst_hit_rate  = 1.0; // 所有程序中的最低命中率（防抖动预警）
    bool                   is_pareto       = false;
};

static void print_rule(int w = 96) {
    std::cout << C_RULE;
    for (int i = 0; i < w; i++) std::cout << "─";
    std::cout << C_RESET << "\n";
}

static void print_heavy_rule(int w = 96) {
    std::cout << C_ACCENT;
    for (int i = 0; i < w; i++) std::cout << "━";
    std::cout << C_RESET << "\n";
}

static void print_single_report(const CacheConfig &cfg,
                                const LatencyModel &lat,
                                const std::vector<TraceData> &traces,
                                const std::vector<SimResult> &results) {
    print_heavy_rule(84);
    std::cout << "  " << C_TITLE << "cachesim 单配置精准仿真报告" << C_RESET
              << "   " << C_MUTED << "[" << cfg.label() << "]" << C_RESET << "\n";
    print_heavy_rule(84);

    double meta_pct = 100.0 * (double)(cfg.total_bits() - cfg.data_bits()) / (double)cfg.total_bits();
    std::cout << "  " << C_LABEL << "Cache 结构  " << C_TEXT
              << "容量=" << fmt_size(cfg.size_bytes)
              << " · 块=" << cfg.block_bytes << "B"
              << " · 组数=" << cfg.num_sets()
              << " (index=" << cfg.index_bits() << "b, offset=" << cfg.offset_bits()
              << "b, tag=" << cfg.tag_bits() << "b)"
              << " · " << cfg.ways << "-way " << (cfg.ways == 1 ? "(Direct)" : policy_name(cfg.policy))
              << C_RESET << "\n";
    std::cout << "  " << C_LABEL << "存储开销    " << C_TEXT
              << "Data=" << fmt_u64(cfg.data_bits()) << "b"
              << " · Tag=" << fmt_u64(cfg.tag_bits_total()) << "b"
              << " · Valid=" << fmt_u64(cfg.valid_bits()) << "b"
              << " · Repl=" << fmt_u64(cfg.repl_bits()) << "b";
    if (cfg.is_dcache)
        std::cout << " · Dirty=" << fmt_u64(cfg.dirty_bits()) << "b";
    std::cout << " → " << C_BOLD << "总计 " << fmt_u64(cfg.total_bits()) << " bits" << C_RESET
              << C_MUTED << " (元数据占比 " << std::fixed << std::setprecision(1) << meta_pct << "%)"
              << C_RESET << "\n";
    std::cout << "  " << C_LABEL << "延迟模型    " << C_TEXT
              << "HitTime=" << std::fixed << std::setprecision(2) << lat.hit_time
              << " · BaseMissPenalty=" << lat.miss_penalty
              << " · BurstBeat=" << lat.burst_beat;
    if (cfg.is_dcache) {
        std::cout << " · WritePenalty=" << lat.write_penalty
                  << " · WbPenalty=" << lat.wb_penalty
                  << " · WbBurstBeat=" << lat.wb_burst_beat;
    }
    std::cout << " → EffMissPenalty=" << C_BOLD << lat.effective_miss_penalty(cfg.block_bytes)
              << " 拍" << C_RESET;
    if (cfg.is_dcache && cfg.wpolicy == WritePolicy::WB_WA) {
        std::cout << C_TEXT << " · EffWbPenalty=" << C_BOLD
                  << lat.effective_wb_penalty(cfg.block_bytes) << " 拍" << C_RESET;
    }
    std::cout << C_MUTED << " · 区域过滤=" << (cfg.region_filter ? "ysyxSoC" : "OFF")
              << C_RESET << "\n";

    for (size_t i = 0; i < traces.size(); i++) {
        const auto &tr = traces[i];
        const auto &r  = results[i];
        uint64_t cacheable = r.hits + r.misses;
        std::cout << "\n  " << C_SEC << "▸ Trace: " << tr.name << C_RESET
                  << C_MUTED << " (总" << (cfg.is_dcache ? "访存" : "取指") << " "
                  << fmt_u64(r.total_fetches)
                  << ", 可缓存 " << fmt_u64(cacheable) << ")" << C_RESET << "\n";
        print_rule(84);
        std::cout << "    " << C_GREEN << "● 命中 (Hit)    " << C_BOLD
                  << std::setw(14) << fmt_u64(r.hits) << C_MUTED << " 次  "
                  << C_GREEN << std::setw(6) << std::fixed << std::setprecision(2)
                  << (r.hit_rate * 100.0) << "%" << C_RESET << "\n";
        std::cout << "    " << C_RED   << "● 缺失 (Miss)   " << C_BOLD
                  << std::setw(14) << fmt_u64(r.misses) << C_MUTED << " 次  "
                  << C_RED   << std::setw(6) << std::fixed << std::setprecision(2)
                  << (r.miss_rate * 100.0) << "%" << C_RESET << "\n";
        std::cout << "    " << C_LABEL << "● 旁路 (Bypass) " << C_BOLD
                  << std::setw(14) << fmt_u64(r.bypasses) << C_MUTED << " 次  "
                  << C_LABEL << std::setw(6) << std::fixed << std::setprecision(2)
                  << (r.total_fetches ? 100.0 * (double)r.bypasses / (double)r.total_fetches : 0.0)
                  << "%" << C_RESET << "\n";
        if (cfg.is_dcache) {
            std::cout << "    " << C_LABEL << "细分统计    " << C_TEXT
                      << "Read(H/M)=" << fmt_u64(r.read_hits) << "/" << fmt_u64(r.read_misses)
                      << " · Write(H/M)=" << fmt_u64(r.write_hits) << "/" << fmt_u64(r.write_misses)
                      << " · WriteBack=" << C_AMBER << fmt_u64(r.writebacks) << C_RESET << "\n";
        }
        print_rule(84);
        std::cout << "    " << C_LABEL << "预估 TMT    "
                  << C_BOLD << std::fixed << std::setprecision(1) << r.tmt << " 拍" << C_RESET;
        if (cfg.is_dcache) {
            std::cout << C_MUTED << "  (= 总访存拍数 " << std::setprecision(1) << r.total_cycles
                      << " - " << fmt_u64(cacheable) << " 次 × " << std::setprecision(2)
                      << lat.hit_time << " 拍)" << C_RESET << "\n";
        } else {
            std::cout << C_MUTED << "  (= " << fmt_u64(r.misses) << " 次 × "
                      << std::setprecision(4) << r.eff_penalty << " 拍)" << C_RESET << "\n";
        }
        std::cout << "    " << C_LABEL << "预估 AMAT   "
                  << C_TITLE << std::fixed << std::setprecision(3) << r.amat << " 拍" << C_RESET;
        if (cfg.is_dcache) {
            std::cout << C_MUTED << "  (= " << std::setprecision(1) << r.total_cycles
                      << " / " << fmt_u64(cacheable) << ")" << C_RESET << "\n";
        } else {
            std::cout << C_MUTED << "  (= " << std::setprecision(2) << lat.hit_time
                      << " + " << (r.miss_rate * 100.0) << "% × " << r.eff_penalty << ")"
                      << C_RESET << "\n";
        }
    }
    print_heavy_rule(84);
}

static void print_help(const char *prog) {
    std::cout <<
        "Usage: " << prog << " [options] <trace1[:weight]> [trace2[:weight] ...]\n\n"
        "Modes:\n"
        "  --sweep                 Run full parameter grid sweep (default if no -s/-b/-w given)\n"
        "  --single                Run single configuration (auto-enabled when -s/-b/-w is set)\n\n"
        "Single Configuration Options:\n"
        "  -s, --size <N>          Cache data capacity, e.g. 64, 512, 1K, 4KB (default: 64)\n"
        "  -b, --block <N>         Block/line size in bytes: 4, 8, 16, 32, 64 (default: 4)\n"
        "  -w, --ways <N>          Associativity (ways): 1, 2, 4, 8... (default: 1)\n"
        "  -p, --policy <P>        Replacement policy: lru, plru, fifo, random (default: plru)\n\n"
        "Sweep Space Options (comma-separated lists):\n"
        "  --sizes <list>          Default: 64,128,256,512,1K,2K,4K\n"
        "  --blocks <list>         Default: 4,8,16,32,64\n"
        "  --ways-list <list>      Default: 1,2,4\n"
        "  --policies <list>       Default: plru  (e.g. lru,plru,fifo,random)\n"
        "  --sort <key>            Sort table by: amat | bits | hit (default: bits)\n"
        "  --pareto-only           Only display Pareto-optimal configurations\n\n"
        "Latency & Hardware Model Options:\n"
        "  --hit-time <F>          Cache hit latency in cycles (default: 2.0, matches icache.v)\n"
        "  --miss-penalty <F>      Base miss penalty for 1st word in cycles (default: 30.0)\n"
        "  --burst-beat <F>        Extra cycles per extra 32-bit word in AXI4 burst (default: 2.0)\n"
        "                          (Tip: set equal to --miss-penalty to model non-burst reads)\n"
        "  --all-cacheable         Disable ysyxSoC region filter (treat all PCs as cacheable)\n\n"
        "dCache Options:\n"
        "  --dcache                Simulate data cache using binary LSU mtrace input\n"
        "  --wpolicy <wb|wt>       Write policy: wb (WB-WA) or wt (WT-WNA) (default: wb)\n"
        "  --write-penalty <F>     WT write-to-memory cost per write in cycles (default: 20.0)\n"
        "  --wb-penalty <F>        WB writeback first-word cost in cycles (default: 20.0)\n"
        "  --wb-burst-beat <F>     Extra cycles per extra 32-bit word in writeback burst (default: 2.0)\n\n"
        "I/O Options:\n"
        "  --format <F>            Trace format: auto | bin | txt (default: auto)\n"
        "  --limit <N>             Read at most N fetches per trace (default: 0 = unlimited)\n"
        "  --csv <file>            Export full sweep results to CSV\n"
        "  --seed <N>              PRNG seed for RANDOM policy (default: 0x25110285)\n"
        "  --no-color              Disable ANSI color codes\n"
        "  -h, --help              Show this help message\n";
}

int main(int argc, char **argv) {
    bool force_single  = false;
    bool force_sweep   = false;
    bool pareto_only   = false;
    bool all_cacheable = false;
    bool sdram_only    = false;
    bool is_dcache     = false;
    WritePolicy wpolicy = WritePolicy::WB_WA;
    TraceFormat fmt   = TraceFormat::AUTO;
    uint64_t limit    = 0;
    uint32_t rng_seed = 0x25110285u;
    std::string sort_key = "bits";
    std::string csv_path;

    CacheConfig single_cfg;
    single_cfg.size_bytes  = 64;
    single_cfg.block_bytes = 4;
    single_cfg.ways        = 1;
    single_cfg.policy      = ReplPolicy::PLRU;

    LatencyModel lat;

    std::vector<uint32_t>   sweep_sizes    = {64, 128, 256, 512, 1024, 2048, 4096};
    std::vector<uint32_t>   sweep_blocks   = {4, 8, 16, 32, 64};
    std::vector<uint32_t>   sweep_ways     = {1, 2, 4};
    std::vector<ReplPolicy> sweep_policies = {ReplPolicy::PLRU};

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
        } else if (arg == "-s" || arg == "--size") {
            single_cfg.size_bytes = parse_size_u32(need_val(arg));
            force_single = true;
        } else if (arg == "-b" || arg == "--block") {
            single_cfg.block_bytes = parse_size_u32(need_val(arg));
            force_single = true;
        } else if (arg == "-w" || arg == "--ways") {
            single_cfg.ways = (uint32_t)std::stoul(need_val(arg));
            force_single = true;
        } else if (arg == "-p" || arg == "--policy") {
            if (!parse_policy(need_val(arg), single_cfg.policy)) {
                std::cerr << "[Error] Unknown policy\n";
                return 1;
            }
            force_single = true;
        } else if (arg == "--sizes") {
            sweep_sizes.clear();
            for (auto &t : split_csv(need_val(arg))) sweep_sizes.push_back(parse_size_u32(t));
            force_sweep = true;
        } else if (arg == "--blocks") {
            sweep_blocks.clear();
            for (auto &t : split_csv(need_val(arg))) sweep_blocks.push_back(parse_size_u32(t));
            force_sweep = true;
        } else if (arg == "--ways-list") {
            sweep_ways.clear();
            for (auto &t : split_csv(need_val(arg))) sweep_ways.push_back((uint32_t)std::stoul(t));
            force_sweep = true;
        } else if (arg == "--policies") {
            sweep_policies.clear();
            for (auto &t : split_csv(need_val(arg))) {
                ReplPolicy rp;
                if (!parse_policy(t, rp)) {
                    std::cerr << "[Error] Unknown policy in --policies: " << t << "\n";
                    return 1;
                }
                sweep_policies.push_back(rp);
            }
            force_sweep = true;
        } else if (arg == "--hit-time") {
            lat.hit_time = std::stod(need_val(arg));
        } else if (arg == "--miss-penalty") {
            lat.miss_penalty = std::stod(need_val(arg));
        } else if (arg == "--burst-beat") {
            lat.burst_beat = std::stod(need_val(arg));
        } else if (arg == "--all-cacheable") {
            all_cacheable = true;
        } else if (arg == "--penalty-table") {
            for (const auto &item : split_csv(need_val(arg))) {
                size_t sep = item.find(':');
                if (sep == std::string::npos) {
                    std::cerr << "[Error] Invalid --penalty-table entry (expect B:val): " << item << "\n";
                    return 1;
                }
                uint32_t blk = parse_size_u32(item.substr(0, sep));
                double   pen = std::stod(item.substr(sep + 1));
                lat.penalty_table[blk] = pen;
            }
        } else if (arg == "--sdram-only") {
            sdram_only = true;
        } else if (arg == "--dcache") {
            is_dcache = true;
        } else if (arg == "--wpolicy") {
            std::string wp = need_val(arg);
            for (char &ch : wp) ch = (char)std::tolower((unsigned char)ch);
            if (wp == "wb") wpolicy = WritePolicy::WB_WA;
            else if (wp == "wt") wpolicy = WritePolicy::WT_WNA;
            else {
                std::cerr << "[Error] Unknown write policy: " << wp << " (expect wb|wt)\n";
                return 1;
            }
        } else if (arg == "--write-penalty") {
            lat.write_penalty = std::stod(need_val(arg));
        } else if (arg == "--wb-penalty") {
            lat.wb_penalty = std::stod(need_val(arg));
        } else if (arg == "--wb-burst-beat") {
            lat.wb_burst_beat = std::stod(need_val(arg));
        } else if (arg == "--format") {
            std::string f = need_val(arg);
            if (f == "auto") fmt = TraceFormat::AUTO;
            else if (f == "bin") fmt = TraceFormat::BIN;
            else if (f == "txt") fmt = TraceFormat::TXT;
            else { std::cerr << "[Error] Unknown format: " << f << "\n"; return 1; }
        } else if (arg == "--limit") {
            limit = std::stoull(need_val(arg));
        } else if (arg == "--sort") {
            sort_key = need_val(arg);
        } else if (arg == "--pareto-only") {
            pareto_only = true;
        } else if (arg == "--csv") {
            csv_path = need_val(arg);
        } else if (arg == "--seed") {
            rng_seed = (uint32_t)std::stoul(need_val(arg), nullptr, 0);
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

    // 加载全部 trace 文件
    std::vector<TraceData> traces;
    traces.reserve(trace_specs.size());
    for (const auto &spec : trace_specs) {
        TraceData td;
        if (is_dcache ? !load_mtrace(spec, limit, td)
                      : !load_trace(spec, fmt, limit, td)) return 1;
        traces.push_back(std::move(td));
    }

    bool run_single = force_single && !force_sweep;
    if (run_single) {
        single_cfg.region_filter = !all_cacheable;
        single_cfg.sdram_only = sdram_only;
        single_cfg.is_dcache = is_dcache;
        single_cfg.wpolicy = wpolicy;
        if (!single_cfg.valid()) {
            std::cerr << "[Error] Invalid cache configuration: " << single_cfg.label() << "\n";
            return 1;
        }
        std::vector<SimResult> results;
        results.reserve(traces.size());
        for (const auto &tr : traces) {
            results.push_back(is_dcache ? simulate_dcache(single_cfg, lat, tr.mem_ops, rng_seed)
                                        : simulate_cache(single_cfg, lat, tr.pcs, rng_seed));
        }
        print_single_report(single_cfg, lat, traces, results);
        return 0;
    }

    // ==================== 设计空间网格扫描模式 ====================
    // 先算基准配置 (64B / 4B / 1-way Direct, 即当前 icache.v) 的 AMAT，用于计算相对加速比
    CacheConfig base_cfg;
    base_cfg.size_bytes    = 64;
    base_cfg.block_bytes   = 4;
    base_cfg.ways          = 1;
    base_cfg.policy        = ReplPolicy::LRU;
    base_cfg.region_filter = !all_cacheable;
    base_cfg.sdram_only = sdram_only;
    base_cfg.is_dcache = is_dcache;
    base_cfg.wpolicy = wpolicy;

    std::vector<SimResult> base_res;
    base_res.reserve(traces.size());
    for (const auto &tr : traces) {
        if (is_dcache) {
            // 无 dCache 的直连访存基准：可缓存区读/写占比加权
            SimResult br;
            br.total_fetches = tr.mem_ops.size();
            uint64_t rd = 0, wr = 0;
            for (const auto &op : tr.mem_ops) {
                if (base_cfg.sdram_only ? !is_sdram_ysyxsoc(op.addr)
                                        : (base_cfg.region_filter && !is_cacheable_ysyxsoc(op.addr))) {
                    br.bypasses++;
                    continue;
                }
                if (op.is_write) wr++;
                else             rd++;
            }
            uint64_t cacheable = rd + wr;
            double r_rd = cacheable ? (double)rd / (double)cacheable : 0.0;
            double r_wr = cacheable ? (double)wr / (double)cacheable : 0.0;
            br.amat = r_rd * lat.miss_penalty + r_wr * lat.write_penalty;
            base_res.push_back(br);
        } else {
            base_res.push_back(simulate_cache(base_cfg, lat, tr.pcs, rng_seed));
        }
    }

    // 构建合法且去重的候选配置列表
    std::vector<CacheConfig> configs;
    for (uint32_t sz : sweep_sizes) {
        for (uint32_t blk : sweep_blocks) {
            for (uint32_t w : sweep_ways) {
                if (w == 1) {
                    CacheConfig c;
                    c.size_bytes = sz;
                    c.block_bytes = blk;
                    c.ways = w;
                    c.policy = ReplPolicy::LRU;
                    c.region_filter = !all_cacheable;
                    c.sdram_only = sdram_only;
                    c.is_dcache = is_dcache;
                    c.wpolicy = wpolicy;
                    if (c.valid()) configs.push_back(c);
                } else {
                    for (ReplPolicy rp : sweep_policies) {
                        CacheConfig c;
                        c.size_bytes = sz;
                        c.block_bytes = blk;
                        c.ways = w;
                        c.policy = rp;
                        c.region_filter = !all_cacheable;
                        c.sdram_only = sdram_only;
                        c.is_dcache = is_dcache;
                        c.wpolicy = wpolicy;
                        if (c.valid()) configs.push_back(c);
                    }
                }
            }
        }
    }

    if (configs.empty()) {
        std::cerr << "[Error] No valid cache configurations in sweep space.\n";
        return 1;
    }

    double sum_weight = 0.0;
    for (const auto &tr : traces) sum_weight += tr.weight;

    std::vector<EvalRow> rows;
    rows.reserve(configs.size());

    for (const auto &c : configs) {
        EvalRow row;
        row.cfg = c;
        row.per_trace.reserve(traces.size());

        double log_amat_sum    = 0.0;
        double log_speedup_sum = 0.0;
        double weighted_hit    = 0.0;
        double min_hit         = 1.0;

        for (size_t i = 0; i < traces.size(); i++) {
            SimResult r = is_dcache ? simulate_dcache(c, lat, traces[i].mem_ops, rng_seed)
                                    : simulate_cache(c, lat, traces[i].pcs, rng_seed);
            double w = traces[i].weight;
            log_amat_sum    += w * std::log(std::max(r.amat, 1e-9));
            double sp        = base_res[i].amat / std::max(r.amat, 1e-9);
            log_speedup_sum += w * std::log(std::max(sp, 1e-9));
            weighted_hit    += w * r.hit_rate;
            min_hit          = std::min(min_hit, r.hit_rate);
            row.per_trace.push_back(r);
        }

        row.geomean_amat    = std::exp(log_amat_sum / sum_weight);
        row.geomean_speedup = std::exp(log_speedup_sum / sum_weight);
        row.avg_hit_rate    = weighted_hit / sum_weight;
        row.worst_hit_rate  = min_hit;
        rows.push_back(std::move(row));
    }

    // 提取帕累托最优前沿（总存储 bit 数越少越好，几何平均 AMAT 越低越好）
    std::vector<size_t> by_cost(rows.size());
    for (size_t i = 0; i < rows.size(); i++) by_cost[i] = i;
    std::sort(by_cost.begin(), by_cost.end(), [&](size_t a, size_t b) {
        if (rows[a].cfg.total_bits() != rows[b].cfg.total_bits())
            return rows[a].cfg.total_bits() < rows[b].cfg.total_bits();
        return rows[a].geomean_amat < rows[b].geomean_amat;
    });

    double best_amat_so_far = std::numeric_limits<double>::infinity();
    std::vector<size_t> pareto_indices;
    for (size_t idx : by_cost) {
        if (rows[idx].geomean_amat < best_amat_so_far - 1e-6) {
            rows[idx].is_pareto = true;
            best_amat_so_far    = rows[idx].geomean_amat;
            pareto_indices.push_back(idx);
        }
    }

    // 导出 CSV（如果指定了 --csv）
    if (!csv_path.empty()) {
        std::ofstream fout(csv_path);
        if (!fout) {
            std::cerr << "[Warning] Failed to write CSV: " << csv_path << "\n";
        } else {
            fout << "size_bytes,block_bytes,ways,sets,policy,data_bits,tag_bits,valid_bits,repl_bits,total_bits,"
                    "eff_miss_penalty,avg_hit_pct,worst_hit_pct,geomean_amat,speedup_vs_base,pareto";
            for (const auto &tr : traces) {
                fout << "," << tr.name << "_hit_pct," << tr.name << "_amat";
            }
            fout << "\n";
            for (size_t idx : by_cost) {
                const auto &row = rows[idx];
                const auto &c   = row.cfg;
                fout << c.size_bytes << "," << c.block_bytes << "," << c.ways << ","
                     << c.num_sets() << "," << (c.ways == 1 ? "DIR" : policy_name(c.policy)) << ","
                     << c.data_bits() << "," << c.tag_bits_total() << "," << c.valid_bits() << ","
                     << c.repl_bits() << "," << c.total_bits() << ","
                     << std::fixed << std::setprecision(3) << lat.effective_miss_penalty(c.block_bytes) << ","
                     << std::setprecision(4) << (row.avg_hit_rate * 100.0) << ","
                     << (row.worst_hit_rate * 100.0) << ","
                     << row.geomean_amat << "," << row.geomean_speedup << ","
                     << (row.is_pareto ? 1 : 0);
                for (const auto &r : row.per_trace) {
                    fout << "," << (r.hit_rate * 100.0) << "," << r.amat;
                }
                fout << "\n";
            }
            std::cout << C_MUTED << "[CSV] Exported " << rows.size() << " configs to " << csv_path << C_RESET << "\n";
        }
    }

    // 按用户指定字段排序输出总表
    std::vector<size_t> order = by_cost;
    if (sort_key == "amat") {
        std::sort(order.begin(), order.end(), [&](size_t a, size_t b) {
            return rows[a].geomean_amat < rows[b].geomean_amat;
        });
    } else if (sort_key == "hit") {
        std::sort(order.begin(), order.end(), [&](size_t a, size_t b) {
            return rows[a].avg_hit_rate > rows[b].avg_hit_rate;
        });
    }

    // ==================== 打印扫描总表 ====================
    print_heavy_rule(102);
    std::cout << "  " << C_TITLE << "cachesim 设计空间探索报告 (DSE Sweep)" << C_RESET
              << "   " << C_MUTED << "共 " << rows.size() << " 组配置 · "
              << traces.size() << " 份 Trace" << C_RESET << "\n";
    print_heavy_rule(102);

    std::cout << "  " << C_LABEL << "延迟模型  " << C_TEXT
              << "Hit=" << std::fixed << std::setprecision(2) << lat.hit_time
              << " · BaseMissPenalty=" << lat.miss_penalty
              << " · BurstBeat=" << lat.burst_beat;
    if (is_dcache) {
        std::cout << " · WritePenalty=" << lat.write_penalty
                  << " · WbPenalty=" << lat.wb_penalty
                  << " · WbBurstBeat=" << lat.wb_burst_beat
                  << " · WritePolicy=" << wpolicy_name(wpolicy);
    }
    std::cout << " · 区域过滤=" << (all_cacheable ? "OFF" : "ysyxSoC") << C_RESET << "\n";
    std::cout << "  " << C_LABEL << "基准配置  " << C_TEXT
              << (is_dcache ? "无 dCache 直连访存 (rd×Miss + wr×Write)"
                            : "64B / 4B / 1W (当前 icache.v)") << "  →  ";
    for (size_t i = 0; i < traces.size(); i++) {
        if (i > 0) std::cout << C_MUTED << " | " << C_TEXT;
        std::cout << traces[i].name << "(w=" << std::setprecision(1) << traces[i].weight
                  << ", " << fmt_u64(is_dcache ? traces[i].mem_ops.size() : traces[i].pcs.size())
                  << (is_dcache ? "条访存" : "条");
        if (!is_dcache) {
            std::cout << ", Hit=" << std::setprecision(2) << (base_res[i].hit_rate * 100.0)
                      << "%";
        }
        std::cout << ", AMAT=" << base_res[i].amat << ")";
    }
    std::cout << C_RESET << "\n\n";

    std::cout << "  " << C_LABEL
              << pad_l("最优", 4)
              << pad_r("容量", 6)
              << pad_r("块", 6)
              << pad_r("路", 5)
              << pad_r("组数", 6)
              << "  " << pad_l("策略", 5)
              << pad_r("总位宽(b)", 11)
              << pad_r("均命中%", 9)
              << pad_r("最低命中%", 10)
              << pad_r("Miss罚", 9)
              << pad_r("AMAT(拍)", 10)
              << pad_r("相对加速", 10)
              << C_RESET << "\n";
    print_rule(102);

    for (size_t idx : order) {
        const auto &row = rows[idx];
        if (pareto_only && !row.is_pareto) continue;
        const auto &c = row.cfg;

        const char *hit_col = (row.avg_hit_rate >= 0.95) ? C_GREEN :
                              (row.avg_hit_rate >= 0.85) ? C_AMBER : C_RED;
        const char *star = row.is_pareto ? "★" : " ";

        std::cout << "  "
                  << (row.is_pareto ? C_GREEN : C_MUTED) << pad_l(star, 4) << C_RESET
                  << C_BOLD  << std::right << std::setw(6) << fmt_size(c.size_bytes) << C_RESET
                  << C_TEXT  << std::setw(5) << c.block_bytes << "B"
                  << std::setw(4) << c.ways << "W"
                  << std::setw(6) << c.num_sets()
                  << "  " << std::left << std::setw(5) << (c.ways == 1 ? "DIR" : policy_name(c.policy))
                  << C_MUTED << std::right << std::setw(11) << fmt_u64(c.total_bits()) << C_RESET
                  << hit_col << std::setw(8) << std::fixed << std::setprecision(2) << (row.avg_hit_rate * 100.0) << "%" << C_RESET
                  << C_TEXT  << std::setw(9) << std::setprecision(2) << (row.worst_hit_rate * 100.0) << "%"
                  << C_MUTED << std::setw(9) << std::setprecision(1) << lat.effective_miss_penalty(c.block_bytes) << C_RESET
                  << C_TITLE << std::setw(10) << std::setprecision(3) << row.geomean_amat << C_RESET
                  << C_GREEN << std::setw(9) << std::setprecision(2) << row.geomean_speedup << "x" << C_RESET
                  << "\n";
    }

    // ==================== 帕累托最优前沿总结 ====================
    std::cout << "\n  " << C_SEC << "▸ 帕累托最优前沿 (Pareto Frontier: 相同/更低存储位宽下的最低 AMAT)" << C_RESET << "\n";
    print_rule(102);
    std::cout << "  " << C_LABEL
              << pad_l("配置 (容量/块/路/策略)", 24)
              << pad_r("总位宽(bits)", 12)
              << pad_r("元数据%", 10)
              << pad_r("均命中%", 10)
              << pad_r("AMAT(拍)", 10)
              << pad_r("较基准", 10)
              << pad_r("每增1Kb降AMAT", 14)
              << C_RESET << "\n";
    print_rule(102);

    for (size_t k = 0; k < pareto_indices.size(); k++) {
        const auto &row = rows[pareto_indices[k]];
        const auto &c   = row.cfg;
        double meta_pct = 100.0 * (double)(c.total_bits() - c.data_bits()) / (double)c.total_bits();

        std::string slope_str = "-";
        if (k > 0) {
            const auto &prev = rows[pareto_indices[k - 1]];
            double d_kbits = (double)(c.total_bits() - prev.cfg.total_bits()) / 1024.0;
            double d_amat  = prev.geomean_amat - row.geomean_amat;
            if (d_kbits > 1e-6) {
                std::ostringstream oss;
                oss << std::fixed << std::setprecision(3) << (d_amat / d_kbits);
                slope_str = oss.str();
            }
        }

        std::cout << "  "
                  << C_BOLD  << std::left  << std::setw(24) << c.label() << C_RESET
                  << C_TEXT  << std::right << std::setw(12) << fmt_u64(c.total_bits())
                  << C_MUTED << std::setw(9) << std::fixed << std::setprecision(1) << meta_pct << "%" << C_RESET
                  << C_GREEN << std::setw(9) << std::setprecision(2) << (row.avg_hit_rate * 100.0) << "%" << C_RESET
                  << C_TITLE << std::setw(10) << std::setprecision(3) << row.geomean_amat << C_RESET
                  << C_AMBER << std::setw(9) << std::setprecision(2) << row.geomean_speedup << "x" << C_RESET
                  << C_TEXT  << std::setw(14) << slope_str << C_RESET
                  << "\n";
    }
    print_heavy_rule(102);
    std::cout << C_MUTED
              << "  提示: 观察「每增1Kb降AMAT」一列突然断崖式变小的位置,即为最适合流片的性价比拐点。\n"
              << C_RESET;

    return 0;
}