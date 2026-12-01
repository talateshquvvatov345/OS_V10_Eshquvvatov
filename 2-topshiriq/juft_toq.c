/* 2-topshiriq, 10-variant:
   dinamik massivdagi juft va toq sonlarni ikkita aniq o'lchamli massivga ajratish */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <limits.h>

#define MAX_N 1000000

/* Bitta satrdan bitta int o'qiydi: 1 - muvaffaqiyatli, 0 - xato */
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

    if (oxiri == satr)
        return 0;
    while (*oxiri == ' ' || *oxiri == '\t' || *oxiri == '\r')
        oxiri++;
    if (*oxiri != '\n' && *oxiri != '\0')
        return 0;
    if (errno == ERANGE || x < INT_MIN || x > INT_MAX)
        return 0;

    *natija = (int)x;
    return 1;
}

/* a massivini juft va toq massivlarga ajratadi.
   Yangi massivlar va ularning o'lchamlari pointerlar orqali qaytariladi.
   Qaytish qiymati: 1 - muvaffaqiyatli, 0 - xotira ajratilmadi. */
int ajrat(const int *a, int n, int **juft, int *juft_soni,
          int **toq, int *toq_soni)
{
    int j = 0, t = 0;

    *juft = NULL;
    *toq = NULL;

    /* 1) aniq o'lchamni bilish uchun avval sanaymiz */
    for (int i = 0; i < n; i++) {
        if (*(a + i) % 2 == 0)
            j++;
        else
            t++;        /* manfiy toq sonda qoldiq -1 bo'ladi */
    }
    *juft_soni = j;
    *toq_soni = t;

    /* 2) xotira ajratamiz (bo'sh massiv uchun ajratilmaydi) */
    if (j > 0) {
        *juft = malloc(j * sizeof **juft);
        if (*juft == NULL)
            return 0;
    }
    if (t > 0) {
        *toq = malloc(t * sizeof **toq);
        if (*toq == NULL) {
            free(*juft);
            *juft = NULL;
            return 0;
        }
    }

    /* 3) elementlarni ko'chiramiz */
    int *pj = *juft;
    int *pt = *toq;
    for (int i = 0; i < n; i++) {
        if (*(a + i) % 2 == 0)
            *pj++ = *(a + i);
        else
            *pt++ = *(a + i);
    }
    return 1;
}

/* Massivni nomi bilan chiqaradi */
void chiqar(const char *nom, const int *a, int n)
{
    printf("%s (%d ta):", nom, n);
    if (n == 0)
        printf(" bo'sh");
    for (int i = 0; i < n; i++)
        printf(" %d", *(a + i));
    printf("\n");
}

int main(void)
{
    int n;
    int *a = NULL, *juft = NULL, *toq = NULL;
    int juft_soni = 0, toq_soni = 0;

    printf("Massiv o'lchamini kiriting (1..%d): ", MAX_N);
    if (!son_oqi(&n) || n <= 0 || n > MAX_N) {
        printf("Xato: o'lcham 1 dan %d gacha butun son bo'lishi kerak.\n", MAX_N);
        return 1;
    }

    a = malloc(n * sizeof *a);
    if (a == NULL) {
        printf("Xato: xotira ajratilmadi.\n");
        return 1;
    }

    for (int i = 0; i < n; i++) {
        printf("%d-element: ", i + 1);
        if (!son_oqi(a + i)) {
            printf("Xato: butun son kiriting.\n");
            free(a);
            return 1;
        }
    }

    if (!ajrat(a, n, &juft, &juft_soni, &toq, &toq_soni)) {
        printf("Xato: xotira ajratilmadi.\n");
        free(a);
        return 1;
    }

    chiqar("Asl massiv", a, n);
    chiqar("Juft sonlar", juft, juft_soni);
    chiqar("Toq sonlar", toq, toq_soni);

    free(a);
    free(juft);     /* free(NULL) xavfsiz */
    free(toq);

    return 0;
}
