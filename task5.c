#include <stdio.h>
#include <sys/stat.h>
#include <unistd.h>

int main(int argc, char *argv[]) {
    if (argc != 3) {
        printf("Использование: %s <исходный_файл> <целевой_файл>\n", argv[0]);
        return 1;
    }

    struct stat info;
    if (stat(argv[1], &info) != 0) {
        printf("Не удалось прочитать свойства файла %s\n", argv[1]);
        return 1;
    }

    FILE *in = fopen(argv[1], "r");
    if (in == NULL) {
        printf("Не удалось открыть файл %s для чтения\n", argv[1]);
        return 1;
    }

    FILE *out = fopen(argv[2], "w");
    if (out == NULL) {
        printf("Не удалось создать файл %s\n", argv[2]);
        fclose(in);
        return 1;
    }

    int c;
    while ((c = getc(in)) != EOF) {
        if (putc(c, out) == EOF) {
            printf("Ошибка записи в файл %s\n", argv[2]);
            fclose(in);
            fclose(out);
            return 1;
        }
    }

    fclose(in);
    fclose(out);

    if (chmod(argv[2], info.st_mode) != 0) {
        printf("Не удалось установить права для %s\n", argv[2]);
        return 1;
    }

    printf("Файл '%s' успешно скопирован в '%s'\n", argv[1], argv[2]);
    return 0;
}

