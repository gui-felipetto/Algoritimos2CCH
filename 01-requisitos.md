# Jogo da memória | Requisitos do trabalho prático

UTFPR · Campus Dois Vizinhos · Engenharia de Software · Algoritmos II  
Professores Teruo M. Maruyama, Evandro M. Kuszera e Rodrigo T. Pagno

O [enunciado original](00-enunciado-original.md) é a referência para o trio. Este documento reúne as regras das seções 1.1 a 1.7. O [roadmap](02-roadmap.md) indica em que ordem desenvolvê-las. O [guia de lógica](03-logica-comentada.md) mostra como explicar o código na entrega.

## Regras de uma partida

| Momento | O que o programa deve fazer |
|---|---|
| Menu inicial | Exibir **Novo Jogo** e **Sair**. Exibir **Recarregar partida** somente quando houver um jogo salvo. |
| Novo jogo | Permitir escolher um número par entre 18 e 22 cartas. As possibilidades são 18, 20 e 22, correspondentes a 9, 10 e 11 pares. O jogador começa com zero pontos. |
| Preparação | Distribuir os pares aleatoriamente em uma matriz alocada dinamicamente. Cada par tem duas cartas de face equivalente. Todas começam ocultas e têm o mesmo verso. |
| Rodada | Gravar as duas posições ao concluir a escolha do par. Exibir as faces e esperar a confirmação para aplicar a pontuação. Se ainda houver pares, gravar o placar atualizado. |
| Acerto | Aumentar a pontuação do jogador e retirar aquele par do jogo. As duas cartas deixam de estar disponíveis para escolha. |
| Erro | Diminuir a pontuação do jogador e voltar as duas cartas para baixo depois de mostrar suas faces. |
| Navegação | Permitir sair do programa a qualquer momento do jogo. Durante a partida, também permitir voltar ao menu inicial. |
| Carregamento | Listar as partidas salvas e recuperar o tabuleiro, os pares encontrados, o placar e as duas posições pendentes da partida escolhida. |
| Fim | Encerrar a partida quando todos os pares forem encontrados. Apresentar a pontuação final, perguntar se o jogador quer gravar o resultado e oferecer as opções **Jogar novamente**, **Retornar ao menu inicial** e **Sair**. |

## Desenvolvimento, bônus e avaliação

- Desenvolver em **C**, em **trio da mesma turma**, usando funções, ponteiros, registros, alocação dinâmica de memória e arquivos. A disposição das cartas deve usar ao menos uma matriz dinâmica.
- O trio escolheu realizar o bônus de interface gráfica com **Allegro 5**, ao final do desenvolvimento da lógica. O enunciado prevê até **3,0 pontos adicionais** para uma interface sem bugs caso a nota máxima ainda não tenha sido atingida. O tutorial de instalação e o exemplo dos professores ficam no Moodle.
- Entregar o código-fonte organizado e comentado, com explicação clara de cada parte. Entrega e apresentação seguem o dia e horário do planejamento da disciplina.
- A avaliação é individual. O programa vale **6,0** e a apresentação vale **4,0**. Todos os integrantes serão questionados sobre o desenvolvimento.

## Decisões confirmadas pelo grupo

No modo solo, uma pessoa joga a partida inteira com um único placar. Cada acerto soma 5 pontos e cada erro desconta 1. Cada rodada intermediária é salva automaticamente, após um acerto ou erro. A escolha **Salvar o resultado final?** aparece quando todos os pares são encontrados. Se escolher **Não**, o jogo descarta o salvamento automático dessa partida e ela deixa de aparecer na recarga. O menu permite escolher entre as partidas salvas. Sair no meio de uma rodada descarta as jogadas feitas desde o último salvamento. Uma partida que nunca foi salva deve ser iniciada novamente.

A versão de testes também oferece o modo **Contra o computador**, com uma pessoa e um adversário controlado pelo jogo. Os dois lados alternam jogadas e têm placares próprios. As duas posições são gravadas antes de o par aparecer. Se sair antes de confirmar, a recarga mantém a vez, o par e o placar anterior à confirmação. O último par abre a opção de gravar o resultado final.

Na tela final, o jogo exibe o resultado da última jogada e espera a escolha **Salvar** ou **Não salvar** antes de voltar ao menu ou sair.

Na escolha do tamanho, exibir as opções **1 — 18 cartas**, **2 — 20 cartas** e **3 — 22 cartas**. O `default` do menu informa que a opção não existe.

Formatos confirmados da matriz (linhas × colunas): **18 cartas em 6 × 3** e **20 cartas em 5 × 4**.

## Perguntas que afetam a implementação

Registrar as respostas do trio ou dos professores antes de implementar a parte correspondente.

- Qual será o formato da matriz para 22 cartas?
