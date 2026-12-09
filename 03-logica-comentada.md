# Como documentar a lógica no código C

Os trechos abaixo são exemplos de como comentar o futuro código. Os nomes dos campos e das variáveis são ilustrativos. Ao implementar, usar os nomes reais e explicar cada trecho junto de onde ele aparece.

## Escolha do tamanho do tabuleiro

Neste exemplo de função em C, `opcao` é o número escolhido no menu. O `switch` devolve a quantidade de cartas correspondente. O valor zero sinaliza que o programa deve permanecer na escolha do tamanho.

```c
// O menu exibe 1 para 18 cartas, 2 para 20 e 3 para 22.
int quantidade_da_opcao(int opcao) {
    switch (opcao) {
        case 1: return 18;
        case 2: return 20;
        case 3: return 22;
        default:
            printf("Essa opção não existe.\n");
            return 0;
    }
}
```

A quantidade vem do caso escolhido. Se a função devolver zero, o programa exibe as três opções novamente. Após uma escolha válida, usa o valor devolvido para montar o tabuleiro.

## Registro do jogador

`Partida` guarda os registros `jogador` e `computador`, ambos do tipo `Pessoa`. A função `resolver` recebe um ponteiro para a partida e outro para o registro de quem fez a jogada. No modo solo, o registro usado é sempre `jogador`.

## Da posição escolhida ao resultado do turno

A posição responde **onde** a carta está. O identificador do par responde **qual face** ela tem. Duas posições diferentes podem conter o mesmo identificador. É isso que o `if` precisa comparar depois de validar as duas escolhas.

```c
// As duas posições já foram validadas e são diferentes.
// Este if compara os identificadores para saber se as cartas formam um par.
if (matriz[linha1][coluna1].id_par == matriz[linha2][coluna2].id_par) {
    // Marcar as duas posições impede que esse par seja escolhido outra vez.
    matriz[linha1][coluna1].encontrada = 1;
    matriz[linha2][coluna2].encontrada = 1;

    // Somar os pontos de um acerto uma única vez pelo par encontrado.
    quem->pontos += 5;
} else {
    // Aplicar a penalidade de 1 ponto ao jogador e, após mostrar as faces,
    // voltar a ocultar as duas cartas para a próxima jogada.
}
```

O ramo de erro descreve o comportamento a implementar. O desconto por erro é de 1 ponto. O que fazer quando o saldo já é zero depende da confirmação do grupo.

Ao resolver o par, zerar as duas escolhas. Se ainda houver pares, salvar automaticamente com o placar atualizado. O último par leva à pontuação final. Se o jogador escolher **Não salvar**, a função `descartar_salvamento` remove o arquivo binário dessa partida e sua cópia de reserva, quando existir.

No modo contra o computador, cada carta revelada é registrada em `memoria[posicao - 1]`. O valor zero indica uma carta desconhecida. A escolha de pares aproveita essas posições ou sorteia cartas ainda disponíveis. A função `resolver` atualiza o placar e marca de quem é a próxima vez. O jogo grava após cada confirmação enquanto houver pares.

A função `entrada` recebe o maior número permitido naquele menu ou tabuleiro. Ela lê uma linha com `fgets` e confere o valor antes de convertê-lo em `int`. Na vez do computador, as duas cartas ficam visíveis enquanto a função espera a confirmação com Enter.

## O que explicar em cada parte

| Trecho do fonte | Pergunta que o comentário deve responder |
|---|---|
| Registro da carta | Que campo identifica o par? Que campo registra se a carta saiu do jogo? Como a tela distingue uma face temporariamente revelada de um par já encontrado? |
| Função e ponteiros | O que a função recebe, o que devolve e quais dados da partida ela altera por meio dos ponteiros? |
| Validação e alocação | Como a quantidade define o tamanho da matriz? Em que ponto a memória passa a existir? O que a função faz se uma alocação falhar? |
| Formação e embaralhamento | Como surgem exatamente duas cartas de cada par? Por que trocar duas posições preserva essa quantidade? |
| Escolha de uma carta | Qual condição protege os limites da matriz? Qual impede selecionar uma posição já retirada ou repetir a primeira carta? |
| Comparação e placar | O que o `if` compara? O que muda no acerto, o que muda no erro e em que momento as cartas deixam de estar visíveis? |
| Fim da partida | Como a função distingue um acerto intermediário do último par? De que registro vem a pontuação final do jogador? |
| Arquivo binário | Quais valores são gravados, em que ordem são lidos e como a leitura reconstrói a matriz? |
| Navegação e Allegro 5 | Que ação leva a cada tela? Como a escolha na janela chega à função do jogo? Como voltar ou sair com uma carta já revelada? |
| Liberação de recursos | Quem libera a matriz e quando isso acontece ao jogar de novo, voltar ao menu ou sair? Onde são fechados o arquivo e os recursos da interface? |

## Exemplo de comentário para a gravação

```c
// Guardar o identificador desta posição permite reconstruir a mesma face ao carregar.
if (fwrite(&matriz[linha][coluna].id_par,
           sizeof matriz[linha][coluna].id_par, 1, arquivo) != 1) {
    // A escrita deste campo falhou. A função deve tratar a falha de salvamento.
}
```

O exemplo mostra um único campo. O arquivo completo também precisa guardar o estado das cartas, o placar e os pares encontrados. Cada partida usa um arquivo numerado. Um ponteiro contém um endereço da execução atual. Para recuperar o tabuleiro depois de fechar o programa, gravar os valores das cartas e alocar memória novamente na leitura.

No arquivo binário, `VSPC` indica a vez do jogador, e `VCPU` indica a vez do computador. Quando um par está pendente, a gravação inclui as duas posições ao final do arquivo. A recarga usa essas mesmas posições e espera a confirmação para atualizar o placar. O computador escolhe cartas apenas quando começa sua vez sem um par gravado.

O menu de recarga lê os números em `partidas.txt` com `fgets`. O conteúdo da partida continua no arquivo binário. Para atualizar esse arquivo, o jogo grava uma cópia temporária, fecha o arquivo e usa `rename` para colocá-lo no lugar. Se o sistema exigir que o destino esteja livre, a versão anterior fica em um arquivo de reserva até a troca terminar. O número de uma partida nova só entra no índice depois que o arquivo binário está no lugar.

## Revisão final pelo trio

Escolham uma jogada concreta e acompanhem o que muda na matriz, no placar e na tela. Depois localizem os mesmos dados na gravação e na leitura. Se um comentário disser apenas “chama a função” ou “faz um laço”, expliquem o que aquela chamada altera ou quais posições o laço percorre e com qual finalidade.
