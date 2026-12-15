#include <stdio.h>
#include <stdlib.h>

void inspect_memory(const void* ptr, size_t bytes) {
    const unsigned char* p = ptr;
    size_t i = 0;
    while (i < bytes) {
        printf("%p: %02X %c\n", p + i, p[i], (p[i] >= 32 && p[i] <= 126) ? p[i] : '.');
        i = i + 1;
    }
}

void* my_memcpy(void* dest, const void* src, size_t n) {
    unsigned char* d = dest;
    const unsigned char* s = src;
    size_t i = 0;
    while (i < n) {
        d[i] = s[i];
        i = i + 1;
    }
    return dest;
}

void secure_zero(void* ptr, size_t n) {
    unsigned char* p = ptr;
    size_t i = 0;
    while (i < n) {
        p[i] = 0;
        i = i + 1;
    }
}

int main() {
    int* arr = malloc(5 * sizeof(int));
    if (arr == NULL) return 1;

    int i = 0;
    while (i < 5) {
        arr[i] = (i + 1) * 10;
        i = i + 1;
    }

    inspect_memory(arr, 5 * sizeof(int));

    int src[5] = {1, 2, 3, 4, 5};
    int dst[5];
    my_memcpy(dst, src, sizeof(src));

    secure_zero(arr, 5 * sizeof(int));

    free(arr);
    arr = NULL;

    return 0;
}
