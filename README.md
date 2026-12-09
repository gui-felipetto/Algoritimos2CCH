# Jogo da memória em C

Trabalho de Algoritmos II do curso de Engenharia de Software da UTFPR, campus Dois Vizinhos. O jogo de terminal oferece os modos solo e contra o computador, com tabuleiros de 18, 20 ou 22 cartas.

## Como testar no Windows

1. Baixe o arquivo [memoria.exe](memoria.exe) e execute-o em uma pasta onde você possa salvar arquivos.
2. No menu, selecione **1 — Novo Jogo**, escolha o modo e o tamanho do tabuleiro.
3. Digite as posições de duas cartas, uma por vez. Depois de ver as duas faces, pressione **Enter** para resolver a rodada.

O jogo salva automaticamente após cada jogada confirmada enquanto houver pares, seja do jogador ou do computador. Ao encontrar o último par, escolha se quer gravar o resultado ou descartar o salvamento. Use **2 — Recarregar partida** no menu inicial para retomar uma partida salva.

As regras da partida e a interface de terminal estão em [memoria_cod.c](memoria_cod.c). As instruções de compilação e os casos de teste estão em [TESTAR.md](TESTAR.md).

## Versão gráfica em Allegro 5

No Windows, execute `jogar-allegro.cmd` com o Allegro 5 instalado no ambiente UCRT64 do MSYS2. Depois da primeira abertura, você também pode abrir `memoria_allegro.exe` diretamente, com as DLLs na mesma pasta. O verso da carta mostra o número da posição. Ao clicar, a face mostra a letra. [Instalação e controles](docs/visual-allegro.md).

As telas ficam em [memoria_allegro.c](memoria_allegro.c). As duas versões usam as mesmas funções de `memoria_cod.c` para o tabuleiro, a pontuação, o computador e os salvamentos. O cabeçalho [memoria.h](memoria.h) declara essas funções e seus tipos.

## Documentação

- [Enunciado original](00-enunciado-original.md)
- [Requisitos e decisões](01-requisitos.md)
- [Roadmap de desenvolvimento](02-roadmap.md)
- [Lógica comentada em C](03-logica-comentada.md)
