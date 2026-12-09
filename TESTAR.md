# Jogo da memória em C | Versão inicial de testes

Abra [memoria_cod.c](memoria_cod.c) no Dev-C++ e pressione **F11** para compilar e executar. O menu deve aparecer no terminal. Para rodar o executável de terminal incluído no Git, abra o PowerShell na pasta do jogo e digite `.\memoria.exe`.

Mantenha `memoria_cod.c` e `memoria.h` na mesma pasta. No Linux, compile com `gcc memoria_cod.c -o memoria` e execute com `./memoria`.

### Se aparecer o erro 4551

O Controle Inteligente de Aplicativos do Windows bloqueou o executável nesta máquina antes de abrir o menu. A Microsoft informa que esse recurso não oferece exceção por aplicativo. Para testar com a proteção ativa, use outro computador que permita executar programas compilados no Dev-C++. [Documentação da Microsoft](https://support.microsoft.com/en-gb/windows/security/threat-malware-protection/smart-app-control-frequently-asked-questions).

## Como jogar

1. Escolha **1 — Novo Jogo**. Selecione **1 — Solo** ou **2 — Contra o computador**. No menu de tamanhos, **1** abre 18 cartas, **2** abre 20 e **3** abre 22.
2. Digite o número de uma posição e pressione Enter. O verso é `[?]` e a face é uma letra. Escolha outra posição com o mesmo procedimento.
3. Com as duas faces visíveis, pressione Enter para resolver a jogada. Letras iguais retiram o par e somam 5 pontos a quem jogou. Letras diferentes voltam a ficar ocultas e descontam 1 ponto. O jogo salva automaticamente após cada jogada confirmada enquanto houver pares.
4. No menu inicial, escolha **2 — Recarregar partida**, leia a lista e digite o número desejado. Cada jogo tem seu arquivo `partida-N.bin` na pasta da execução. Novos salvamentos da mesma partida atualizam o mesmo número.

Contra o computador, as duas cartas escolhidas ficam visíveis até você pressionar **Enter**. Use **M** ou **S** para sair antes da confirmação e retomar da última jogada salva. A recarga restaura o tabuleiro, os dois placares e a vez de quem jogaria a seguir. O computador volta a aprender as posições conforme as cartas aparecem.

O arquivo `partidas.txt` guarda um número de partida por linha. O número só entra no índice depois que o arquivo binário é gravado. Se a gravação falhar, a tentativa seguinte pode usar o mesmo número. O jogo reconhece a sequência anterior de arquivos a partir de `partida-1.bin`, mesmo sem índice. Se uma cópia antiga tiver lacunas na numeração, crie o índice com os números dos arquivos que você quer recuperar.

## Decisões provisórias para testar

O protótipo usa 2 linhas × 11 colunas para 22 cartas e permite que o primeiro erro leve de zero a −1. Os tamanhos confirmados usam 6 × 3 para 18 cartas e 5 × 4 para 20.

## Roteiro curto de teste manual

- No menu de quantidades, escolha 4 e depois 1. Confira o aviso e conte as 18 posições.
- Escolha uma posição e tente repeti-la. Confira que a carta continua aberta e que o placar permanece igual.
- Conclua uma rodada, abra uma carta na rodada seguinte, saia e recarregue a partida. Confira o placar salvo e que a carta aberta voltou a ficar oculta.
- Conclua uma rodada em outra partida com um tamanho diferente. Confira que ambas aparecem no menu e carregue a mais antiga.
- Encontre o último par e confira os pontos finais. Escolha **Não salvar** e confirme que essa partida sumiu da recarga e que as outras continuam disponíveis. Em outra partida, escolha **Salvar** e recarregue para conferir o resultado final. Use **Jogar novamente** para verificar o placar inicial em zero.
- No modo contra o computador, com quatro cartas restantes, acerte um par. Assim que aparecerem as cartas do computador, volte ao menu antes de confirmá-las. Ao recarregar, confira os 5 pontos a mais, as duas cartas restantes e a vez do computador. Confirme o último par e confira o resultado e a opção de gravá-lo.

A interface gráfica com Allegro 5 está prevista para a etapa posterior à validação da lógica no terminal.
