#define _POSIX_C_SOURCE 200809L
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <dirent.h>
#include <sys/stat.h>
#include <unistd.h>

void process_dir(const char *path, FILE *log);

int main(int argc, char *argv[]) {
    if (argc != 3) {
        fprintf(stderr, "Использование: %s <каталог> <файл_отчёта>\n", argv[0]);
        return 1;
    }

    FILE *log = fopen(argv[2], "w");
    if (!log) {
        perror("Не удалось создать файл отчёта");
        return 1;
    }

    process_dir(argv[1], log);

    fclose(log);
    return 0;
}

void process_dir(const char *path, FILE *log) {
    DIR *dir = opendir(path);
    if (!dir) {
        fprintf(stderr, "Ошибка открытия: %s\n", path);
        return;
    }

    long long total_size = 0;
    int file_count = 0;
    off_t max_size = -1;
    char max_name[1024] = "";

    struct dirent *entry;
    while ((entry = readdir(dir)) != NULL) {
        if (strcmp(entry->d_name, ".") == 0 || strcmp(entry->d_name, "..") == 0)
            continue;

        char full_path[2048];
        snprintf(full_path, sizeof(full_path), "%s/%s", path, entry->d_name);

        struct stat st;
        if (stat(full_path, &st) != 0) {
            perror(full_path);
            continue;
        }

        if (S_ISDIR(st.st_mode)) {
            process_dir(full_path, log);
        } else if (S_ISREG(st.st_mode)) {
            total_size += st.st_size;
            file_count++;
            if (st.st_size > max_size) {
                max_size = st.st_size;
                strncpy(max_name, entry->d_name, sizeof(max_name) - 1);
            }
        }
    }

    closedir(dir);

    printf("Каталог: %s\n", path);
    printf("  Файлов: %d\n", file_count);
    printf("  Общий размер: %lld байт\n", total_size);
    if (file_count > 0) {
        printf("  Самый большой файл: %s (%ld байт)\n", max_name, (long)max_size);
    }
    printf("\n");

    fprintf(log, "Каталог: %s\n", path);
    fprintf(log, "  Файлов: %d\n", file_count);
    fprintf(log, "  Общий размер: %lld байт\n", total_size);
    if (file_count > 0) {
        fprintf(log, "  Самый большой файл: %s (%ld байт)\n", max_name, (long)max_size);
    }
    fprintf(log, "\n");
}
