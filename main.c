#include <inttypes.h>
#include <errno.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static void usage(void) {
    puts("Usage:\n"
         "  bitlab inspect VALUE\n"
         "  bitlab set VALUE BIT\n"
         "  bitlab clear VALUE BIT\n"
         "  bitlab test VALUE BIT\n"
         "  bitlab shift-left VALUE COUNT\n"
         "  bitlab shift-right VALUE COUNT\n"
         "  bitlab endian\n"
         "Values accept decimal or 0x-prefixed uint64; bit/count range is 0..63.");
}

static int parse_u64(const char *text, uint64_t *value) {
    if (!text || !*text || *text == '-') return 0;
    char *end = NULL;
    errno = 0;
    unsigned long long parsed = strtoull(text, &end, 0);
    if (errno == ERANGE || !end || end == text || *end) return 0;
    *value = (uint64_t)parsed;
    return 1;
}

static int parse_bit(const char *text, unsigned *bit) {
    uint64_t value;
    if (!parse_u64(text, &value) || value > 63) return 0;
    *bit = (unsigned)value;
    return 1;
}

static void print_binary(uint64_t value) {
    for (int bit = 63; bit >= 0; --bit) {
        putchar((value & (UINT64_C(1) << bit)) ? '1' : '0');
        if (bit % 8 == 0 && bit != 0) putchar(' ');
    }
}

int main(int argc, char **argv) {
    if (argc == 2 && (!strcmp(argv[1], "--help") || !strcmp(argv[1], "-h"))) {
        usage(); return 0;
    }
    if (argc == 2 && !strcmp(argv[1], "endian")) {
        const uint16_t marker = 1;
        puts(*(const unsigned char *)&marker ? "Host endianness: little-endian" : "Host endianness: big-endian");
        return 0;
    }
    if (argc == 3 && !strcmp(argv[1], "inspect")) {
        uint64_t value;
        if (!parse_u64(argv[2], &value)) { fprintf(stderr, "Invalid unsigned 64-bit value.\n"); return 2; }
        printf("decimal: %" PRIu64 "\nhex: 0x%016" PRIx64 "\nbinary: ", value, value);
        print_binary(value); putchar('\n');
        return 0;
    }
    if (argc == 4 && (!strcmp(argv[1], "set") || !strcmp(argv[1], "clear") || !strcmp(argv[1], "test") ||
                      !strcmp(argv[1], "shift-left") || !strcmp(argv[1], "shift-right"))) {
        uint64_t value;
        unsigned bit;
        if (!parse_u64(argv[2], &value) || !parse_bit(argv[3], &bit)) {
            fprintf(stderr, "Invalid value or bit/shift count (expected 0..63).\n"); return 2;
        }
        if (!strcmp(argv[1], "test")) {
            printf("bit %u is %s\n", bit, (value & (UINT64_C(1) << bit)) ? "set" : "clear");
        } else {
            if (!strcmp(argv[1], "set")) value |= UINT64_C(1) << bit;
            else if (!strcmp(argv[1], "clear")) value &= ~(UINT64_C(1) << bit);
            else if (!strcmp(argv[1], "shift-left")) value <<= bit;
            else value >>= bit;
            printf("decimal: %" PRIu64 "\nhex: 0x%016" PRIx64 "\nbinary: ", value, value);
            print_binary(value); putchar('\n');
        }
        return 0;
    }
    usage();
    return 2;
}
