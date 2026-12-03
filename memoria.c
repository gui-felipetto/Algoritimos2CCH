/* Jogo da memória - Algoritmos II. Versão de testes para o terminal do Windows. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>
#include <time.h>
#include <windows.h>

typedef struct Pessoa { int pontos; } Pessoa;
typedef struct { int face, encontrada; } Carta;

typedef struct {
    Carta **matriz;
    int linhas, colunas;
    int numero_salvo; /* Zero enquanto a partida ainda não tem arquivo próprio. */
    Pessoa jogador;
    /* zero indica nenhuma escolha; as posições visíveis começam em 1. */
    int primeira, segunda;
} Partida;

enum { MENU = -1, SAIR = -2, CONTINUAR = -3, INVALIDA = -4, FINALIZOU = -5 };

/* Aceita uma posição, M para menu, S para sair ou Enter para confirmar o par. */
static int entrada(void) {
    char linha[80], palavra[80], sobra, *fim;
    long numero;
    if (!fgets(linha, sizeof linha, stdin)) return SAIR;
    if (!strchr(linha, '\n') && !feof(stdin)) {
        int c;
        do { c = getchar(); } while (c != '\n' && c != EOF);
        return INVALIDA;
    }
    /* Uma linha vazia confirma o par; duas palavras não são uma escolha válida. */
    switch (sscanf(linha, "%79s %c", palavra, &sobra)) {
        case EOF: return CONTINUAR;
        case 2: return INVALIDA;
    }
    if (!strcmp(palavra, "M") || !strcmp(palavra, "m")) return MENU;
    if (!strcmp(palavra, "S") || !strcmp(palavra, "s")) return SAIR;
    numero = strtol(palavra, &fim, 10);
    if (*fim != '\0' || numero < 0 || numero >= INT_MAX) return INVALIDA;
    return (int)numero;
}

/* As linhas apontam para um único bloco de cartas. Ambos os blocos são liberados juntos. */
static int alocar(Partida *p, int linhas, int colunas) {
    int i;
    p->matriz = malloc((size_t)linhas * sizeof *p->matriz);
    if (!p->matriz) return 0;
    p->matriz[0] = calloc((size_t)(linhas * colunas), sizeof(Carta));
    if (!p->matriz[0]) { free(p->matriz); p->matriz = NULL; return 0; }
    for (i = 1; i < linhas; i++) p->matriz[i] = p->matriz[0] + i * colunas;
    p->linhas = linhas;
    p->colunas = colunas;
    return 1;
}

static void liberar(Partida *p) {
    if (p->matriz) { free(p->matriz[0]); free(p->matriz); }
    *p = (Partida){0};
}

static Carta *carta(Partida *p, int pos) {
    return &p->matriz[(pos - 1) / p->colunas][(pos - 1) % p->colunas];
}

static int nova(Partida *p) {
    int linhas, colunas, i, total;
    for (;;) {
        puts("Quantidade de cartas\n1 - 18 cartas\n2 - 20 cartas\n3 - 22 cartas\nM - Menu | S - Sair");
        switch (entrada()) {
            case 1: linhas = 6; colunas = 3; break;
            case 2: linhas = 5; colunas = 4; break;
            case 3: linhas = 2; colunas = 11; break;
            case MENU: return MENU;
            case SAIR: return SAIR;
            default: puts("Essa opção não existe."); continue;
        }
        break;
    }
    if (!alocar(p, linhas, colunas)) { puts("Memória insuficiente."); return MENU; }
    total = linhas * colunas;
    /* Cada letra aparece duas vezes. As trocas mudam a ordem e preservam os pares. */
    for (i = 0; i < total; i++) p->matriz[0][i].face = i / 2;
    for (i = total - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        Carta temp = p->matriz[0][i];
        p->matriz[0][i] = p->matriz[0][j];
        p->matriz[0][j] = temp;
    }
    return CONTINUAR;
}

static int terminou(Partida *p) {
    int i;
    for (i = 1; i <= p->linhas * p->colunas; i++)
        if (!carta(p, i)->encontrada) return 0;
    return 1;
}

static void mostrar(Partida *p) {
    int l, c;
    system("cls"); /* Oculta as faces mostradas na jogada anterior. */
    printf("Pontuação: %d\n", p->jogador.pontos);
    for (l = 0; l < p->linhas; l++) {
        for (c = 0; c < p->colunas; c++) {
            int pos = l * p->colunas + c + 1;
            Carta atual = p->matriz[l][c];
            if (atual.encontrada) printf("       ");
            else if (pos == p->primeira || pos == p->segunda)
                printf("%02d:[%c] ", pos, 'A' + atual.face);
            else printf("%02d:[?] ", pos);
        }
        putchar('\n');
    }
    puts("M - Menu | S - Sair (retoma do último salvamento)");
}

/* Uma rodada corresponde a duas escolhas. O mesmo jogador faz todas as rodadas. */
static void resolver(Partida *p) {
    Carta *a = carta(p, p->primeira), *b = carta(p, p->segunda);
    if (a->face == b->face) {
        a->encontrada = b->encontrada = 1;
        p->jogador.pontos += 5;
    } else {
        p->jogador.pontos -= 1;
    }
    p->primeira = p->segunda = 0;
}

/* Cada jogo tem seu próprio arquivo. Salvar de novo atualiza apenas o jogo aberto. */
typedef struct {
    int linhas, colunas, pontos;
} DadosSalvos;

static int carregar(Partida *p, const char *nome) {
    FILE *f = fopen(nome, "rb");
    DadosSalvos d;
    char marca[4];
    int pos, total, contagem[11] = {0}, retiradas[11] = {0}, ok = 0;
    if (!f) return 0;
    if (fread(marca, 1, 4, f) != 4) goto fim;
    if (memcmp(marca, "SOLO", 4) != 0 || fread(&d, sizeof d, 1, f) != 1) goto fim;
    if (!((d.linhas == 6 && d.colunas == 3) || (d.linhas == 5 && d.colunas == 4) ||
          (d.linhas == 2 && d.colunas == 11))) goto fim;
    total = d.linhas * d.colunas;
    if (d.pontos == INT_MIN || d.pontos > 55) goto fim;
    if (!alocar(p, d.linhas, d.colunas)) goto fim;
    if (fread(p->matriz[0], sizeof(Carta), total, f) != (size_t)total || fgetc(f) != EOF || ferror(f)) goto fim;
    for (pos = 1; pos <= total; pos++) {
        Carta c = *carta(p, pos);
        if (c.face < 0 || c.face >= total / 2 || (c.encontrada != 0 && c.encontrada != 1)) goto fim;
        contagem[c.face]++;
        retiradas[c.face] += c.encontrada;
    }
    for (pos = 0; pos < total / 2; pos++)
        if (contagem[pos] != 2 || retiradas[pos] == 1) goto fim;
    p->jogador.pontos = d.pontos;
    ok = 1;
fim:
    fclose(f);
    if (!ok) liberar(p);
    return ok;
}

static void nome_salvo(int numero, char *nome) {
    sprintf(nome, "partida-%d.bin", numero);
}

static int salvar(Partida *p) {
    DadosSalvos d = {p->linhas, p->colunas, p->jogador.pontos};
    char nome[64], temp[MAX_PATH];
    size_t total = (size_t)(p->linhas * p->colunas);
    FILE *f;
    int numero = p->numero_salvo, ok;
    if (!numero) {
        numero = 1;
        nome_salvo(numero, nome);
        while (GetFileAttributesA(nome) != INVALID_FILE_ATTRIBUTES) {
            if (numero == INT_MAX - 1) return 0;
            nome_salvo(++numero, nome);
        }
    } else nome_salvo(numero, nome);
    if (!GetTempFileNameA(".", "mem", 0, temp)) return 0;
    f = fopen(temp, "wb");
    if (!f) { remove(temp); return 0; }
    ok = fwrite("SOLO", 1, 4, f) == 4 && fwrite(&d, sizeof d, 1, f) == 1 &&
         fwrite(p->matriz[0], sizeof(Carta), total, f) == total;
    if (fclose(f) != 0) ok = 0;
    if (ok) ok = MoveFileExA(temp, nome, p->numero_salvo ? MOVEFILE_REPLACE_EXISTING : 0);
    if (!ok) remove(temp);
    else p->numero_salvo = numero;
    return ok;
}

/* Só apresenta arquivos que o jogo consegue abrir. */
static int listar_salvos(int mostrar_lista) {
    WIN32_FIND_DATAA item;
    HANDLE busca = FindFirstFileA("partida-*.bin", &item);
    int quantidade = 0;
    if (busca == INVALID_HANDLE_VALUE) return 0;
    do {
        int numero = 0;
        char esperado[64];
        Partida salva = {0};
        {
            char *fim;
            long valor;
            if (strncmp(item.cFileName, "partida-", 8) != 0) continue;
            valor = strtol(item.cFileName + 8, &fim, 10);
            if (strcmp(fim, ".bin") || valor < 1 || valor >= INT_MAX) continue;
            numero = (int)valor;
        }
        nome_salvo(numero, esperado);
        if (strcmp(esperado, item.cFileName) || !carregar(&salva, esperado)) continue;
        quantidade++;
        if (mostrar_lista)
            printf("%d - %s | %d cartas | %d pontos\n", numero, esperado,
                   salva.linhas * salva.colunas, salva.jogador.pontos);
        liberar(&salva);
        if (!mostrar_lista) break;
    } while (FindNextFileA(busca, &item));
    FindClose(busca);
    return quantidade;
}

static int escolher_salvo(Partida *p) {
    char nome[64];
    int numero;
    if (!listar_salvos(1)) return MENU;
    for (;;) {
        puts("Digite o número da partida | M - Menu | S - Sair");
        numero = entrada();
        if (numero == SAIR || numero == MENU) return numero;
        if (numero > 0) {
            nome_salvo(numero, nome);
            if (carregar(p, nome)) {
                p->numero_salvo = numero;
                return CONTINUAR;
            }
        }
        puts("Partida indisponível.");
    }
}

static int oferecer_salvar_final(Partida *p) {
    for (;;) {
        puts("Salvar o resultado final? 1 - Sim | 2 - Não | M - Menu | S - Sair");
        switch (entrada()) {
            case 1:
                if (salvar(p)) {
                    printf("Partida %d salva.\n", p->numero_salvo);
                    return CONTINUAR;
                }
                puts("Falha ao salvar. Confira a pasta e tente novamente.");
                break;
            case 2: return CONTINUAR;
            case MENU: return MENU;
            case SAIR: return SAIR;
            default: puts("Essa opção não existe.");
        }
    }
}

static int jogar(Partida *p) {
    int escolha;
    int falha_ao_salvar = 0;
    while (!terminou(p)) {
        mostrar(p);
        if (falha_ao_salvar)
            puts("Falha no salvamento automático. O jogo tentará de novo na próxima rodada.");
        if (p->segunda) {
            puts("Observe o par e pressione Enter para resolver.");
            escolha = entrada();
            if (escolha == MENU || escolha == SAIR) return escolha;
            if (escolha == CONTINUAR) {
                resolver(p);
                /* O último par leva à confirmação antes de gravar o resultado final. */
                if (terminou(p)) return FINALIZOU;
                falha_ao_salvar = !salvar(p);
            }
            continue;
        }
        puts(p->primeira ? "Escolha a segunda posição." : "Escolha a primeira posição.");
        escolha = entrada();
        if (escolha == MENU || escolha == SAIR) return escolha;
        /* Valida os limites antes de converter o número em linha e coluna. */
        while (escolha < 1 || escolha > p->linhas*p->colunas ||
               escolha == p->primeira || carta(p,escolha)->encontrada) {
            puts("Posição indisponível. Escolha outra.");
            escolha = entrada();
            if (escolha == MENU || escolha == SAIR) return escolha;
        }
        if (!p->primeira) p->primeira = escolha;
        else p->segunda = escolha;
    }
    return CONTINUAR;
}

int main(void) {
    int acao = MENU;
    Partida partida = {0};
    /* Mostra cada mensagem antes de aguardar a próxima tecla no terminal. */
    setvbuf(stdout, NULL, _IONBF, 0);
    SetConsoleOutputCP(CP_UTF8);
    srand((unsigned)time(NULL));
    while (acao != SAIR) {
        if (acao == MENU) {
            /* Validar o arquivo também evita oferecer a carga de um jogo incompleto. */
            int disponivel;
            puts("Jogo da memória");
            disponivel = listar_salvos(0);
            puts("1 - Novo Jogo");
            if (disponivel) puts("2 - Recarregar partida");
            puts("S - Sair");
            printf("Escolha uma opção e pressione Enter: ");
            acao = entrada();
            if (acao == 2 && disponivel) {
                acao = escolher_salvo(&partida);
                if (acao != CONTINUAR) continue;
            }
            else {
                liberar(&partida);
                if (acao == SAIR) break;
                if (acao != 1) { puts("Essa opção não existe."); acao = MENU; continue; }
            }
        }
        if (acao == 1) {
            acao = nova(&partida);
            if (acao != CONTINUAR) continue;
        }
        acao = jogar(&partida);
        if (acao == CONTINUAR || acao == FINALIZOU) {
            printf("Pontuação final: %d\n", partida.jogador.pontos);
            if (acao == FINALIZOU) acao = oferecer_salvar_final(&partida);
            if (acao == CONTINUAR) {
                do {
                    puts("1 - Jogar novamente | M - Menu | S - Sair");
                    acao = entrada();
                } while (acao != 1 && acao != MENU && acao != SAIR);
            }
        }
        liberar(&partida);
    }
    return 0;
}
