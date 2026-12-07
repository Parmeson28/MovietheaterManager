#include <stdio.h>
#include <stdint.h>
#include "../include/movies.h"
#include "../include/sessions.h"
#include "../include/io_validation.h"


static void confirm_to_continue(){
    printf("===================================\n");
    printf("\nPressione Enter para continuar...\n");
    clear_stdin_buffer();
    getchar();
    printf("\033[1;1H\033[2J");
}


static void list_movies(MovieCatalog *catalog) {
    

    if (catalog == NULL || catalog->count == 0) {
        printf("\nNenhum filme cadastrado ainda.\n");
        confirm_to_continue();
        return;
    }

    printf("\n=== Filmes Cadastrados ===\n");
    for (size_t i = 0; i < catalog->count; i++) {
        print_movie(&catalog->items[i]);
    }

    confirm_to_continue();
}

static void list_movies_for_session(MovieCatalog *catalog) {
    

    if (catalog == NULL || catalog->count == 0) {
        printf("\nNenhum filme cadastrado ainda.\n");
        confirm_to_continue();
        return;
    }

    printf("\n=== Filmes Cadastrados ===\n");
    for (size_t i = 0; i < catalog->count; i++) {
        print_movie(&catalog->items[i]);
    }

}


static void scan_movie(MovieCatalog * c){
    int min_age;
    char name[MAX_TITLE_LEN];
    printf("Digite o nome do filme:\n");
    scanf("%99[^\n]" , name);
    printf("Digite a idade indicativa:\n");
    scanf("%d" , &min_age);

    if (min_age < 0) {
        printf("Erro: a idade indicativa nao pode ser negativa.\n");
        confirm_to_continue();
        return;
    }
    
    if (add_movie(c, name, min_age) >= 0) {
        printf("Preview do filme:\n");
        printf("===================================\n");
        printf("| Nome.............: %s\n", name);
        if (min_age == 0) {
            printf("| Classificacao....: Livre\n");
        } else {
            printf("| Classificacao....: %d anos\n", min_age);
        }
        printf("| Publico total....: %d pessoas\n", 0);
        
        confirm_to_continue();
    }
    
}

static void handle_add_session(SessionSchedule *schedule, MovieCatalog *catalog) {
    if (catalog->count == 0) {
        printf("\nCadastre ao menos um filme antes de registrar sessoes.\n");
        confirm_to_continue();
        return;
    }

    list_movies_for_session(catalog);

    int movie_id = 0;
    int weekday = 0;
    int start_hour = 0;
    int audience = 0;

    if (read_int("\nID do filme: ", &movie_id) != 0) {
        return;
    }
    if (validate_existing_movie(catalog, movie_id) == NULL) {
        printf("Erro: filme com ID %d nao existe no catalogo.\n", movie_id);
        return;
    }

    if (read_int("Dia da semana (1=Dom, 2=Seg, 3=Ter, 4=Qua, 5=Qui, 6=Sex, 7=Sab): ", &weekday) != 0) {
        return;
    }
    if (!is_valid_weekday(weekday)) {
        printf("Erro: dia da semana deve ser de 1 a 7 (domingo a sabado).\n");
        return;
    }

    if (read_int("Hora de inicio (0 a 23): ", &start_hour) != 0) {
        return;
    }

    if (read_int("Publico da sessao: ", &audience) != 0) {
        return;
    }
    if (!is_valid_audience(audience)) {
        printf("Erro: o publico nao pode ser negativo.\n");
        return;
    }

    int session_id = add_session(schedule, catalog, movie_id, weekday, start_hour, audience);
    if (session_id < 0) {
        printf("Erro ao cadastrar sessao (codigo %d).\n", session_id);
        return;
    }

    printf("Sessao cadastrada com sucesso! ID da sessao: %d\n", session_id);
    confirm_to_continue();
}

static void print_menu(void) {
    printf("\n================ CINEMA SESSIONS ================\n");
    printf("1. Cadastrar filme\n");
    printf("2. Listar filmes\n");
    printf("3. Cadastrar sessao da semana\n");
    printf("4. Listar sessoes da semana\n");
    printf("0. Sair\n");
    printf("=================================================\n");
}


int main(){
    MovieCatalog catalog;
    SessionSchedule schedule;

    if (init_movie_catalog(&catalog, INITIAL_MOVIE_CAPACITY) != 0) {
        fprintf(stderr, "Falha ao inicializar catalogo de filmes.\n");
        return 1;
    }

    if (init_session_schedule(&schedule, INITIAL_SESSION_CAPACITY) != 0) {
        fprintf(stderr, "Falha ao inicializar agenda de sessoes.\n");
        free_movie_catalog(&catalog);
        return 1;
    }

    int option = -1;
    do {
        print_menu();
        if (read_int("Escolha uma opcao: ", &option) != 0) {
            break;
        }

        switch (option) {
            case 1:
                scan_movie(&catalog);
                break;
            case 2:
                list_movies(&catalog);
                break;
            case 3:
                handle_add_session(&schedule, &catalog);
                break;
            case 4:
                print_schedule(&schedule, &catalog);
                confirm_to_continue();
                break;
            case 0:
                printf("Encerrando e liberando memoria...\n");
                break;
            default:
                printf("Opcao invalida.\n");
                break;
        }
    } while (option != 0);

    free_session_schedule(&schedule);
    free_movie_catalog(&catalog);
    return 0;
}
