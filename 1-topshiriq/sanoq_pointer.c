/* 10-variant, 2-masala: natijani chaqiruvchi bergan buferga yozish (pointerlar) */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <limits.h>

#define BUF_HAJM 33   /* 32 ta ikkilik raqam + '\0' */

/* Satrdan int o'qiydi. Muvaffaqiyatli bo'lsa 1, aks holda 0 qaytaradi. */
int son_oqi(int *natija)
{
    char satr[64];
    char *oxiri;
    long x;

    if (fgets(satr, sizeof satr, stdin) == NULL)
        return 0;

    /* satr buferga sig'magan bo'lsa, qoldig'ini tashlab, rad etamiz */
    if (strchr(satr, '\n') == NULL && !feof(stdin)) {
        int c;
        while ((c = getchar()) != '\n' && c != EOF)
            ;
        return 0;
    }

    errno = 0;
    x = strtol(satr, &oxiri, 10);

    if (oxiri == satr)                       /* birorta ham raqam yo'q */
        return 0;
    while (*oxiri == ' ' || *oxiri == '\t' || *oxiri == '\r')
        oxiri++;
    if (*oxiri != '\n' && *oxiri != '\0')    /* sondan keyin ortiqcha belgi */
        return 0;
    if (errno == ERANGE || x < INT_MIN || x > INT_MAX)
        return 0;

    *natija = (int)x;
    return 1;
}

/* n ni asos sanoq sistemasiga o'tkazib, natijani buf ga yozadi.
   buf hajmi kamida BUF_HAJM bayt bo'lishi kerak. */
void otkaz(int n, int asos, char *buf)
{
    const char *belgilar = "0123456789ABCDEF";
    unsigned int u = (unsigned int)n; /* manfiy son: qo'shimcha kod */
    char *p = buf;

    /* 1) raqamlarni teskari tartibda yozamiz */
    do {
        *p = *(belgilar + u % asos);
        p++;
        u /= asos;
    } while (u > 0);
    *p = '\0';

    /* 2) satrni o'z joyida teskari aylantiramiz */
    char *chap = buf;
    char *ong = p - 1;
    while (chap < ong) {
        char vaqt = *chap;
        *chap = *ong;
        *ong = vaqt;
        chap++;
        ong--;
    }
}

int main(void)
{
    int n;
    char buf[BUF_HAJM];

    printf("Butun son kiriting: ");
    if (!son_oqi(&n)) {
        printf("Xato: int oralig'idagi butun son kiriting.\n");
        return 1;
    }

    otkaz(n, 2, buf);
    printf("Ikkilik:     %s\n", buf);
    otkaz(n, 8, buf);
    printf("Sakkizlik:   %s\n", buf);
    otkaz(n, 16, buf);
    printf("O'n oltilik: %s\n", buf);

    printf("n o'zgaruvchisining manzili: %p\n", (void *)&n);
    printf("buf buferining boshlanish manzili: %p\n", (void *)buf);

    return 0;
}
