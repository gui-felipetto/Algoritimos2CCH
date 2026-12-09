#ifndef MEMORIA_H
#define MEMORIA_H

#define MAX_CARTAS 22

// Cada participante guarda seu próprio placar.
typedef struct Pessoa { int pontos; } Pessoa;

// A face identifica o par. A marca encontrada indica que a carta saiu do jogo.
typedef struct { int face, encontrada; } Carta;

// Estado compartilhado entre o terminal, a interface gráfica e os salvamentos.
typedef struct {
    Carta **matriz;     // Cada ponteiro dá acesso a uma linha do tabuleiro.
    int linhas, colunas;
    int numero_salvo; // Zero enquanto a partida não tem arquivo próprio.
    int modo;         // 1 para solo ou 2 para jogo contra o computador.
    int vez_computador; // A próxima jogada é do computador quando vale 1.
    Pessoa jogador;
    Pessoa computador;
    int memoria[MAX_CARTAS]; // Face + 1 por posição, ou zero se for desconhecida.
    int primeira, segunda;   // Posições começam em 1. Zero indica que falta escolher.
} Partida;

// Preparação e acesso ao tabuleiro.
int preparar_partida(Partida *p, int linhas, int colunas, int modo);
int preparar_partida_opcao(Partida *p, int opcao, int modo);
void liberar(Partida *p);
Carta *carta(Partida *p, int pos);

// Regras da jogada e escolha do computador.
int terminou(Partida *p);
int resolver(Partida *p, Pessoa *quem);
void escolher_computador(Partida *p, int *primeira, int *segunda);

// Gravação, recarga e consulta das partidas disponíveis.
int salvar(Partida *p);
int descartar_salvamento(Partida *p);
int carregar_numero(Partida *p, int numero);
int visitar_salvos(int (*visitar)(const Partida *, void *), void *dados);

#endif
