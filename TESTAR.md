# Jogo da memória em C | Versão inicial de testes

Abra [memoria_cod.c](memoria_cod.c) no Dev-C++ e pressione **F11** para compilar e executar. O menu deve aparecer no terminal. Para rodar o executável de terminal incluído no Git, abra o PowerShell na pasta do jogo e digite `.\memoria.exe`.

Mantenha `memoria_cod.c` e `memoria.h` na mesma pasta. No Linux, compile com `gcc memoria_cod.c -o memoria` e execute com `./memoria`.

### Se aparecer o erro 4551

O Controle Inteligente de Aplicativos do Windows bloqueou o executável nesta máquina antes de abrir o menu. A Microsoft informa que esse recurso não oferece exceção por aplicativo. Para testar com a proteção ativa, use outro computador que permita executar programas compilados no Dev-C++. [Documentação da Microsoft](https://support.microsoft.com/en-gb/windows/security/threat-malware-protection/smart-app-control-frequently-asked-questions).

## Como jogar

1. Escolha **1 — Novo Jogo**. Selecione **1 — Solo** ou **2 — Contra o computador**. No menu de tamanhos, **1** abre 18 cartas, **2** abre 20 e **3** abre 22.
2. Digite o número de uma posição e pressione Enter. O verso é `[?]` e a face é uma letra. Escolha outra posição com o mesmo procedimento.
3. O jogo grava as duas posições assim que o par é escolhido. Com as faces visíveis, pressione Enter para confirmar. Letras iguais retiram o par e somam 5 pontos a quem jogou. Letras diferentes voltam a ficar ocultas e descontam 1 ponto. Se ainda houver pares, o jogo grava o placar atualizado.
4. No menu inicial, escolha **2 — Recarregar partida**, leia a lista e digite o número desejado. Cada jogo tem seu arquivo `partida-N.bin` na pasta da execução. Novos salvamentos da mesma partida atualizam o mesmo número.

As duas cartas escolhidas ficam visíveis até a confirmação. Se usar **M** ou **S** antes de confirmar, a recarga mostra o mesmo par, com a vez e o placar do momento da escolha. A memória das cartas vistas pelo computador existe durante a sessão. Ao recarregar, ela começa vazia e volta a ser preenchida conforme as cartas aparecem.

O arquivo `partidas.txt` guarda um número de partida por linha. O número só entra no índice depois que o arquivo binário é gravado. Se a gravação falhar, a tentativa seguinte pode usar o mesmo número. O jogo reconhece a sequência anterior de arquivos a partir de `partida-1.bin`, mesmo sem índice. Se uma cópia antiga tiver lacunas na numeração, crie o índice com os números dos arquivos que você quer recuperar.

## Decisões provisórias para testar

O protótipo usa 2 linhas × 11 colunas para 22 cartas e permite que o primeiro erro leve de zero a −1. Os tamanhos confirmados usam 6 × 3 para 18 cartas e 5 × 4 para 20.

## Roteiro curto de teste manual

- No menu de quantidades, escolha 4 e depois 1. Confira o aviso e conte as 18 posições.
- Escolha uma posição e tente repeti-la. Confira que a carta continua aberta e que o placar permanece igual.
- No solo, escolha duas cartas e saia antes de confirmar. Recarregue e confira as mesmas posições e o mesmo placar. Confirme uma vez e verifique a variação de pontos.
- Conclua uma rodada, abra uma carta na rodada seguinte, saia e recarregue a partida. Confira o placar salvo e que a carta aberta voltou a ficar oculta.
- Conclua uma rodada em outra partida com um tamanho diferente. Confira que ambas aparecem no menu e carregue a mais antiga.
- Encontre o último par e confira o aviso de +5 pontos e o placar final. No terminal, tente voltar com **M** ou sair com **S**. No Allegro, tente **Esc** ou fechar a janela. A tela deve pedir que você escolha **Salvar** ou **Não salvar**. Escolha **Não salvar** e confirme que essa partida sumiu da recarga e que as outras continuam disponíveis. Em outra partida, escolha **Salvar** e recarregue para conferir o resultado final. Use **Jogar novamente** para verificar o placar inicial em zero.
- No modo contra o computador, feche a partida com o par dele revelado. Reabra mais de uma vez e confira o mesmo par e o mesmo placar. Após confirmar, confira a mudança de pontos e, se o par for o último, a opção de gravar o resultado.

Para executar a versão gráfica, use `jogar-allegro.cmd`. As instruções de compilação estão no [guia do Allegro](docs/visual-allegro.md).
