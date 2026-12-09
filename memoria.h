#ifndef MEMORIA_H
#define MEMORIA_H

#define MAX_CARTAS 22

typedef struct Pessoa { int pontos; } Pessoa;
typedef struct { int face, encontrada; } Carta;

typedef struct {
    Carta **matriz;
    int linhas, colunas;
    int numero_salvo; // Zero enquanto a partida não tem arquivo próprio.
    int modo;         // 1 para solo ou 2 para jogo contra o computador.
    int vez_computador; // A próxima jogada é do computador quando vale 1.
    Pessoa jogador;
    Pessoa computador;
    int memoria[MAX_CARTAS]; // Face + 1 por posição, ou zero se for desconhecida.
    int primeira, segunda;   // Posições começam em 1. Zero indica que falta escolher.
} Partida;

int preparar_partida(Partida *p, int linhas, int colunas, int modo);
void liberar(Partida *p);
Carta *carta(Partida *p, int pos);
int terminou(Partida *p);
int resolver(Partida *p, Pessoa *quem);
void escolher_computador(Partida *p, int *primeira, int *segunda);
int salvar(Partida *p);
int descartar_salvamento(Partida *p);
int carregar_numero(Partida *p, int numero);
int visitar_salvos(int (*visitar)(const Partida *, void *), void *dados);

#endif
