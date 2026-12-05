#include "io_validation.h"
#include <stdio.h>
#include <string.h>

int is_valid_weekday(int weekday) {
    return (weekday >= 1 && weekday <= 7) ? 1 : 0;
}

int is_valid_audience(int audience) {
    return (audience >= 0) ? 1 : 0;
}

void clear_stdin_buffer(void) {
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF) {

    }
}

int read_int(const char *prompt, int *out_value) {
    if (out_value == NULL) {
        return -1;
    }

    while (1) {
        if (prompt != NULL) {
            printf("%s", prompt);
        }

        int value = 0;
        int matched = scanf("%d", &value);
        clear_stdin_buffer();

        if (matched == 1) {
            *out_value = value;
            return 0;
        }

        printf("Entrada invalida! Digite um numero inteiro.\n");
    }
}

int read_line(const char *prompt, char *buffer, size_t size) {
    if (buffer == NULL || size == 0) {
        return -1;
    }

    if (prompt != NULL) {
        printf("%s", prompt);
    }

    if (fgets(buffer, (int)size, stdin) == NULL) {
        buffer[0] = '\0';
        return -1;
    }

    size_t len = strlen(buffer);
    if (len > 0 && buffer[len - 1] == '\n') {
        buffer[len - 1] = '\0';
    } else {
        clear_stdin_buffer();
    }

    return 0;
}

Movie *validate_existing_movie(const MovieCatalog *catalog, int movie_id) {
    return find_movie_by_id_const(catalog, movie_id);
}
