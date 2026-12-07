/* Jogo da memória - Algoritmos II. Versão de testes para o terminal do Windows.
   Modos: Solo ou contra o computador (algoritmo).
   LEGENDA: [NOVO] = linha criada por mim | [ALTERADO] = linha sua que eu modifiquei.
   Linhas sem marcação são do seu código original e não foram mexidas. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>
#include <math.h>   /* [NOVO] biblioteca matemática: fornece floor(), usada no sorteio de posições do computador. */
#include <time.h>
#include <windows.h>

#define MAX_CARTAS 22      /* [NOVO] maior tabuleiro possível (2 x 11 = 22 cartas); é o tamanho do vetor de memória. */
#define CHANCE_MEMORIA 70  /* [NOVO] chance (em %) de o computador lembrar de cartas já vistas = nível de dificuldade. */

typedef struct Pessoa { int pontos; } Pessoa;
typedef struct { int face, encontrada; } Carta;

typedef struct {
    Carta **matriz;
    int linhas, colunas;
    int numero_salvo; /* Zero enquanto a partida ainda não tem arquivo próprio. */
    int modo;         /* [NOVO] guarda o modo da partida: 1 = solo; 2 = contra o computador. */
    Pessoa jogador;
    Pessoa computador;/* [NOVO] pontuação do computador (reaproveita a struct Pessoa que você já tinha). */
    /* [NOVO] Memória do computador: para cada posição, guarda (face + 1) se a carta já foi revelada; 0 = desconhecida. */
    int memoria[MAX_CARTAS]; /* [NOVO] vetor com uma casa por posição do tabuleiro (índice = posição - 1). */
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
    int linhas, colunas, i, total, modo; /* [ALTERADO] acrescentei a variável "modo" para guardar a escolha do jogador. */
    /* [NOVO] Primeiro pergunta o modo de jogo. */
    for (;;) {                           /* [NOVO] repete até o usuário digitar uma opção válida. */
        int op;                          /* [NOVO] guarda o que foi digitado. */
        puts("Modo de jogo\n1 - Solo\n2 - Contra o computador\nM - Menu | S - Sair"); /* [NOVO] mostra as opções de modo. */
        op = entrada();                  /* [NOVO] lê a opção usando a sua função entrada(). */
        if (op == 1 || op == 2) { modo = op; break; } /* [NOVO] opção válida: guarda o modo e sai do laço. */
        if (op == MENU || op == SAIR) return op;      /* [NOVO] M ou S: devolve para o main tratar. */
        puts("Essa opção não existe.");  /* [NOVO] qualquer outra coisa: avisa e pergunta de novo. */
    }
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
    p->modo = modo; /* [NOVO] grava o modo escolhido na partida (depois do alocar, para não ser apagado). */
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
    if (p->modo == 2) /* [ALTERADO] no modo contra o computador, o placar mostra os dois lados... */
        printf("Você: %d | Computador: %d\n", p->jogador.pontos, p->computador.pontos); /* [NOVO] ...jogador x computador. */
    else              /* [NOVO] no modo solo... */
        printf("Pontuação: %d\n", p->jogador.pontos); /* ...continua igual ao seu original. */
    for (l = 0; l < p->linhas; l++) {
        for (c = 0; c < p->colunas; c++) {
            int pos = l * p->colunas + c + 1;
            Carta atual = p->matriz[l][c];
            /* [NOVO: só o comentário] Cartas já formadas saem do tabuleiro: o espaço fica vazio. Vale para jogador e computador. */
            if (atual.encontrada) printf("       ");
            else if (pos == p->primeira || pos == p->segunda)
                printf("%02d:[%c] ", pos, 'A' + atual.face);
            else printf("%02d:[?] ", pos);
        }
        putchar('\n');
    }
    puts("M - Menu | S - Sair (retoma do último salvamento)");
}

/* [ALTERADO] Uma rodada corresponde a duas escolhas. Agora recebe "quem" jogou, para pontuar o jogador OU o computador.
   Devolve 1 se formou par e 0 se errou. Um par formado é removido do tabuleiro (encontrada = 1). */
static int resolver(Partida *p, Pessoa *quem) { /* [ALTERADO] antes era void resolver(Partida *p); agora recebe quem pontua e devolve int. */
    Carta *a = carta(p, p->primeira), *b = carta(p, p->segunda);
    int acertou = (a->face == b->face); /* [NOVO] calcula uma vez se as duas faces são iguais (1 = par, 0 = erro). */
    /* [NOVO] As duas faces foram reveladas, então o computador passa a conhecê-las. */
    p->memoria[p->primeira - 1] = a->face + 1; /* [NOVO] memoriza a face da 1ª carta (face + 1, pois 0 significa "desconhecida"). */
    p->memoria[p->segunda - 1] = b->face + 1;  /* [NOVO] memoriza a face da 2ª carta. */
    if (acertou) {                    /* [ALTERADO] usa a variável acertou. */
        a->encontrada = b->encontrada = 1; /* remove as duas cartas do tabuleiro (ninguém mais pode escolhê-las). */
        quem->pontos += 5;            /* [ALTERADO] +5 para quem jogou (jogador ou computador). */
    } else {
        quem->pontos -= 1;            /* [ALTERADO] -1 para quem jogou. */
    }
    p->primeira = p->segunda = 0;     /* limpa as escolhas para a próxima rodada. */
    return acertou;                   /* [NOVO] devolve se acertou, para exibir a mensagem de resultado. */
}

/* ---------- [NOVO] Algoritmo do computador ---------- */

/* [NOVO] Sorteia um inteiro em [0, n) usando floor() de <math.h>. */
static int sorteio(int n) {
    /* rand()/(RAND_MAX+1.0) gera um decimal em [0, 1); multiplica por n e floor() arredonda para baixo -> inteiro de 0 a n-1. */
    return (int)floor(((double)rand() / ((double)RAND_MAX + 1.0)) * n);
}

/* [NOVO] Diz se uma posição pode ser escolhida pelo computador. */
static int candidata(Partida *p, int pos, int excluida, int so_desconhecidas) {
    return !carta(p, pos)->encontrada &&              /* [NOVO] a carta ainda está no tabuleiro (não foi retirada); */
           pos != excluida &&                         /* [NOVO] não é a posição já escolhida nesta jogada (evita repetir); */
           (!so_desconhecidas || !p->memoria[pos - 1]); /* [NOVO] se pedido, só vale carta que o computador ainda não conhece. */
}

/* [NOVO] Sorteia uma posição entre as candidatas. Devolve 0 se não houver nenhuma. */
static int sortear_posicao(Partida *p, int excluida, int so_desconhecidas) {
    int total = p->linhas * p->colunas, pos, quantidade = 0, alvo; /* [NOVO] total de cartas, contador de candidatas e índice sorteado. */
    for (pos = 1; pos <= total; pos++)                              /* [NOVO] 1ª passada: conta quantas posições são candidatas. */
        if (candidata(p, pos, excluida, so_desconhecidas)) quantidade++;
    if (!quantidade) return 0;                                      /* [NOVO] nenhuma candidata: devolve 0 (sinal de "não achei"). */
    alvo = sorteio(quantidade);                                     /* [NOVO] sorteia qual das candidatas será usada (0 = a primeira...). */
    for (pos = 1; pos <= total; pos++)                              /* [NOVO] 2ª passada: anda de novo até chegar na candidata sorteada. */
        if (candidata(p, pos, excluida, so_desconhecidas)) {
            if (alvo == 0) return pos;                              /* [NOVO] chegou na sorteada: devolve a posição. */
            alvo--;                                                 /* [NOVO] ainda não: diminui o contador e continua. */
        }
    return 0;                                                       /* [NOVO] proteção: não deve ser alcançado. */
}

/* [NOVO] Procura na memória duas posições diferentes, ainda no tabuleiro, com a mesma face (um par conhecido). */
static int par_conhecido(Partida *p, int *x, int *y) {
    int total = p->linhas * p->colunas, i, j;                       /* [NOVO] total de cartas e contadores dos dois laços. */
    for (i = 1; i <= total; i++) {                                  /* [NOVO] percorre todas as posições (carta "i"). */
        if (carta(p, i)->encontrada || !p->memoria[i - 1]) continue;/* [NOVO] pula carta já retirada ou que o computador não conhece. */
        for (j = i + 1; j <= total; j++)                            /* [NOVO] compara com as posições seguintes (carta "j"). */
            if (!carta(p, j)->encontrada && p->memoria[j - 1] == p->memoria[i - 1]) { /* [NOVO] "j" está no jogo e tem a mesma face de "i". */
                *x = i;                                             /* [NOVO] devolve a 1ª posição do par por ponteiro. */
                *y = j;                                             /* [NOVO] devolve a 2ª posição do par por ponteiro. */
                return 1;                                           /* [NOVO] 1 = achou um par conhecido. */
            }
    }
    return 0;                                                       /* [NOVO] 0 = a memória não tem nenhum par completo. */
}

/* [NOVO] Procura na memória a parceira de uma carta recém-virada (outra posição, mesma face). */
static int parceira_conhecida(Partida *p, int pos) {
    int total = p->linhas * p->colunas, j;                          /* [NOVO] total de cartas e contador do laço. */
    int face = carta(p, pos)->face + 1;                             /* [NOVO] face da carta virada, no mesmo formato da memória (face + 1). */
    for (j = 1; j <= total; j++)                                    /* [NOVO] percorre todas as posições. */
        if (j != pos && !carta(p, j)->encontrada && p->memoria[j - 1] == face) return j; /* [NOVO] outra posição, no jogo, com a mesma face lembrada. */
    return 0;                                                       /* [NOVO] 0 = não lembra de nenhuma parceira. */
}

/* [NOVO] Escolhe primeiro um número e depois um segundo, sempre diferentes entre si e nunca de cartas já retiradas. */
static void escolher_computador(Partida *p, int *primeira, int *segunda) {
    int x, y;                                                       /* [NOVO] auxiliares para posições achadas na memória. */
    if (par_conhecido(p, &x, &y) && sorteio(100) < CHANCE_MEMORIA) { /* [NOVO] se conhece um par E "lembrou" (70% de chance)... */
        *primeira = x;                                              /* [NOVO] ...joga o par certo: primeira posição... */
        *segunda = y;                                               /* [NOVO] ...e segunda posição. */
        return;                                                     /* [NOVO] terminou a escolha. */
    }
    *primeira = sortear_posicao(p, 0, 1);                           /* [NOVO] 1ª escolha: sorteia entre cartas desconhecidas (melhor estratégia). */
    if (!*primeira) *primeira = sortear_posicao(p, 0, 0);           /* [NOVO] se todas já são conhecidas, sorteia entre quaisquer cartas no jogo. */
    y = parceira_conhecida(p, *primeira);                           /* [NOVO] a carta virada tem parceira na memória? */
    if (y && sorteio(100) < CHANCE_MEMORIA) {                       /* [NOVO] se tem e o computador "lembrou"... */
        *segunda = y;                                               /* [NOVO] ...escolhe a parceira como 2ª carta. */
        return;                                                     /* [NOVO] terminou a escolha. */
    }
    *segunda = sortear_posicao(p, *primeira, 1);                    /* [NOVO] 2ª escolha: sorteia desconhecida, excluindo a 1ª (nunca repete). */
    if (!*segunda) *segunda = sortear_posicao(p, *primeira, 0);     /* [NOVO] se não houver desconhecida, sorteia qualquer outra no jogo. */
}

/* [NOVO] Turno completo do computador, mostrando cada escolha com uma pequena pausa. */
static void turno_computador(Partida *p) {
    int primeira, segunda, acertou;                                 /* [NOVO] posições escolhidas e resultado da jogada. */
    escolher_computador(p, &primeira, &segunda);                    /* [NOVO] o algoritmo decide as duas posições. */
    if (!primeira || !segunda || primeira == segunda) return;       /* [NOVO] proteção: escolha inválida não deve ocorrer. */

    mostrar(p);                                                     /* [NOVO] redesenha o tabuleiro. */
    puts("Vez do computador...");                                   /* [NOVO] avisa de quem é a vez. */
    Sleep(1200);                                                    /* [NOVO] pausa de 1,2 s (Sleep, de windows.h, usa milissegundos). */

    p->primeira = primeira;                                         /* [NOVO] "vira" a primeira carta escolhida. */
    mostrar(p);                                                     /* [NOVO] mostra o tabuleiro com essa carta revelada. */
    printf("O computador escolheu a primeira posição: %02d\n", primeira); /* [NOVO] informa a 1ª escolha. */
    Sleep(1500);                                                    /* [NOVO] pausa para o jogador ver. */

    p->segunda = segunda;                                           /* [NOVO] "vira" a segunda carta. */
    mostrar(p);                                                     /* [NOVO] mostra as duas cartas reveladas. */
    printf("O computador escolheu a segunda posição: %02d\n", segunda); /* [NOVO] informa a 2ª escolha. */
    Sleep(2000);                                                    /* [NOVO] pausa maior para memorizar as faces. */

    acertou = resolver(p, &p->computador);                          /* [NOVO] compara as cartas: +5 se par, -1 se erro, no placar do computador. */
    mostrar(p);                                                     /* [NOVO] redesenha: se acertou, o par já saiu do tabuleiro. */
    puts(acertou ? "O computador formou um par! +5 pontos." : "O computador errou. -1 ponto."); /* [NOVO] mensagem do resultado. */
    Sleep(2000);                                                    /* [NOVO] pausa antes de devolver a vez ao jogador. */
}

/* [NOVO] Mostra a pontuação final e, no modo contra o computador, quem venceu. */
static void mostrar_resultado(Partida *p) {
    if (p->modo == 2) {                                             /* [NOVO] modo contra o computador: */
        printf("Pontuação final - Você: %d | Computador: %d\n",     /* [NOVO] mostra o placar dos dois. */
               p->jogador.pontos, p->computador.pontos);
        if (p->jogador.pontos > p->computador.pontos) puts("Você venceu!");              /* [NOVO] jogador com mais pontos. */
        else if (p->jogador.pontos < p->computador.pontos) puts("O computador venceu!"); /* [NOVO] computador com mais pontos. */
        else puts("Empate!");                                       /* [NOVO] pontos iguais. */
    } else {
        printf("Pontuação final: %d\n", p->jogador.pontos);         /* [NOVO] modo solo: igual ao que o main já fazia. */
    }
}

/* Cada jogo tem seu próprio arquivo. Salvar de novo atualiza apenas o jogo aberto.
   [ALTERADO] Formato: marca ("SOLO" ou "VSPC") | DadosSalvos | [pontos do computador, só em VSPC] | cartas. */
typedef struct {
    int linhas, colunas, pontos;
} DadosSalvos;

static int carregar(Partida *p, const char *nome) {
    FILE *f = fopen(nome, "rb");
    DadosSalvos d;
    char marca[4];
    int pos, total, contagem[11] = {0}, retiradas[11] = {0}, ok = 0;
    int modo, pontos_pc = 0;                                        /* [NOVO] modo lido do arquivo e pontos do computador (0 no modo solo). */
    if (!f) return 0;
    if (fread(marca, 1, 4, f) != 4) goto fim;
    if (memcmp(marca, "SOLO", 4) == 0) modo = 1;                    /* [ALTERADO] marca "SOLO" = partida solo (arquivos antigos continuam válidos). */
    else if (memcmp(marca, "VSPC", 4) == 0) modo = 2;               /* [NOVO] marca "VSPC" = partida contra o computador. */
    else goto fim;                                                  /* [ALTERADO] outra marca: arquivo inválido. */
    if (fread(&d, sizeof d, 1, f) != 1) goto fim;                   /* [ALTERADO] lê os dados básicos (antes estava junto da checagem da marca). */
    if (modo == 2 && fread(&pontos_pc, sizeof pontos_pc, 1, f) != 1) goto fim; /* [NOVO] no modo VSPC, lê também os pontos do computador. */
    if (!((d.linhas == 6 && d.colunas == 3) || (d.linhas == 5 && d.colunas == 4) ||
          (d.linhas == 2 && d.colunas == 11))) goto fim;
    total = d.linhas * d.colunas;
    if (d.pontos == INT_MIN || d.pontos > 55) goto fim;
    /* Soma em 64 bits para comportar dois placares negativos muito grandes. */
    if (pontos_pc == INT_MIN || pontos_pc > 55 || (long long)d.pontos + pontos_pc > 55) goto fim;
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
    p->computador.pontos = pontos_pc;                               /* [NOVO] restaura a pontuação do computador. */
    p->modo = modo;                                                 /* [NOVO] restaura o modo da partida (solo ou contra o computador). */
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
    int pontos_pc = p->computador.pontos;                           /* [NOVO] cópia dos pontos do computador para gravar no arquivo. */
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
    ok = fwrite(p->modo == 2 ? "VSPC" : "SOLO", 1, 4, f) == 4 && fwrite(&d, sizeof d, 1, f) == 1 && /* [ALTERADO] grava "VSPC" ou "SOLO" conforme o modo. */
         (p->modo != 2 || fwrite(&pontos_pc, sizeof pontos_pc, 1, f) == 1) &&  /* [NOVO] só no modo VSPC grava os pontos do computador. */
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
        if (mostrar_lista) {                                        /* [ALTERADO] agora tem chaves, pois há dois formatos de linha. */
            if (salva.modo == 2)                                    /* [NOVO] partida contra o computador: mostra o placar dos dois. */
                printf("%d - %s | %d cartas | contra o computador: você %d x %d computador\n",
                       numero, esperado, salva.linhas * salva.colunas,
                       salva.jogador.pontos, salva.computador.pontos);
            else                                                    /* [NOVO] partida solo: mantém o formato original. */
                printf("%d - %s | %d cartas | %d pontos\n", numero, esperado,
                       salva.linhas * salva.colunas, salva.jogador.pontos);
        }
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
                int acertou = resolver(p, &p->jogador);             /* [ALTERADO] resolve a jogada do jogador (pontua em p->jogador) e guarda se acertou. */
                /* [NOVO] Contra o computador, mostra o resultado antes de passar a vez. */
                if (p->modo == 2) {                                 /* [NOVO] só no modo contra o computador: */
                    mostrar(p);                                     /* [NOVO] redesenha o tabuleiro já sem o par (se acertou). */
                    puts(acertou ? "Você formou um par! +5 pontos." : "Não foi par. -1 ponto."); /* [NOVO] mostra o resultado da jogada. */
                    Sleep(1500);                                    /* [NOVO] pausa para o jogador ler. */
                }
                /* O último par leva à confirmação antes de gravar o resultado final. */
                if (terminou(p)) return FINALIZOU;
                /* [NOVO] Depois da jogada do jogador, vem a do computador. */
                if (p->modo == 2) {                                 /* [NOVO] só no modo contra o computador: */
                    turno_computador(p);                            /* [NOVO] o computador faz a sua rodada completa. */
                    if (terminou(p)) return FINALIZOU;              /* [NOVO] se ele levou o último par, encerra a partida. */
                }
                /* [ALTERADO: só o comentário] Salva só ao fim da rodada completa, para o jogo retomado voltar sempre à vez do jogador. */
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
            mostrar_resultado(&partida);                            /* [ALTERADO] antes era um printf simples; agora mostra o placar certo para cada modo e o vencedor. */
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
