#include <stdio.h>
#include <stdlib.h>

void inspect_memory(const void* ptr, size_t bytes)
{
    const unsigned char* p = (const unsigned char*)ptr;

    for (size_t i = 0; i < bytes; i++)
    {
        unsigned char value = *(p + i);

        char symbol;
        if (value >= 32 && value <= 126)
            symbol = (char)value;
        else
            symbol = '.';

        printf("%p  %02X  %c\n", (void*)(p + i), value, symbol);
    }
}

void* my_memcpy(void* dest, const void* src, size_t n)
{
    unsigned char* d = (unsigned char*)dest;
    const unsigned char* s = (const unsigned char*)src;

    for (size_t i = 0; i < n; i++)
        *(d + i) = *(s + i);

    return dest;
}

void secure_zero(void* ptr, size_t n)
{
    volatile unsigned char* p = (volatile unsigned char*)ptr;

    for (size_t i = 0; i < n; i++)
        *(p + i) = 0;
}

int main(void)
{
    int* arr = (int*)malloc(5 * sizeof(int));

    *(arr + 0) = 10;
    *(arr + 1) = 20;
    *(arr + 2) = 30;
    *(arr + 3) = 40;
    *(arr + 4) = 50;

    inspect_memory(arr, 5 * sizeof(int));

    int copy[5];
    my_memcpy(copy, arr, 5 * sizeof(int));

    secure_zero(arr, 5 * sizeof(int));

    free(arr);
    arr = NULL;

    return 0;
}
