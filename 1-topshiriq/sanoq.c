/* 10-variant, 1-masala: o'nlik sonni 2, 8 va 16 lik sanoq sistemasiga o'tkazish */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <limits.h>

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

/* n sonini asos (2, 8, 16) sanoq sistemasida ekranga chiqaradi */
void chiqar(int n, int asos)
{
    const char belgilar[] = "0123456789ABCDEF";
    char raqam[32];                  /* eng ko'pi 32 ta ikkilik raqam */
    unsigned int u = (unsigned int)n; /* manfiy son: qo'shimcha kod */
    int soni = 0;

    do {
        raqam[soni] = belgilar[u % asos];
        soni++;
        u /= asos;
    } while (u > 0);

    /* qoldiqlar teskari tartibda hosil bo'ladi */
    for (int i = soni - 1; i >= 0; i--)
        putchar(raqam[i]);
    putchar('\n');
}

int main(void)
{
    int n;

    printf("Butun son kiriting: ");
    if (!son_oqi(&n)) {
        printf("Xato: int oralig'idagi butun son kiriting.\n");
        return 1;
    }

    printf("Ikkilik:     ");
    chiqar(n, 2);
    printf("Sakkizlik:   ");
    chiqar(n, 8);
    printf("O'n oltilik: ");
    chiqar(n, 16);

    return 0;
}
