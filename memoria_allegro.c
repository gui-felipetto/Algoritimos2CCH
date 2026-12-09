/* Interface gráfica. As regras da partida ficam na lógica compartilhada. */
#define ALLEGRO_NO_MAGIC_MAIN
#include <allegro5/allegro.h>
#include <allegro5/allegro_font.h>
#include <allegro5/allegro_primitives.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "memoria.h"

#define LARGURA 1040
#define ALTURA 720
#define SALVOS_POR_PAGINA 6

// A tela indica onde o jogador está no menu ou na partida.
typedef enum { INICIO, MODO, TAMANHO, SALVOS, TABULEIRO, FINAL } Tela;

// Cada ação liga uma área clicável a uma operação do jogo.
typedef enum {
    NOVO, ABRIR_SALVOS, SAIR, VOLTAR, DEFINIR_MODO, INICIAR, CARREGAR,
    CARTA, CONFIRMAR, ANTERIOR, PROXIMA, GRAVAR, NAO_GRAVAR
} Acao;

typedef struct { float x, y, w, h; } Retangulo;
typedef struct { Retangulo area; Acao acao; int valor; } Botao;

// A lista guarda apenas os dados que aparecem no botão da partida.
typedef struct {
    int numero, cartas, modo, jogador, computador;
} Resumo;

typedef struct {
    Resumo itens[SALVOS_POR_PAGINA];
    int pular, total, tem_mais;
} Pagina;

// Reúne a partida e os dados usados para desenhar e navegar pelas telas.
typedef struct {
    Tela tela;
    Partida partida;
    ALLEGRO_FONT *fonte;
    Botao botoes[MAX_CARTAS + 8];
    Pagina pagina;
    int total_botoes, modo, indice, tem_salvos, perguntar_gravacao, rodando;
    int par_a_gravar; // Impede revelar o par se houve falha na gravação.
    int mouse_x, mouse_y;
    const char *aviso;
    const char *ultima_jogada;
} Jogo;

// Converte os três valores RGB para o tipo de cor do Allegro.
static ALLEGRO_COLOR cor(int r, int g, int b) {
    return al_map_rgb(r, g, b);
}

// Verifica se a posição do mouse está dentro de um botão ou de uma carta.
static int dentro(Retangulo r, int x, int y) {
    return x >= r.x && x < r.x + r.w && y >= r.y && y < r.y + r.h;
}

// Desenha o fundo e a borda dos retângulos da interface.
static void caixa(Retangulo r, ALLEGRO_COLOR fundo, ALLEGRO_COLOR borda) {
    al_draw_filled_rounded_rectangle(r.x, r.y, r.x + r.w, r.y + r.h, 9, 9, fundo);
    al_draw_rounded_rectangle(r.x, r.y, r.x + r.w, r.y + r.h, 9, 9, borda, 1);
}

// Amplia a fonte nativa do Allegro sem depender de um arquivo externo.
static void texto(Jogo *j, float x, float y, float escala, int alinhamento,
                  ALLEGRO_COLOR tinta, const char *frase) {
    ALLEGRO_TRANSFORM original = *al_get_current_transform(), posicao;
    al_identity_transform(&posicao);
    al_scale_transform(&posicao, escala, escala);
    al_translate_transform(&posicao, x, y);
    al_use_transform(&posicao);
    al_draw_text(j->fonte, tinta, 0, 0, alinhamento, frase);
    // Restaura a escala e a posição usadas pelos outros elementos da tela.
    al_use_transform(&original);
}

// Guarda a mesma área para o desenho e para o clique.
static void registrar(Jogo *j, Retangulo r, Acao acao, int valor) {
    j->botoes[j->total_botoes++] = (Botao){r, acao, valor};
}

// Desenha o botão, ajusta o texto à largura e registra a ação do clique.
static void botao(Jogo *j, Retangulo r, const char *rotulo, Acao acao, int valor, int destaque) {
    int sobre = dentro(r, j->mouse_x, j->mouse_y);
    float escala = 2, largura_texto = al_get_text_width(j->fonte, rotulo);
    ALLEGRO_COLOR fundo = destaque ? cor(39, 93, 189) : cor(30, 47, 72);
    // Reduz a escala se o rótulo ultrapassar a largura disponível.
    if (largura_texto * escala > r.w - 24) escala = (r.w - 24) / largura_texto;
    if (sobre) fundo = destaque ? cor(50, 115, 225) : cor(43, 65, 95);
    caixa(r, fundo, sobre ? cor(132, 177, 255) : cor(67, 99, 144));
    texto(j, r.x + r.w / 2, r.y + (r.h - al_get_font_line_height(j->fonte) * escala) / 2,
          escala, ALLEGRO_ALIGN_CENTER,
          cor(248, 250, 252), rotulo);
    registrar(j, r, acao, valor);
}

// Coloca um botão centralizado na altura indicada.
static void linha_menu(Jogo *j, float y, const char *titulo, Acao acao, int valor, int destaque) {
    botao(j, (Retangulo){355, y, 330, 54}, titulo, acao, valor, destaque);
}

// Exibe o título centralizado no topo da tela.
static void titulo(Jogo *j, const char *nome) {
    texto(j, LARGURA / 2, 128, 5, ALLEGRO_ALIGN_CENTER, cor(241, 245, 249), nome);
}

// Exibe o menu inicial ou as escolhas de modo e tamanho.
static void menus(Jogo *j) {
    if (j->tela == INICIO) {
        titulo(j, "Jogo da memória");
        linha_menu(j, 305, "Novo jogo", NOVO, 0, 1);
        // Só oferece recarga quando existe uma partida válida.
        if (j->tem_salvos) linha_menu(j, 373, "Recarregar partida", ABRIR_SALVOS, 0, 0);
        linha_menu(j, j->tem_salvos ? 441 : 373, "Sair", SAIR, 0, 0);
    } else if (j->tela == MODO) {
        titulo(j, "Modo de jogo");
        linha_menu(j, 291, "Solo", DEFINIR_MODO, 1, 1);
        linha_menu(j, 359, "Contra o computador", DEFINIR_MODO, 2, 0);
        linha_menu(j, 427, "Voltar", VOLTAR, 0, 0);
    } else {
        titulo(j, "Tamanho do tabuleiro");
        linha_menu(j, 255, "18 cartas", INICIAR, 1, 1);
        linha_menu(j, 322, "20 cartas", INICIAR, 2, 0);
        linha_menu(j, 389, "22 cartas", INICIAR, 3, 0);
        linha_menu(j, 456, "Voltar", VOLTAR, 0, 0);
    }
}

// Guarda apenas os resumos da página atual na lista de salvamentos.
static int resumir_salvo(const Partida *p, void *dados) {
    Pagina *pagina = dados;
    // Pula os resultados das páginas anteriores.
    if (pagina->pular > 0) {
        pagina->pular--;
        return 1;
    }
    // Um resultado além do limite indica que existe outra página.
    if (pagina->total == SALVOS_POR_PAGINA) {
        pagina->tem_mais = 1;
        return 0;
    }
    pagina->itens[pagina->total++] = (Resumo){
        p->numero_salvo, p->linhas * p->colunas, p->modo,
        p->jogador.pontos, p->computador.pontos
    };
    return 1;
}

// Lê a página quando o jogador entra na lista ou muda de página.
static void carregar_pagina(Jogo *j, int indice) {
    j->indice = indice;
    j->pagina = (Pagina){0};
    j->pagina.pular = indice;
    visitar_salvos(resumir_salvo, &j->pagina);
}

// Desenha os resumos já lidos e oferece botões para navegar e recarregar.
static void tela_salvos(Jogo *j) {
    const Pagina *pagina = &j->pagina;
    int i;
    titulo(j, "Partidas salvas");
    if (!pagina->total)
        texto(j, LARGURA / 2, 310, 2, ALLEGRO_ALIGN_CENTER,
              cor(188, 205, 226), "Nenhuma partida nesta página.");
    // Cria um botão clicável para cada partida da página.
    for (i = 0; i < pagina->total; i++) {
        Resumo r = pagina->itens[i];
        char rotulo[112];
        if (r.modo == 2)
            snprintf(rotulo, sizeof rotulo, "#%d   %d cartas   Contra PC   %d x %d",
                     r.numero, r.cartas, r.jogador, r.computador);
        else
            snprintf(rotulo, sizeof rotulo, "#%d   %d cartas   Solo   %d pontos",
                     r.numero, r.cartas, r.jogador);
        botao(j, (Retangulo){244, 218 + 58 * i, 552, 47}, rotulo, CARREGAR, r.numero, 0);
    }
    if (j->indice)
        botao(j, (Retangulo){244, 605, 145, 48}, "Anterior", ANTERIOR, 0, 0);
    if (pagina->tem_mais)
        botao(j, (Retangulo){651, 605, 145, 48}, "Próxima", PROXIMA, 0, 0);
    botao(j, (Retangulo){450, 605, 140, 48}, "Voltar", VOLTAR, 0, 0);
}

// Ajusta o tamanho das cartas ao espaço disponível e centraliza a matriz.
static void desenhar_cartas(Jogo *j) {
    Partida *p = &j->partida;
    // Com a segunda posição preenchida, a próxima ação é confirmar o par.
    int aceitando_cartas = !p->segunda;
    float espaco = 10, largura = (916 - espaco * (p->colunas - 1)) / p->colunas;
    float altura = (394 - espaco * (p->linhas - 1)) / p->linhas;
    int linha, coluna;
    if (largura > 142) largura = 142;
    if (altura > 116) altura = 116;
    float x = (LARGURA - largura * p->colunas - espaco * (p->colunas - 1)) / 2;
    float y = 350 - (altura * p->linhas + espaco * (p->linhas - 1)) / 2;
    // Desenha cada linha nas mesmas dimensões da matriz da partida.
    for (linha = 0; linha < p->linhas; linha++) {
        // Calcula o retângulo e o número de cada carta na linha.
        for (coluna = 0; coluna < p->colunas; coluna++) {
            int pos = linha * p->colunas + coluna + 1;
            Carta atual = p->matriz[linha][coluna];
            int aberta = !j->par_a_gravar && (pos == p->primeira || pos == p->segunda);
            Retangulo r = {x + coluna * (largura + espaco), y + linha * (altura + espaco),
                           largura, altura};
            char rotulo[16];
            // Mantém vazia a posição de uma carta retirada.
            if (atual.encontrada) continue;
            // A face mostra a letra. O verso mostra o número da posição.
            if (aberta) {
                snprintf(rotulo, sizeof rotulo, "%c", 'A' + atual.face);
                caixa(r, cor(238, 245, 255), cor(136, 185, 255));
            } else {
                int sobre = aceitando_cartas && dentro(r, j->mouse_x, j->mouse_y);
                snprintf(rotulo, sizeof rotulo, "%d", pos);
                caixa(r, sobre ? cor(55, 105, 189) : cor(28, 65, 130), cor(75, 115, 183));
                if (aceitando_cartas) registrar(j, r, CARTA, pos);
            }
            texto(j, r.x + r.w / 2, r.y + r.h / 2 - 12, 3, ALLEGRO_ALIGN_CENTER,
                  aberta ? cor(21, 42, 73) : cor(240, 247, 255), rotulo);
        }
    }
}

// Mostra o placar, as cartas e a instrução da etapa atual.
static void tela_tabuleiro(Jogo *j) {
    Partida *p = &j->partida;
    char pontos[80];
    const char *instrucao;
    texto(j, 48, 38, 3, ALLEGRO_ALIGN_LEFT, cor(242, 247, 255), "Jogo da memória");
    if (p->modo == 2)
        snprintf(pontos, sizeof pontos, "Você %d   |   Computador %d",
                 p->jogador.pontos, p->computador.pontos);
    else
        snprintf(pontos, sizeof pontos, "Pontuação %d", p->jogador.pontos);
    texto(j, 992, 44, 2, ALLEGRO_ALIGN_RIGHT, cor(164, 200, 252), pontos);
    caixa((Retangulo){48, 135, 944, 430}, cor(19, 30, 47), cor(50, 74, 106));
    desenhar_cartas(j);
    // A instrução depende das escolhas atuais, do turno e do estado da gravação.
    if (j->par_a_gravar) instrucao = "Grave as escolhas para revelar as cartas.";
    else if (p->segunda && p->vez_computador) instrucao = "Observe as cartas do computador.";
    else if (p->segunda) instrucao = "Confirme quando terminar de observar o par.";
    else if (p->primeira) instrucao = "Escolha a segunda carta.";
    else instrucao = "Escolha a primeira carta.";
    texto(j, 50, 589, 2, ALLEGRO_ALIGN_LEFT, cor(228, 235, 247), instrucao);
    if (p->segunda)
        botao(j, (Retangulo){761, 578, 230, 50},
              j->par_a_gravar ? "Tentar salvar" : "Confirmar par", CONFIRMAR, 0, 1);
    botao(j, (Retangulo){748, 647, 136, 44}, "Menu", VOLTAR, 0, 0);
    botao(j, (Retangulo){897, 647, 94, 44}, "Sair", SAIR, 0, 0);
}

// Mostra o resultado e, se for uma nova conclusão, pergunta se deve gravá-lo.
static void tela_final(Jogo *j) {
    Partida *p = &j->partida;
    char resultado[92];
    const char *titulo_final = "Partida concluída";
    // No modo contra o computador, os dois placares determinam o resultado.
    if (p->modo == 2) {
        snprintf(resultado, sizeof resultado, "Você %d   |   Computador %d",
                 p->jogador.pontos, p->computador.pontos);
        if (p->jogador.pontos > p->computador.pontos) titulo_final = "Você venceu!";
        else if (p->jogador.pontos < p->computador.pontos) titulo_final = "O computador venceu";
        else titulo_final = "Empate";
    } else snprintf(resultado, sizeof resultado, "Pontuação final %d", p->jogador.pontos);
    titulo(j, titulo_final);
    texto(j, LARGURA / 2, 224, 3, ALLEGRO_ALIGN_CENTER, cor(164, 200, 252), resultado);
    if (j->ultima_jogada)
        texto(j, LARGURA / 2, 272, 2, ALLEGRO_ALIGN_CENTER, cor(228, 235, 247), j->ultima_jogada);
    // As opções de navegação ficam disponíveis depois da decisão de gravação.
    if (j->perguntar_gravacao) {
        texto(j, LARGURA / 2, 314, 2, ALLEGRO_ALIGN_CENTER, cor(228, 235, 247),
              "Salvar o resultado final?");
        botao(j, (Retangulo){319, 365, 190, 52}, "Salvar", GRAVAR, 0, 1);
        botao(j, (Retangulo){531, 365, 190, 52}, "Não salvar", NAO_GRAVAR, 0, 0);
        if (p->numero_salvo)
            texto(j, LARGURA / 2, 445, 1.5, ALLEGRO_ALIGN_CENTER, cor(169, 188, 213),
                  "Não salvar descarta o progresso salvo desta partida.");
    } else {
        linha_menu(j, 326, "Jogar novamente", NOVO, 0, 1);
        linha_menu(j, 393, "Voltar ao menu", VOLTAR, 0, 0);
        linha_menu(j, 460, "Sair", SAIR, 0, 0);
    }
}

// Reconstrói a tela e suas áreas clicáveis depois de cada evento.
static void desenhar(Jogo *j) {
    // Registra novamente as áreas clicáveis da tela que será exibida.
    j->total_botoes = 0;
    al_clear_to_color(cor(13, 22, 37));
    if (j->tela == TABULEIRO) tela_tabuleiro(j);
    else if (j->tela == SALVOS) tela_salvos(j);
    else if (j->tela == FINAL) tela_final(j);
    else menus(j);
    if (j->aviso) {
        if (j->tela == TABULEIRO)
            texto(j, 50, 654, 2, ALLEGRO_ALIGN_LEFT, cor(250, 211, 136), j->aviso);
        else
            texto(j, LARGURA / 2, 677, 2, ALLEGRO_ALIGN_CENTER, cor(250, 211, 136), j->aviso);
    }
    al_flip_display();
}

// Libera a partida aberta e atualiza a disponibilidade da recarga no menu.
static void ir_inicio(Jogo *j) {
    liberar(&j->partida);
    j->aviso = NULL;
    j->tela = INICIO;
    j->tem_salvos = visitar_salvos(NULL, NULL);
}

// Grava as duas posições antes de liberar a exibição das faces.
static void gravar_par_pendente(Jogo *j) {
    j->par_a_gravar = !salvar(&j->partida);
    j->aviso = j->par_a_gravar ? "Falha ao salvar as escolhas." : NULL;
}

// Abre o tabuleiro na vez indicada pela partida nova ou pelo salvamento.
static void abrir_tabuleiro(Jogo *j) {
    Partida *p = &j->partida;
    j->tela = TABULEIRO;
    j->aviso = NULL;
    j->ultima_jogada = NULL;
    j->par_a_gravar = 0;
    // O computador só sorteia quando começa a vez sem um par salvo.
    if (p->vez_computador && !p->segunda) {
        escolher_computador(p, &p->primeira, &p->segunda);
        gravar_par_pendente(j);
    }
}

// Salva a jogada confirmada antes de exibir o próximo par.
static void finalizar_jogada(Jogo *j, const char *aviso) {
    if (terminou(&j->partida)) {
        // O último par abre o resultado para o jogador decidir se quer salvá-lo.
        j->tela = FINAL;
        j->perguntar_gravacao = 1;
        j->ultima_jogada = aviso;
        j->aviso = NULL;
    } else {
        int salvou = salvar(&j->partida);
        abrir_tabuleiro(j);
        // Se o computador gravou seu par, o novo arquivo já contém o placar atualizado.
        if (!j->par_a_gravar)
            j->aviso = (salvou || j->partida.vez_computador) ? aviso : "Falha no salvamento automático.";
    }
}

// Resolve as duas cartas reveladas e pontua quem fez a jogada.
static void confirmar(Jogo *j) {
    Partida *p = &j->partida;
    int acertou, vez_computador;
    if (!p->segunda) return;
    // Em caso de falha de gravação, este clique só tenta gravar o par novamente.
    if (j->par_a_gravar) {
        gravar_par_pendente(j);
        return;
    }
    // Guarda de quem é o par, pois resolver já indica quem joga em seguida.
    vez_computador = p->vez_computador;
    acertou = resolver(p, vez_computador ? &p->computador : &p->jogador);
    if (vez_computador)
        finalizar_jogada(j, acertou ? "O computador formou um par. +5 pontos."
                                   : "O computador errou. -1 ponto.");
    else
        finalizar_jogada(j, acertou ? "Você formou um par. +5 pontos." : "Você errou. -1 ponto.");
}

// Pede uma escolha explícita antes de abandonar o resultado final.
static int pode_sair_da_tela(Jogo *j) {
    if (j->tela != FINAL || !j->perguntar_gravacao) return 1;
    j->aviso = "Escolha Salvar ou Não salvar para continuar.";
    return 0;
}

// Volta do tamanho para o modo. Nas outras telas, retorna ao início.
static void voltar(Jogo *j) {
    if (!pode_sair_da_tela(j)) return;
    if (j->tela == TAMANHO) {
        j->aviso = NULL;
        j->tela = MODO;
    } else ir_inicio(j);
}

// Executa a ação associada ao botão ou à carta que recebeu o clique.
static void clicar(Jogo *j, Acao acao, int valor) {
    Partida *p = &j->partida;
    switch (acao) {
        case NOVO: liberar(p); j->aviso = NULL; j->tela = MODO; break;
        case ABRIR_SALVOS:
            carregar_pagina(j, 0);
            j->aviso = NULL;
            j->tela = SALVOS;
            break;
        case SAIR:
            if (pode_sair_da_tela(j)) j->rodando = 0;
            break;
        case VOLTAR: voltar(j); break;
        case DEFINIR_MODO: j->modo = valor; j->aviso = NULL; j->tela = TAMANHO; break;
        case INICIAR:
            if (preparar_partida_opcao(p, valor, j->modo))
                abrir_tabuleiro(j);
            else j->aviso = "Não foi possível preparar a partida.";
            break;
        case CARREGAR:
            if (carregar_numero(p, valor)) {
                abrir_tabuleiro(j);
                // Uma partida concluída volta direto ao resultado que já foi salvo.
                if (terminou(p)) { j->tela = FINAL; j->perguntar_gravacao = 0; }
            } else j->aviso = "Não foi possível carregar esta partida.";
            break;
        case CARTA:
            j->aviso = NULL;
            // Guarda a primeira escolha e grava o par assim que a segunda chegar.
            if (!p->primeira) p->primeira = valor;
            else {
                p->segunda = valor;
                gravar_par_pendente(j);
            }
            break;
        case CONFIRMAR: confirmar(j); break;
        case ANTERIOR: carregar_pagina(j, j->indice - SALVOS_POR_PAGINA); break;
        case PROXIMA: carregar_pagina(j, j->indice + SALVOS_POR_PAGINA); break;
        case GRAVAR:
            // Mantém a pergunta aberta se a gravação do resultado falhar.
            if (salvar(p)) {
                j->aviso = "Resultado salvo.";
                j->perguntar_gravacao = 0;
            } else j->aviso = "Falha ao salvar. Confira a pasta.";
            break;
        case NAO_GRAVAR:
            // Descarta apenas o salvamento automático da partida concluída.
            if (descartar_salvamento(p)) {
                j->aviso = NULL;
                j->perguntar_gravacao = 0;
            } else j->aviso = "Falha ao descartar o salvamento.";
            break;
    }
}

// Inicializa a janela, recebe eventos e libera os recursos ao sair.
int main(void) {
    ALLEGRO_DISPLAY *janela = NULL;
    ALLEGRO_EVENT_QUEUE *fila = NULL;
    Jogo j = {0};

    // Prepara os dispositivos de entrada e os recursos usados no desenho.
    if (!al_init() || !al_install_mouse() || !al_install_keyboard() ||
        !al_init_font_addon() || !al_init_primitives_addon()) {
        fputs("Não foi possível iniciar o Allegro 5.\n", stderr);
        return 1;
    }
    al_set_new_display_option(ALLEGRO_SAMPLE_BUFFERS, 1, ALLEGRO_SUGGEST);
    al_set_new_display_option(ALLEGRO_SAMPLES, 4, ALLEGRO_SUGGEST);
    janela = al_create_display(LARGURA, ALTURA);
    fila = al_create_event_queue();
    j.fonte = al_create_builtin_font();
    if (!janela || !fila || !j.fonte) {
        fputs("Não foi possível preparar a janela do jogo.\n", stderr);
        // Libera apenas os recursos que chegaram a ser criados.
        if (j.fonte) al_destroy_font(j.fonte);
        if (fila) al_destroy_event_queue(fila);
        if (janela) al_destroy_display(janela);
        return 1;
    }
    al_set_window_title(janela, "Jogo da memória");
    // A mesma fila recebe o fechamento da janela, movimentos e cliques do mouse e teclas.
    al_register_event_source(fila, al_get_display_event_source(janela));
    al_register_event_source(fila, al_get_mouse_event_source());
    al_register_event_source(fila, al_get_keyboard_event_source());
    srand((unsigned)time(NULL));
    j.rodando = 1;
    ir_inicio(&j);

    // Espera eventos e atualiza a tela após cada ação do jogador.
    while (j.rodando) {
        ALLEGRO_EVENT evento;
        desenhar(&j);
        al_wait_for_event(fila, &evento);
        if (evento.type == ALLEGRO_EVENT_DISPLAY_CLOSE) clicar(&j, SAIR, 0);
        else if (evento.type == ALLEGRO_EVENT_MOUSE_AXES) {
            // Atualiza a posição usada para destacar o elemento sob o ponteiro.
            j.mouse_x = evento.mouse.x;
            j.mouse_y = evento.mouse.y;
        } else if (evento.type == ALLEGRO_EVENT_MOUSE_BUTTON_DOWN && evento.mouse.button == 1) {
            int i;
            // Busca o botão ou a carta que contém o ponto clicado.
            for (i = 0; i < j.total_botoes; i++) {
                Botao b = j.botoes[i];
                if (dentro(b.area, evento.mouse.x, evento.mouse.y)) {
                    clicar(&j, b.acao, b.valor);
                    break;
                }
            }
        } else if (evento.type == ALLEGRO_EVENT_KEY_DOWN) {
            // Esc volta ou fecha o jogo. Enter tenta confirmar o par atual.
            if (evento.keyboard.keycode == ALLEGRO_KEY_ESCAPE) {
                if (j.tela == INICIO) j.rodando = 0;
                else voltar(&j);
            } else if (evento.keyboard.keycode == ALLEGRO_KEY_ENTER &&
                       j.tela == TABULEIRO) confirmar(&j);
        }
    }
    liberar(&j.partida);
    al_destroy_font(j.fonte);
    al_destroy_event_queue(fila);
    al_destroy_display(janela);
    return 0;
}
