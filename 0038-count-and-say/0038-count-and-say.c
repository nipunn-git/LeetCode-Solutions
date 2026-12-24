#include <stdlib.h>

static char* rle_encode(const char* s) {
    size_t len = 0;
    while (s[len] != '\0') {
        len++;
    }

    /* Worst-case RLE length is 2 * len + 1 (for '\0'). */
    char* out = (char*)malloc(len * 2 + 1);
    if (out == NULL) {
        return NULL;
    }

    size_t i = 0;
    size_t out_idx = 0;

    while (i < len) {
        char ch = s[i];
        size_t count = 1;
        while (i + count < len && s[i + count] == ch) {
            count++;
        }

        /* Write count in base 10 without sprintf/stdio. */
        char digits[32];
        int d_len = 0;
        size_t tmp = count;
        while (tmp > 0) {
            digits[d_len++] = (char)('0' + (tmp % 10));
            tmp /= 10;
        }
        while (d_len > 0) {
            out[out_idx++] = digits[--d_len];
        }

        out[out_idx++] = ch;
        i += count;
    }

    out[out_idx] = '\0';
    return out;
}

char* countAndSay(int n) {
    char* curr = (char*)malloc(2);
    if (curr == NULL) {
        return NULL;
    }
    curr[0] = '1';
    curr[1] = '\0';

    for (int step = 2; step <= n; step++) {
        char* next = rle_encode(curr);
        free(curr);
        curr = next;
        if (curr == NULL) {
            return NULL;
        }
    }

    return curr;
}