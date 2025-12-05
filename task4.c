#include <stdio.h>
#include <stdlib.h>

int main(int argc, char *argv[]) {
    if (argc != 3) {
        printf("Использование: %s <файл> <N>\n", argv[0]);
        return 1;
    }

    FILE *f = fopen(argv[1], "r");
    if (f == NULL) {
        printf("Не удалось открыть файл\n");
        return 1;
    }

    int N = atoi(argv[2]);
    int lines = 0;
    int c;

    while ((c = getc(f)) != EOF) {
        putc(c, stdout);

        if (c == '\n') {
            lines++;
            if (N > 0 && lines % N == 0) {
                printf("Нажмите Enter для продолжения\n");
                getc(stdin); 
            }
        }
    }

    fclose(f);
    return 0;
}

