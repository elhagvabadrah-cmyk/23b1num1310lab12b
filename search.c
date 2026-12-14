#include "search.h"

#include <stdint.h>

/*
 * TODO 1: Bad-character rightmost хүснэгт байгуулах
 */
void bm_build_rightmost(const unsigned char *pattern, size_t m,
                        ptrdiff_t right[256])
{
    /* Бүх байтын анхны утга -1 */
    for (size_t c = 0; c < 256; c++)
        right[c] = -1;

    /* Байт бүрийн хамгийн сүүлийн байрлалыг хадгалах */
    for (size_t j = 0; j < m; j++)
        right[pattern[j]] = (ptrdiff_t)j;
}

/*
 * TODO 2: Boyer-Moore bad-character хайлт
 */
int search_all(const unsigned char *text, size_t n,
               const unsigned char *pattern, size_t m,
               match_fn emit, void *context)
{
    ptrdiff_t right[256];

    /* Оролтын шалгалт */
    if (pattern == NULL || m == 0 || emit == NULL)
        return SEARCH_BAD_ARGUMENT;

    if (n > 0 && text == NULL)
        return SEARCH_BAD_ARGUMENT;

    if (m > (size_t)PTRDIFF_MAX)
        return SEARCH_BAD_ARGUMENT;

    /* Хэв текстээс урт бол */
    if (n < m)
        return SEARCH_OK;

    /* Rightmost хүснэгт байгуулах */
    bm_build_rightmost(pattern, m, right);

    size_t i = 0;

    while (i <= n - m) {

        ptrdiff_t j = (ptrdiff_t)m - 1;

        /* Баруунаас зүүн тийш харьцуулах */
        while (j >= 0 &&
               pattern[j] == text[i + (size_t)j]) {
            j--;
        }

        /* Бүтэн таарсан */
        if (j < 0) {

            if (emit(i, context) != 0)
                return SEARCH_OUTPUT_ERROR;

            /* Давхцсан тааралтыг хадгалах */
            i++;
        }
        else {

            unsigned char c = text[i + (size_t)j];

            /* Bad-character шилжилт */
            ptrdiff_t shift = j - right[c];

            if (shift < 1)
                shift = 1;

            i += (size_t)shift;
        }
    }

    return SEARCH_OK;
}