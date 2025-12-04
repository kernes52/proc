#include "getline.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

int main(void) {
    char *line = NULL;
    size_t len = 0;
    ssize_t nread;

    //звичайний рядок
    const char *s1 = "Hello, world!";
    nread = custom_getline(&line, &len, s1);
    assert(nread == (ssize_t)strlen(s1));
    assert(strcmp(line, s1) == 0);
    printf("Тест 1 пройдено\n");

    //порожній рядок 
    const char *s2 = "";
    nread = custom_getline(&line, &len, s2);
    assert(nread == 0);
    assert(strcmp(line, s2) == 0);
    printf("Тест 2 пройдено\n");

    //рядок довший за попередній (перевірка realloc) 
    const char *s3 = "This is a much longer line than before...";
    nread = custom_getline(&line, &len, s3);
    assert(nread == (ssize_t)strlen(s3));
    assert(strcmp(line, s3) == 0);
    printf("Тест 3 пройдено\n");

    free(line);
    printf("Усі тести для getline пройдено успішно\n");
    return 0;
}
