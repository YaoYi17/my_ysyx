#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>

#ifndef OFFSET_BITS
#define OFFSET_BITS 4
#endif
#ifndef INDEX_BITS
#define INDEX_BITS  1
#endif
#define NUM_SETS (1 << INDEX_BITS)

struct CacheLine{
    bool     valid;
    uint32_t tag;
};

static struct CacheLine cache[NUM_SETS];

static bool is_cacheable(uint32_t addr) {
    uint32_t region = addr >> 28;
    return region == 0x3 || region == 0x8 || region == 0x9 || region == 0xa || region == 0xb;
}

int main(int argc, char *argv[]){
    if(argc < 2){
        printf("Usage: %s <pc_trace.bin>\n", argv[0]);
        return 1;
    }

    FILE *fp = fopen(argv[1], "rb");
    if(!fp){
        perror("fopen");
        return 1;
    }

    uint64_t hits = 0, misses = 0, bypass = 0;
    uint32_t addr;

    while (fread(&addr, sizeof(uint32_t), 1, fp) == 1){
        if(!is_cacheable(addr)){
            bypass++;
            continue;
        }

        uint32_t index = (addr >> OFFSET_BITS) & (NUM_SETS - 1);
        uint32_t tag   = addr >> (OFFSET_BITS + INDEX_BITS);

        if(cache[index].valid && cache[index].tag == tag){
            hits++;
        } else {
            misses++;
            cache[index].valid = true;
            cache[index].tag   = tag;
        }
    }
    fclose(fp);

    uint64_t total = hits + misses;
    double hit_rate = (total > 0) ? (100.0 * (double)hits / (double)total) : 0.0;
    printf("total    = %lu\n", (unsigned long)total);
    printf("hits     = %lu\n", (unsigned long)hits);
    printf("misses   = %lu\n", (unsigned long)misses);
    printf("bypass   = %lu\n", (unsigned long)bypass);
    printf("hit_rate = %.2f%%\n", hit_rate);

    return 0;
}

