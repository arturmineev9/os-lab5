#include <stdio.h>

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Использование: %s <имя_файла>\n", argv[0]);
        return 1;
    }

    FILE *out = fopen(argv[1], "w");
    if (out == NULL) {
        perror("Не удалось создать файл");
        return 1;
    }

    printf("Введите текст (нажмите Ctrl+D для завершения):\n");

    int ch;
    while ((ch = fgetc(stdin)) != EOF) {
        if (fputc(ch, out) == EOF) {
            perror("Ошибка записи в файл");
            fclose(out);
            return 1;
        }
    }

    if (fclose(out) != 0) {
        perror("Ошибка при закрытии файла");
        return 1;
    }

    printf("\nТекст сохранён в файл '%s'\n", argv[1]);
    return 0;
}

