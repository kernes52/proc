#include "getline.h"
#include <stdlib.h>
#include <string.h>

ssize_t custom_getline(char **lineptr, size_t *n, const char *source) {
    if (!lineptr || !n || !source) return -1; //перевірка на пустий параметр

    size_t need = strlen(source) + 1; 
    if (*lineptr == NULL || *n < need) {
        char *buf = (char*)realloc(*lineptr, need); //видиляємо память 
        if (!buf) return -1;
        *lineptr = buf;
        *n = need;
    }

    memcpy(*lineptr, source, need);  //копіюємо строку
    return (ssize_t)(need - 1); // -/0
}
