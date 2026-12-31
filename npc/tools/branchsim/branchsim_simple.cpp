#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>

#ifndef PHT_BITS
#define PHT_BITS 6
#endif
#define PHT_SIZE (1 << PHT_BITS)

struct BtraceHeader{
    char     magic[4];
    uint32_t version;
    uint64_t total_insts;
};

struct BtraceRec {
    uint32_t pc;
    uint32_t inst;
    uint32_t next_pc;
};

static uint8_t pht[PHT_SIZE];

int main(int argc, char *argv[]) {
    if(argc < 2) {
        printf("Usage: %s <branch.btrace>\n",argv[0]);
        return 1;
    }

    FILE *fp = fopen(argv[1],"rb");
    if(!fp){
        perror("fopen");
        return 1;
    }

    struct BtraceHeader hdr;
    if (fread(&hdr, sizeof(hdr), 1, fp) != 1 || memcmp(hdr.magic, "BTRC", 4) !=0) {
        printf("Invalid btrace header!\n");
        fclose(fp);
        return 1;
    }

    memset(pht, 1, sizeof(pht));

    uint64_t br_total = 0, jal_cnt = 0, jalr_cnt = 0;
    uint64_t nt_hit = 0, btfnt_hit = 0, bimodal_hit = 0;

    struct BtraceRec rec;

    while (fread(&rec, sizeof(rec), 1, fp) == 1) {
        uint32_t opcode = rec.inst & 0x7f;
        if (opcode == 0x6f) { jal_cnt++;  continue; }
        if (opcode == 0x67) { jalr_cnt++; continue; }
        if (opcode != 0x63) continue; 

        br_total++;
        bool taken = (rec.next_pc != rec.pc + 4);

        if(!taken) nt_hit++;

        bool pred_btfnt = ((rec.inst >> 31) != 0);
        if (pred_btfnt == taken) btfnt_hit++;


        uint32_t idx = (rec.pc >> 2) & (PHT_SIZE - 1);

        bool pred_2b = (pht[idx] >= 2);
        if (pred_2b == taken) bimodal_hit++;

        if (taken) {
            if (pht[idx] < 3) pht[idx]++;
        } else {
            if (pht[idx] > 0) pht[idx]--;
        }
    }

    fclose(fp);

    double nt_acc      = br_total ? 100.0 * (double)nt_hit      / (double)br_total : 0.0;
    double btfnt_acc   = br_total ? 100.0 * (double)btfnt_hit   / (double)br_total : 0.0;
    double bimodal_acc = br_total ? 100.0 * (double)bimodal_hit / (double)br_total : 0.0;

    printf("total_insts = %lu\n", (unsigned long)hdr.total_insts);
    printf("branch      = %lu, jal = %lu, jalr = %lu\n",(unsigned long)br_total, (unsigned long)jal_cnt, (unsigned long)jalr_cnt);
    printf("Always-NT : hit = %lu, miss = %lu, acc = %.2f%%\n",(unsigned long)nt_hit, (unsigned long)(br_total - nt_hit), nt_acc);
    printf("BTFNT     : hit = %lu, miss = %lu, acc = %.2f%%\n",(unsigned long)btfnt_hit, (unsigned long)(br_total - btfnt_hit), btfnt_acc);
    printf("2-bit(%d) : hit = %lu, miss = %lu, acc = %.2f%%\n",PHT_SIZE, (unsigned long)bimodal_hit, (unsigned long)(br_total - bimodal_hit), bimodal_acc);
    
    return 0;
}

