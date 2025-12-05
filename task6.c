#include <stdio.h>
#include <stdlib.h>
#include <dirent.h>

void list_dir(const char *path) {
    printf("Содержимое каталога '%s':\n", path);

    DIR *dir = opendir(path);
    if (dir == NULL) {
        perror("Ошибка открытия каталога");
        return;
    }

    struct dirent *entry;
    while ((entry = readdir(dir)) != NULL) {
        printf("  %s\n", entry->d_name);
    }

    if (closedir(dir) != 0) {
        perror("Ошибка закрытия каталога");
    }
    printf("\n");
}

int main(int argc, char *argv[]) {
    list_dir(".");

    if (argc == 2) {
        list_dir(argv[1]);
    } else if (argc > 2) {
        printf("Использование: %s [каталог]\n", argv[0]);
        return 1;
    }

    return 0;
}
