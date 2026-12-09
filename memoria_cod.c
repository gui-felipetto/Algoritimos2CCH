/* Lógica compartilhada do jogo da memória e interface de terminal. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "memoria.h"

/* Chance de usar uma combinação conhecida a cada consulta à memória. */
#define CHANCE_MEMORIA 70
#define INDICE_SALVOS "partidas.txt"
/* Os salvamentos existentes usam inteiros de 32 bits no Windows. */
#define MAIOR_ID 2147483646
#define MENOR_PLACAR (-2147483647)

// As opções 1, 2 e 3 correspondem a 18, 20 e 22 cartas.
static const struct { int linhas, colunas; } tamanhos[] = {
    {6, 3}, {5, 4}, {2, 11}
};
enum { TOTAL_TAMANHOS = sizeof tamanhos / sizeof tamanhos[0] };

// Confere se as dimensões lidas do arquivo correspondem a um tamanho do jogo.
static int tamanho_valido(int linhas, int colunas) {
    int i;
    // Compara as dimensões com cada opção do menu.
    for (i = 0; i < TOTAL_TAMANHOS; i++)
        if (tamanhos[i].linhas == linhas && tamanhos[i].colunas == colunas) return 1;
    return 0;
}

#ifndef MEMORIA_ALLEGRO
// Os comandos do terminal usam valores negativos para se distinguir das posições.
enum { MENU = -1, SAIR = -2, CONTINUAR = -3, INVALIDA = -4, FINALIZOU = -5 };

/* Lê uma linha e aceita números de 1 até o máximo, além de M, S e Enter. */
static int entrada(int maximo) {
    char linha[80], palavra[80], sobra, *fim;
    long numero;
    if (!fgets(linha, sizeof linha, stdin)) return SAIR;
    if (!strchr(linha, '\n') && !feof(stdin)) {
        int c;
        // Descarta o restante da linha longa antes da próxima leitura.
        do { c = getchar(); } while (c != '\n' && c != EOF);
        return INVALIDA;
    }
    /* Enter em uma linha vazia confirma a escolha. Duas palavras formam uma entrada inválida. */
    switch (sscanf(linha, "%79s %c", palavra, &sobra)) {
        case EOF: return CONTINUAR;
        case 2: return INVALIDA;
    }
    if (!strcmp(palavra, "M") || !strcmp(palavra, "m")) return MENU;
    if (!strcmp(palavra, "S") || !strcmp(palavra, "s")) return SAIR;
    numero = strtol(palavra, &fim, 10);
    if (*fim != '\0' || numero < 1 || numero > maximo) return INVALIDA;
    return (int)numero;
}

#endif

/* A matriz usa um vetor de ponteiros para as linhas e um bloco contínuo de cartas. */
static int alocar(Partida *p, int linhas, int colunas) {
    int i;
    p->matriz = malloc((size_t)linhas * sizeof *p->matriz);
    if (!p->matriz) return 0;
    // O bloco começa zerado, com todas as cartas ainda em jogo.
    p->matriz[0] = calloc((size_t)(linhas * colunas), sizeof(Carta));
    if (!p->matriz[0]) { free(p->matriz); p->matriz = NULL; return 0; }
    // Aponta cada linha da matriz para o início de suas cartas.
    for (i = 1; i < linhas; i++) p->matriz[i] = p->matriz[0] + i * colunas;
    p->linhas = linhas;
    p->colunas = colunas;
    return 1;
}

// Libera a matriz e zera os dados da partida.
void liberar(Partida *p) {
    // Libera primeiro o bloco de cartas e depois o vetor de linhas.
    if (p->matriz) { free(p->matriz[0]); free(p->matriz); }
    *p = (Partida){0};
}

/* Converte a posição mostrada na tela nos índices da linha e da coluna. */
Carta *carta(Partida *p, int pos) {
    return &p->matriz[(pos - 1) / p->colunas][(pos - 1) % p->colunas];
}

#ifndef MEMORIA_ALLEGRO
// Solicita o modo e o tamanho no terminal.
static int nova(Partida *p) {
    int tamanho, modo;

    // Repete o menu até o jogador escolher o modo, voltar ou sair.
    for (;;) {
        int op;
        puts("Modo de jogo\n1 - Solo\n2 - Contra o computador\nM - Menu | S - Sair");
        op = entrada(2);                 /* Lê a opção do menu de modos. */
        if (op == 1 || op == 2) { modo = op; break; }
        if (op == MENU || op == SAIR) return op;
        puts("Essa opção não existe.");
    }
    // Repete o menu até o jogador escolher o tamanho, voltar ou sair.
    for (;;) {
        puts("Quantidade de cartas\n1 - 18 cartas\n2 - 20 cartas\n3 - 22 cartas\nM - Menu | S - Sair");
        tamanho = entrada(TOTAL_TAMANHOS);
        switch (tamanho) {
            case 1: case 2: case 3: break;
            case MENU: return MENU;
            case SAIR: return SAIR;
            default: puts("Essa opção não existe."); continue;
        }
        break;
    }
    if (preparar_partida_opcao(p, tamanho, modo)) return CONTINUAR;
    puts("Memória insuficiente.");
    return MENU;
}
#endif

// Cria dois exemplares de cada carta e embaralha a matriz.
int preparar_partida(Partida *p, int linhas, int colunas, int modo) {
    int i, total;
    if (!alocar(p, linhas, colunas)) return 0;
    p->modo = modo;
    total = linhas * colunas;
    // Atribui a mesma face a cada duas posições consecutivas.
    for (i = 0; i < total; i++) p->matriz[0][i].face = i / 2;
    // Embaralha as cartas trocando cada posição com uma das posições restantes.
    for (i = total - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        Carta temp = p->matriz[0][i];
        p->matriz[0][i] = p->matriz[0][j];
        p->matriz[0][j] = temp;
    }
    return 1;
}

// Cria o tabuleiro com as dimensões da opção escolhida no menu.
int preparar_partida_opcao(Partida *p, int opcao, int modo) {
    if (opcao < 1 || opcao > TOTAL_TAMANHOS) return 0;
    return preparar_partida(p, tamanhos[opcao - 1].linhas, tamanhos[opcao - 1].colunas, modo);
}

// Retorna 1 quando todos os pares foram encontrados.
int terminou(Partida *p) {
    int i;
    // Para a busca se encontrar uma carta ainda em jogo.
    for (i = 1; i <= p->linhas * p->colunas; i++)
        if (!carta(p, i)->encontrada) return 0;
    return 1;
}

#ifndef MEMORIA_ALLEGRO
// Mostra os placares e desenha o tabuleiro.
static void mostrar(Partida *p) {
    int l, c;
#ifdef _WIN32
    system("cls");
#else
    printf("\033[2J\033[H");
#endif
    if (p->modo == 2)
        printf("Você: %d | Computador: %d\n", p->jogador.pontos, p->computador.pontos);
    else
        printf("Pontuação: %d\n", p->jogador.pontos);
    // Percorre as linhas para desenhar o tabuleiro.
    for (l = 0; l < p->linhas; l++) {
        // Desenha as cartas da linha atual, da esquerda para a direita.
        for (c = 0; c < p->colunas; c++) {
            int pos = l * p->colunas + c + 1;
            Carta atual = p->matriz[l][c];

            // Pares encontrados ficam em branco. Só as escolhas atuais mostram a face.
            if (atual.encontrada) printf("       ");
            else if (pos == p->primeira || pos == p->segunda)
                printf("%02d:[%c] ", pos, 'A' + atual.face);
            else printf("%02d:[?] ", pos);
        }
        putchar('\n');
    }
    puts("M - Menu | S - Sair (retoma do último salvamento)");
}

#endif

/* Resolve o par, atualiza o placar de quem jogou e retorna 1 no acerto ou 0 no erro. */
int resolver(Partida *p, Pessoa *quem) {
    Carta *a = carta(p, p->primeira), *b = carta(p, p->segunda);
    // Duas cartas formam um par quando suas faces são iguais.
    int acertou = (a->face == b->face);

    /* Registra as duas faces que o jogador ou o computador acabou de revelar. */
    p->memoria[p->primeira - 1] = a->face + 1;
    p->memoria[p->segunda - 1] = b->face + 1;
    if (acertou) {
        // Retira as duas cartas e soma os pontos ao placar de quem jogou.
        a->encontrada = b->encontrada = 1;
        quem->pontos += 5;
    } else if (quem->pontos > MENOR_PLACAR) {
        /* Mantém o placar dentro da faixa aceita pelo arquivo. */
        quem->pontos -= 1;
    }
    p->primeira = p->segunda = 0;
    // O computador joga depois do jogador no modo contra PC, se ainda houver cartas.
    p->vez_computador = p->modo == 2 && quem == &p->jogador && !terminou(p);
    return acertou;
}

/* Retorna um índice de 0 a n - 1. */
static int sorteio(int n) {
    /* O valor é não negativo. Converter para int descarta a parte decimal. */
    return (int)(((double)rand() / ((double)RAND_MAX + 1.0)) * n);
}

/* Filtra posições jogáveis e, quando solicitado, cartas ainda desconhecidas. */
static int candidata(Partida *p, int pos, int excluida, int so_desconhecidas) {
    return !carta(p, pos)->encontrada &&
           pos != excluida &&
           (!so_desconhecidas || !p->memoria[pos - 1]);
}

// Sorteia uma posição entre as cartas que passam pelo filtro.
static int sortear_posicao(Partida *p, int excluida, int so_desconhecidas) {
    int posicoes[MAX_CARTAS];
    int total = p->linhas * p->colunas, pos, quantidade = 0;
    // Guarda as posições válidas na ordem em que aparecem no tabuleiro.
    for (pos = 1; pos <= total; pos++)
        if (candidata(p, pos, excluida, so_desconhecidas)) posicoes[quantidade++] = pos;
    return quantidade ? posicoes[sorteio(quantidade)] : 0;
}

/* Busca um par na memória e devolve as duas posições pelos ponteiros x e y. */
static int par_conhecido(Partida *p, int *x, int *y) {
    int total = p->linhas * p->colunas, i, j;
    // Testa cada carta lembrada e disponível como primeira carta do par.
    for (i = 1; i <= total; i++) {
        if (carta(p, i)->encontrada || !p->memoria[i - 1]) continue;
        // Procura a mesma face nas posições seguintes.
        for (j = i + 1; j <= total; j++)
            if (!carta(p, j)->encontrada && p->memoria[j - 1] == p->memoria[i - 1]) {
                *x = i;
                *y = j;
                return 1;
            }
    }
    return 0;
}

/* Lê a face da primeira carta escolhida e busca sua parceira na memória. */
static int parceira_conhecida(Partida *p, int pos) {
    int total = p->linhas * p->colunas, j;
    int face = carta(p, pos)->face + 1;
    // Procura outra posição disponível com a face lembrada.
    for (j = 1; j <= total; j++)
        if (j != pos && !carta(p, j)->encontrada && p->memoria[j - 1] == face) return j;
    return 0;
}

// Escolhe as duas cartas do computador usando a memória ou o sorteio.
void escolher_computador(Partida *p, int *primeira, int *segunda) {
    int x, y;
    /* Primeiro, tenta aproveitar um par completo que o computador já viu. */
    if (par_conhecido(p, &x, &y) && sorteio(100) < CHANCE_MEMORIA) {
        *primeira = x;
        *segunda = y;
        return;
    }
    /* Ao explorar o tabuleiro, o computador dá preferência a cartas desconhecidas. */
    *primeira = sortear_posicao(p, 0, 1);
    if (!*primeira) *primeira = sortear_posicao(p, 0, 0);
    y = parceira_conhecida(p, *primeira);
    if (y && sorteio(100) < CHANCE_MEMORIA) {
        *segunda = y;
        return;
    }
    // Sorteia a segunda entre as cartas restantes, excluindo a primeira escolha.
    *segunda = sortear_posicao(p, *primeira, 1);
    if (!*segunda) *segunda = sortear_posicao(p, *primeira, 0);
}

#ifndef MEMORIA_ALLEGRO
// Mantém o par oculto enquanto as posições ainda não estiverem gravadas.
static int gravar_par_pendente(Partida *p) {
    // Tenta gravar novamente só quando o jogador confirma a tentativa.
    while (!salvar(p)) {
        int acao;
        // Repete o aviso até receber Enter ou um comando de saída.
        do {
            puts("Falha ao salvar as escolhas. Enter - Tentar novamente | M - Menu | S - Sair");
            acao = entrada(0);
        } while (acao == INVALIDA);
        if (acao != CONTINUAR) return acao;
    }
    return CONTINUAR;
}

/* Exibe as duas cartas do computador até o jogador confirmar com Enter. */
static int turno_computador(Partida *p, const char *aviso) {
    int acao;
    /* Se a recarga trouxe um par, mantém exatamente as escolhas gravadas. */
    if (!p->segunda) {
        escolher_computador(p, &p->primeira, &p->segunda);
        acao = gravar_par_pendente(p);
        if (acao != CONTINUAR) return acao;
    }
    mostrar(p);
    if (aviso) puts(aviso);
    printf("O computador escolheu as posições %02d e %02d.\n", p->primeira, p->segunda);
    // Aguarda um comando válido antes de resolver o par do computador.
    do {
        puts("Observe o par do computador e pressione Enter | M - Menu | S - Sair");
        acao = entrada(0);
    } while (acao == INVALIDA);
    if (acao != CONTINUAR) return acao;
    return resolver(p, &p->computador);
}

// Mostra os pontos finais e anuncia o vencedor no modo contra o computador.
static void mostrar_resultado(Partida *p) {
    if (p->modo == 2) {
        printf("Pontuação final - Você: %d | Computador: %d\n",
               p->jogador.pontos, p->computador.pontos);
        if (p->jogador.pontos > p->computador.pontos) puts("Você venceu!");
        else if (p->jogador.pontos < p->computador.pontos) puts("O computador venceu!");
        else puts("Empate!");
    } else {
        printf("Pontuação final: %d\n", p->jogador.pontos);
    }
}

#endif

/* SOLO identifica o modo individual. VSPC e VCPU identificam o modo contra
   o computador, com a vez do jogador ou do computador, respectivamente.
   Se houver um par pendente, suas duas posições ficam ao final do arquivo. */
typedef struct {
    int linhas, colunas, pontos;
} DadosSalvos;

// Confere as cartas lidas e se os placares cabem nos pares encontrados.
static int validar_tabuleiro(Partida *p, int pontos, int pontos_pc) {
    int pos, total = p->linhas * p->colunas;
    int contagem[MAX_CARTAS / 2] = {0}, retiradas[MAX_CARTAS / 2] = {0};
    int pares_encontrados = 0, pares_necessarios;

    // Valida cada carta e conta as ocorrências da sua face.
    for (pos = 1; pos <= total; pos++) {
        Carta c = *carta(p, pos);
        if (c.face < 0 || c.face >= total / 2 || (c.encontrada != 0 && c.encontrada != 1)) return 0;
        contagem[c.face]++;
        retiradas[c.face] += c.encontrada;
    }
    // Confere se cada face aparece duas vezes e se o par foi retirado inteiro.
    for (pos = 0; pos < total / 2; pos++) {
        if (contagem[pos] != 2 || retiradas[pos] == 1) return 0;
        if (retiradas[pos] == 2) pares_encontrados++;
    }
    // Cada placar positivo exige pelo menos seu valor dividido por 5, arredondado para cima.
    pares_necessarios = (pontos > 0 ? (pontos + 4) / 5 : 0) +
                       (pontos_pc > 0 ? (pontos_pc + 4) / 5 : 0);
    return pares_necessarios <= pares_encontrados;
}

// Valida o arquivo binário e restaura o tabuleiro e os placares.
static int carregar(Partida *p, const char *nome) {
    FILE *f = fopen(nome, "rb");
    DadosSalvos d;
    char marca[4];
    int total, ok = 0;
    int modo, pontos_pc = 0, vez_pc = 0;
    int escolhas[2] = {0};
    size_t bytes_escolhas;
    if (!f) return 0;
    // A marca inicial informa o modo e de quem é a vez.
    if (fread(marca, 1, 4, f) != 4) goto fim;
    if (memcmp(marca, "SOLO", 4) == 0) modo = 1;
    else if (memcmp(marca, "VSPC", 4) == 0) modo = 2;
    else if (memcmp(marca, "VCPU", 4) == 0) { modo = 2; vez_pc = 1; }
    else goto fim;
    // Confere dimensões e limites do placar antes de alocar a matriz.
    if (fread(&d, sizeof d, 1, f) != 1) goto fim;
    if (modo == 2 && fread(&pontos_pc, sizeof pontos_pc, 1, f) != 1) goto fim;
    if (!tamanho_valido(d.linhas, d.colunas)) goto fim;
    total = d.linhas * d.colunas;
    if (d.pontos < MENOR_PLACAR || d.pontos > 55) goto fim;
    if (pontos_pc < MENOR_PLACAR || pontos_pc > 55) goto fim;
    if (!alocar(p, d.linhas, d.colunas)) goto fim;
    if (fread(p->matriz[0], sizeof(Carta), total, f) != (size_t)total) goto fim;
    // O arquivo termina após a matriz ou após as duas posições do par pendente.
    bytes_escolhas = fread(escolhas, 1, sizeof escolhas, f);
    if ((bytes_escolhas != 0 && bytes_escolhas != sizeof escolhas) ||
        fgetc(f) != EOF || ferror(f)) goto fim;
    if (!validar_tabuleiro(p, d.pontos, pontos_pc)) goto fim;
    if (vez_pc && terminou(p)) goto fim;
    // Se houver um par pendente, as posições devem ser distintas e estar em jogo.
    if (bytes_escolhas &&
        (escolhas[0] < 1 || escolhas[0] > total || escolhas[1] < 1 || escolhas[1] > total ||
         escolhas[0] == escolhas[1] || carta(p, escolhas[0])->encontrada ||
         carta(p, escolhas[1])->encontrada)) goto fim;
    p->jogador.pontos = d.pontos;
    p->computador.pontos = pontos_pc;
    p->modo = modo;
    p->vez_computador = vez_pc;
    p->primeira = escolhas[0];
    p->segunda = escolhas[1];
    ok = 1;
fim:
    // Fecha o arquivo em qualquer resultado e libera a matriz se a leitura falhou.
    fclose(f);
    if (!ok) liberar(p);
    return ok;
}

// Monta o nome do arquivo a partir do número da partida.
static void nome_salvo(int numero, char *nome) {
    snprintf(nome, 64, "partida-%d.bin", numero);
}

// Verifica se o arquivo pode ser aberto para leitura.
static int existe_arquivo(const char *nome) {
    FILE *f = fopen(nome, "rb");
    if (!f) return 0;
    fclose(f);
    return 1;
}

// Verifica se o número já tem um arquivo binário ou uma cópia de reserva.
static int existe_partida(int numero) {
    char nome[64], reserva[64];
    nome_salvo(numero, nome);
    snprintf(reserva, sizeof reserva, "partida-%d.bak", numero);
    return existe_arquivo(nome) || existe_arquivo(reserva);
}

// Carrega pelo número da partida e tenta a reserva se o arquivo principal falhar.
int carregar_numero(Partida *p, int numero) {
    char nome[64], reserva[64];
    nome_salvo(numero, nome);
    if (!carregar(p, nome)) {
        snprintf(reserva, sizeof reserva, "partida-%d.bak", numero);
        if (!carregar(p, reserva)) return 0;
    }
    p->numero_salvo = numero;
    return 1;
}

// Converte uma linha do índice em número de partida.
static int numero_do_indice(const char *linha) {
    char *fim;
    long numero = strtol(linha, &fim, 10);
    if (numero < 1 || numero > MAIOR_ID || fim[strspn(fim, " \t\r\n")])
        return 0;
    return (int)numero;
}

/* Consultar um número livre não modifica o índice. */
static int proximo_numero(void) {
    int numero = 1;
    // Procura o primeiro número que ainda pode ser usado.
    while (numero <= MAIOR_ID && existe_partida(numero)) numero++;
    return numero <= MAIOR_ID ? numero : 0;
}

/* Registra apenas partidas cujo arquivo definitivo já foi gravado. */
static int registrar_numero(int novo) {
    FILE *indice = fopen(INDICE_SALVOS, "a+");
    char linha[64];
    int numero, encontrou = 0, tem_linhas = 0, falta_quebra = 0, ok;
    if (!indice) return 0;
    rewind(indice);
    // Percorre o índice para evitar números duplicados e detectar uma quebra de linha ausente.
    while (fgets(linha, sizeof linha, indice)) {
        tem_linhas = 1;
        falta_quebra = strchr(linha, '\n') == NULL;
        if (numero_do_indice(linha) == novo) encontrou = 1;
    }
    ok = !ferror(indice);

    if (ok && !tem_linhas) {
        // Registra as partidas existentes em sequência ao criar o índice.
        for (numero = 1; ok && numero <= MAIOR_ID && existe_partida(numero); numero++)
            ok = fprintf(indice, "%d\n", numero) > 0;
    } else if (ok && !encontrou) {
        if (falta_quebra) ok = fputc('\n', indice) != EOF;
        if (ok) ok = fprintf(indice, "%d\n", novo) > 0;
    }
    if (fclose(indice) != 0) ok = 0;
    return ok;
}

/* Se a troca direta falhar, tenta liberar o nome de destino e preservar a versão anterior. */
static int trocar_salvamento(const char *temporario, const char *nome, const char *reserva) {
    if (rename(temporario, nome) == 0) {
        remove(reserva);
        return 1;
    }

    /* Guardar o arquivo anterior até confirmar que o novo ficou no lugar. */
    if (!existe_arquivo(nome)) return 0;
    remove(reserva);
    if (rename(nome, reserva) != 0) return 0;
    if (rename(temporario, nome) == 0) {
        remove(reserva);
        return 1;
    }
    // Se a troca falhou, devolve o arquivo anterior ao nome original.
    rename(reserva, nome);
    return 0;
}

// Grava a partida em um arquivo temporário e o troca pelo definitivo.
int salvar(Partida *p) {
    DadosSalvos d = {p->linhas, p->colunas, p->jogador.pontos};
    int pontos_pc = p->computador.pontos;
    int escolhas[2] = {p->primeira, p->segunda};
    char nome[64], temporario[64], reserva[64];
    const char *marca = "SOLO";
    size_t total = (size_t)(p->linhas * p->colunas);
    FILE *f;
    int numero = p->numero_salvo, ok;
    if (!numero) numero = proximo_numero();
    if (!numero) return 0;
    nome_salvo(numero, nome);
    snprintf(temporario, sizeof temporario, "partida-%d.tmp", numero);
    snprintf(reserva, sizeof reserva, "partida-%d.bak", numero);
    f = fopen(temporario, "wb");
    if (!f) return 0;
    if (p->modo == 2) marca = p->vez_computador ? "VCPU" : "VSPC";
    /* Grava e fecha o arquivo temporário antes da troca. */
    ok = fwrite(marca, 1, 4, f) == 4 &&
         fwrite(&d, sizeof d, 1, f) == 1 &&
         (p->modo != 2 || fwrite(&pontos_pc, sizeof pontos_pc, 1, f) == 1) &&
         fwrite(p->matriz[0], sizeof(Carta), total, f) == total &&
         (!p->segunda || fwrite(escolhas, sizeof escolhas, 1, f) == 1);
    if (fclose(f) != 0) ok = 0;
    if (ok) ok = trocar_salvamento(temporario, nome, reserva);
    if (!ok) {
        remove(temporario);
        return 0;
    }
    // Se falhar ao registrar uma partida nova, remove o arquivo que ficou sem índice.
    if (!p->numero_salvo && !registrar_numero(numero)) {
        remove(nome);
        return 0;
    }
    p->numero_salvo = numero;
    return 1;
}

// Descarta só os arquivos da partida concluída.
int descartar_salvamento(Partida *p) {
    int numero = p->numero_salvo;
    char nome[64], reserva[64];
    if (!terminou(p)) return 0;
    if (!numero) return 1;

    /* Preserva a lista de partidas antigas antes de abrir uma lacuna na sequência. */
    if (existe_partida(numero) && !registrar_numero(numero)) return 0;
    nome_salvo(numero, nome);
    snprintf(reserva, sizeof reserva, "partida-%d.bak", numero);
    if (existe_arquivo(reserva) && remove(reserva) != 0) return 0;
    if (existe_arquivo(nome) && remove(nome) != 0) return 0;
    p->numero_salvo = 0;
    return 1;
}

// Carrega cada partida válida e chama o visitante enquanto ele pedir mais.
int visitar_salvos(int (*visitar)(const Partida *, void *), void *dados) {
    FILE *indice = fopen(INDICE_SALVOS, "r");
    char linha[64];
    int encontrado = 0, antigo = 1;

    // Percorre o índice ou os arquivos antigos até acabar a lista.
    for (;;) {
        int numero, continuar;
        Partida salva = {0};
        if (indice) {
            if (!fgets(linha, sizeof linha, indice)) break;
            numero = numero_do_indice(linha);
        } else {
            if (antigo > MAIOR_ID || !existe_partida(antigo)) break;
            numero = antigo++;
        }
        if (!numero || !carregar_numero(&salva, numero)) continue;
        encontrado = 1;
        // Sem função de visita, basta confirmar que existe uma partida válida.
        continuar = visitar ? visitar(&salva, dados) : 0;
        liberar(&salva);
        if (!continuar) break;
    }
    if (indice) fclose(indice);
    return encontrado;
}

#ifndef MEMORIA_ALLEGRO
// Exibe o resumo de uma partida no menu de recarga do terminal.
static int mostrar_salvo(const Partida *salva, void *dados) {
    int numero = salva->numero_salvo;
    (void)dados;
    printf("%d - partida-%d.bin | %d cartas", numero, numero,
           salva->linhas * salva->colunas);
    if (salva->modo == 2)
        printf(" | contra o computador: você %d x %d computador\n",
               salva->jogador.pontos, salva->computador.pontos);
    else
        printf(" | %d pontos\n", salva->jogador.pontos);
    return 1;
}

// Mostra os salvamentos e carrega a partida escolhida.
static int escolher_salvo(Partida *p) {
    int numero;
    if (!visitar_salvos(mostrar_salvo, NULL)) return MENU;
    // Repete a escolha até carregar uma partida, voltar ao menu ou sair.
    for (;;) {
        puts("Digite o número da partida | M - Menu | S - Sair");
        numero = entrada(MAIOR_ID);
        if (numero == SAIR || numero == MENU) return numero;
        if (numero > 0 && carregar_numero(p, numero)) return CONTINUAR;
        puts("Partida indisponível.");
    }
}

// Pergunta se o jogador quer gravar o resultado final.
static int oferecer_salvar_final(Partida *p) {
    // Repete a pergunta se a opção for inválida ou se a gravação falhar.
    for (;;) {
        puts("Salvar o resultado final? 1 - Sim | 2 - Não (descartar partida salva)");
        switch (entrada(2)) {
            case 1:
                if (salvar(p)) {
                    printf("Partida %d salva.\n", p->numero_salvo);
                    return CONTINUAR;
                }
                puts("Falha ao salvar. Confira a pasta e tente novamente.");
                break;
            case 2:
                if (descartar_salvamento(p)) return CONTINUAR;
                puts("Falha ao descartar o salvamento. Confira a pasta e tente novamente.");
                break;
            case SAIR:
                if (feof(stdin) || ferror(stdin)) return SAIR;
                /* Sem entrada disponível, o terminal pode encerrar. O comando S exige uma escolha. */
                puts("Escolha 1 ou 2 antes de sair.");
                break;
            case MENU:
                puts("Escolha 1 ou 2 antes de voltar ao menu.");
                break;
            default: puts("Essa opção não existe.");
        }
    }
}

// Conduz as rodadas até o último par ou até o jogador sair da partida.
static int jogar(Partida *p) {
    int escolha;
    int falha_ao_salvar = 0;
    int resultado_pc = INVALIDA;
    const char *aviso_pc = NULL;
    const char *falha = "Falha no salvamento automático. O jogo tentará de novo na próxima jogada.";
    // A cada passagem, conduz o turno do computador, aguarda a confirmação ou lê uma escolha.
    while (!terminou(p)) {
        if (p->vez_computador) {
            resultado_pc = turno_computador(p, falha_ao_salvar ? falha : aviso_pc);
            if (resultado_pc == MENU || resultado_pc == SAIR) return resultado_pc;
            if (terminou(p)) {
                puts("O computador formou o último par! +5 pontos.");
                return FINALIZOU;
            }
            falha_ao_salvar = !salvar(p);
            continue;
        }
        mostrar(p);
        // Mostra o resultado do computador no início do turno do jogador uma única vez.
        if (resultado_pc >= 0) {
            puts(resultado_pc ? "O computador formou um par! +5 pontos." : "O computador errou. -1 ponto.");
            resultado_pc = INVALIDA;
        }
        if (falha_ao_salvar) puts(falha);
        // Um par completo espera Enter, inclusive depois de recarregar a partida.
        if (p->segunda) {
            puts("Observe o par e pressione Enter para resolver.");
            escolha = entrada(0);
            if (escolha == MENU || escolha == SAIR) return escolha;
            if (escolha == CONTINUAR) {
                int acertou = resolver(p, &p->jogador);
                /* O último par leva à confirmação antes de gravar o resultado final. */
                if (terminou(p)) {
                    puts("Você formou o último par! +5 pontos.");
                    return FINALIZOU;
                }

                if (p->modo == 2)
                    aviso_pc = acertou ? "Você formou um par! +5 pontos." : "Não foi par. -1 ponto.";
                /* Salva o par confirmado antes de apresentar a jogada seguinte. */
                falha_ao_salvar = !salvar(p);
            }
            continue;
        }
        puts(p->primeira ? "Escolha a segunda posição." : "Escolha a primeira posição.");
        escolha = entrada(p->linhas * p->colunas);
        if (escolha == MENU || escolha == SAIR) return escolha;
        // Repete a leitura se a posição estiver fora da matriz, repetida ou já encontrada.
        while (escolha < 1 || escolha > p->linhas*p->colunas ||
               escolha == p->primeira || carta(p,escolha)->encontrada) {
            puts("Posição indisponível. Escolha outra.");
            escolha = entrada(p->linhas * p->colunas);
            if (escolha == MENU || escolha == SAIR) return escolha;
        }
        if (!p->primeira) p->primeira = escolha;
        else {
            p->segunda = escolha;
            escolha = gravar_par_pendente(p);
            if (escolha != CONTINUAR) return escolha;
        }
    }
    return CONTINUAR;
}

// Liga o menu inicial, a partida e as opções de encerramento.
int main(void) {
    int acao = MENU;
    Partida partida = {0};
    /* Mostra cada mensagem antes de aguardar a próxima tecla no terminal. */
    setvbuf(stdout, NULL, _IONBF, 0);
#ifdef _WIN32
    // Configura o terminal do Windows para exibir os acentos em UTF-8.
    system("chcp 65001 > nul");
#endif
    /* O horário de início fornece a semente do sorteio. */
    srand((unsigned)time(NULL));
    // Mantém o menu e as partidas disponíveis até o jogador sair.
    while (acao != SAIR) {
        if (acao == MENU) {
            /* Validar o arquivo também evita oferecer a carga de um jogo incompleto. */
            int disponivel;
            puts("Jogo da memória");
            disponivel = visitar_salvos(NULL, NULL);
            puts("1 - Novo Jogo");
            if (disponivel) puts("2 - Recarregar partida");
            puts("S - Sair");
            printf("Escolha uma opção e pressione Enter: ");
            acao = entrada(2);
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
            mostrar_resultado(&partida);
            if (acao == FINALIZOU) acao = oferecer_salvar_final(&partida);
            if (acao == CONTINUAR) {
                // Repete as opções finais até o jogador escolher o próximo passo.
                do {
                    puts("1 - Jogar novamente | M - Menu | S - Sair");
                    acao = entrada(1);
                } while (acao != 1 && acao != MENU && acao != SAIR);
            }
        }
        liberar(&partida);
    }
    return 0;
}
#endif
