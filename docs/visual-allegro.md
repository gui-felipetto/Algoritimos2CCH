# Interface do jogo em Allegro 5

A branch `allegro5` parte da tag `v1.0.0-terminal`. A janela usa a lógica em C para preparar o tabuleiro, conferir pares, pontuar, jogar contra o computador e gravar as partidas.

## Telas e controles

| Tela | Ações |
|---|---|
| Menu inicial | Abrir um novo jogo, recarregar uma partida disponível ou sair. |
| Novo jogo | Escolher Solo ou Contra o computador e selecionar 18, 20 ou 22 cartas. |
| Partidas salvas | Escolher a partida pelo número e conferir seu modo e placar. |
| Tabuleiro | Clicar em duas cartas, observar o par e confirmar. Mostrar o placar e oferecer os controles de voltar e sair. |
| Resultado | Mostrar a pontuação final, oferecer o salvamento e permitir jogar de novo, voltar ao menu ou sair. |

O desenho aprovado usa fundo escuro e cartas retangulares. O verso azul tem o número da posição no centro. Ao selecionar uma carta, a face clara mostra a letra no centro.

## Implementação e teste

1. Usar `memoria.h` para compartilhar as funções de `memoria_cod.c` que manipulam a matriz, os placares e os arquivos. Compilar somente `memoria_cod.c` para a versão de terminal e os dois fontes C para a versão gráfica.
2. Em `memoria_allegro.c`, ligar o mouse, o teclado e o fechamento da janela às telas. Exibir a jogada do computador até a confirmação do jogador.
3. Testar os três tamanhos, os dois modos, a recarga, o retorno ao menu e a confirmação de salvamento no último par.

## Como abrir no Windows

Com o Allegro 5 e o GCC instalados no MSYS2 UCRT64, abra [jogar-allegro.cmd](../jogar-allegro.cmd). O lançador compila o jogo na primeira abertura, copia as DLLs e inicia a janela. Depois, você também pode abrir `memoria_allegro.exe` diretamente, com as DLLs ao lado dele. Execute `jogar-allegro.cmd --compilar` depois de editar o fonte. O lançador usa `C:\msys64` por padrão. Para outra instalação, configure `MSYS2_ROOT` com o caminho correspondente.

Para preparar o ambiente em outro computador, instale o MSYS2 e execute no terminal **MSYS2 UCRT64**.

```bash
pacman -Syu
pacman -S --needed mingw-w64-ucrt-x86_64-gcc mingw-w64-ucrt-x86_64-allegro
```

Clique nas duas cartas e use **Confirmar par** ou **Enter** para resolver a jogada. Use **Menu** ou **Esc** para voltar ao menu. Os salvamentos binários são compartilhados com o terminal quando as versões são executadas na mesma pasta.
