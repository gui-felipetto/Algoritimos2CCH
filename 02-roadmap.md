# Roadmap de desenvolvimento

Começar pelas [regras do trabalho](01-requisitos.md). Cada etapa tem uma verificação que o trio pode realizar antes de avançar. Manter os comentários junto da implementação desde o início e revisar a explicação completa ao final.

## 1. Representar a partida em C

- [ ] Descrever em um registro (`struct`) o que identifica o par de uma carta e o que permite saber se ela continua em jogo. Distinguir a identidade da carta de sua posição na matriz.
- [ ] Identificar os dados da partida que as funções precisam consultar ou alterar, incluindo dimensões, matriz e o registro do jogador com seu placar.
- [ ] Organizar o trabalho em funções para preparar a partida, resolver escolhas, salvar, carregar e liberar memória. Explicar em que chamadas o ponteiro permite alterar a partida original.
- [ ] **Conferir** com duas cartas do mesmo par em posições diferentes. O trio deve conseguir indicar onde estão as cartas, como reconhece o par e como sabe se cada uma ainda pode ser escolhida.

## 2. Criar e embaralhar a matriz dinâmica

- [ ] Mostrar as três opções e usar `switch (opcao)` para converter 1 em 18 cartas, 2 em 20 e 3 em 22. No `default`, avisar que a opção não existe.
- [ ] Após uma escolha válida, calcular quantos pares serão necessários dividindo por dois. Alocar 6 linhas e 3 colunas para 18 cartas e 5 linhas e 4 colunas para 20 cartas. Para 22 cartas, confirmar as dimensões antes de implementar esse tamanho.
- [ ] Alocar a matriz em tempo de execução e verificar se a alocação deu certo antes de acessar as posições. Se a alocação for feita por linhas e falhar no meio, liberar as linhas já obtidas.
- [ ] Formar duas cartas por par e embaralhar suas posições. Uma forma de fazer isso é percorrer as cartas da última para a segunda e trocar cada uma com uma posição sorteada entre o início e a posição atual.
- [ ] Iniciar com todas as cartas ocultas, o placar zerado. Preparar a liberação da matriz quando aquela partida deixar de ser usada.
- [ ] **Conferir** criando partidas com 18, 20 e 22 cartas. Contar, durante o teste, duas ocorrências de cada par e conferir que todas têm o mesmo verso na visão do jogador. Testar as opções 1, 2 e 3 e conferir seus respectivos tamanhos. Escolher 4 e conferir que o menu avisa que a opção não existe e permite escolher novamente.

## 3. Resolver uma jogada e detectar o fim

- [ ] Receber a primeira posição e validar os limites antes de acessar a matriz. Se a carta estiver disponível, revelar sua face. Aplicar a mesma validação à segunda posição, verificando também se é diferente da primeira.
- [ ] Mostrar a segunda face e comparar os identificadores das duas cartas. No acerto, somar 5 pontos ao placar de quem fez a jogada e marcar ambas como encontradas. No erro, aplicar a penalidade de 1 ponto ao mesmo jogador e ocultar ambas depois da visualização.
- [ ] Exibir a pontuação atualizada de quem jogou. Se ainda houver pares, salvar automaticamente. Ao encontrar o último par, mostrar o placar final e usar `switch` para tratar a escolha de gravar o resultado.
- [ ] **Conferir** um acerto, um erro e o último par. Partindo de zero, um acerto seguido de um erro deixa o placar em 4. Tentar selecionar duas vezes a mesma posição e tentar escolher uma carta já encontrada. Nenhuma dessas tentativas forma um novo par. Verificar também o erro quando a pontuação é zero, quando o grupo confirmar se o saldo pode ser negativo.

## 4. Gravar e escolher uma partida para recuperar

- [ ] Gravar automaticamente após cada jogada confirmada, inclusive entre a vez do jogador e a do computador. Gravar o resultado final se o jogador escolher **Sim** e descartar o salvamento dessa partida se escolher **Não**. Ao sair antes de confirmar um par, preservar o último arquivo salvo.
- [ ] Abrir o arquivo em modo binário de escrita (`"wb"`). Gravar o modo, de quem é a próxima jogada, as dimensões, os placares e a identidade e o estado de cada carta na ordem da matriz.
- [ ] Abrir em modo binário de leitura (`"rb"`), ler na mesma ordem, validar o tamanho e alocar uma nova matriz antes de preencher as posições. Carregar os valores gravados diretamente, preservando a ordem das cartas.
- [ ] Conferir o resultado da abertura, da escrita, da leitura e do fechamento. Se a leitura estiver incompleta, liberar a memória obtida para aquela tentativa antes de voltar ao menu.
- [ ] **Conferir** uma partida com um par encontrado e outro ainda oculto. Salvar duas partidas com tabuleiros distintos. Carregar cada uma pelo número e comparar o placar e as posições com o estado salvo.

## 5. Ligar menu, partida e encerramento

- [ ] No menu inicial, ligar **Novo Jogo** à escolha da quantidade, **Recarregar partida** à leitura do arquivo quando houver partida salva e **Sair** ao encerramento do programa.
- [ ] Tratar **Retornar ao menu** e **Sair** durante a partida, inclusive enquanto se aguarda a segunda carta ou enquanto o par está visível. Liberar os recursos da partida ao abandoná-la. A retomada usa o arquivo da última rodada salva.
- [ ] Exibir a pontuação final do jogador e ligar as três opções de encerramento. **Jogar novamente** inicia outra partida, com escolha da quantidade, placar zerado.
- [ ] **Conferir** o menu sem arquivo salvo e depois com uma partida salva. Testar as duas saídas durante uma jogada e cada uma das três opções após o último par.

## 6. Acrescentar as telas com Allegro 5

Usar o tutorial e o exemplo do Moodle como referência para instalar a biblioteca e abrir a janela. Reaproveitar as funções da partida. A interface encaminha a escolha do jogador para essas funções e desenha o estado resultante.

| Tela ou momento | O que desenhar e o que conferir |
|---|---|
| Menu inicial | Mostrar e acionar as opções da etapa 5. Conferir a presença de **Recarregar partida** nas duas situações previstas. |
| Antes do novo jogo | Exibir as opções 1 (18 cartas), 2 (20 cartas) e 3 (22 cartas). Conferir na tela as 6 linhas por 3 colunas para 18 cartas e as 5 linhas por 4 colunas para 20 cartas. Para 22 cartas, conferir o formato assim que for definido. |
| Partida | Desenhar os versos, as faces reveladas, as posições já retiradas e a pontuação do jogador. Converter a seleção na posição correta da matriz. Conferir as cartas nos cantos do tabuleiro e as ações de voltar e sair. |
| Encerramento | Mostrar os pontos finais do jogador e verificar o destino de cada uma das três opções finais. |

- [ ] **Conferir** o percurso completo na janela com cada tamanho. Carregar uma partida com progresso e observar se a matriz corresponde ao arquivo. Verificar que os eventos de saída continuam sendo tratados enquanto duas cartas estão visíveis e que os recursos gráficos são liberados ao encerrar.

## 7. Revisar a documentação e preparar a apresentação

- [ ] Percorrer o fonte desde o menu até o último par com o [guia de lógica comentada](03-logica-comentada.md). Conferir os comentários contra o comportamento real e registrar as decisões confirmadas.
- [ ] Fazer o caminho inverso para o arquivo binário. Cada integrante deve conseguir explicar de onde saiu cada valor salvo e em que ponto da leitura volta a ser usado.
- [ ] Ensaiar com uma partida que contenha um erro, um acerto e uma retomada. Cada integrante explica a comparação das cartas, a mudança do placar, o uso de ponteiros, a vida útil da matriz e a ligação entre a tela e as funções em C.
