UNIVERSIDADE TECNOLÓGICA FEDERAL DO PARANÁ - CAMPUS DOIS VIZINHOS  
ENGENHARIA DE SOFTWARE  
ALGORITMOS II  
TRABALHO PRÁTICO  
PROF. TERUO M. MARUYAMA  
PROF. EVANDRO M. KUSZERA  
PROF. RODRIGO T. PAGNO

# 1 TRABALHO PRÁTICO - JOGO DA MEMÓRIA

## 1.1 INTRODUÇÃO

Este trabalho tem como objetivo a criação de um programa em linguagem de programação C de um jogo da memória. Um jogo da memória é composto por um número par de cartas dispostas aleatoriamente em uma matriz. Cada par de cartas é considerado igual contendo a mesma imagem, texto, conceito ou ideia na face delas. No verso, todas as cartas possuem o mesmo símbolo ou imagem. No início do jogo, todas cartas estão viradas com face para baixo. Em cada turno, cada jogador(a) seleciona um par de cartas que são viradas para cima. Se o par de cartas for igual, a pontuação do(a) jogador(a) aumenta e as cartas são removidas do jogo. Caso contrário, as cartas são viradas para baixo e a pontuação do(a) jogador(a) diminui. O jogo é encerrado quando todos os pares corretos de cartas são encontrados.

## 1.2 REQUISITOS DO PROGRAMA

- O programa deve seguir as regras anteriores;
- Deve utilizar ao menos uma matriz para representar a disposição das cartas que serão exibidas para o jogador (o espaço de busca do jogo da memória);
- A matriz ou as matrizes anteriores devem ser alocadas dinamicamente;
- O programa deve apresentar um menu inicial com as seguintes opções:
  - Novo Jogo: para iniciar um novo jogo;
  - Carregar jogo: carrega o último jogo salvo no arquivo binário. Caso não exista um jogo salvo, essa opção não deve ser exibida;
  - Sair: encerra o jogo;
- Antes de iniciar um novo jogo:
  - O usuário poderá definir a quantidade de cartas do jogo. Ela deve ser um número par de 18 à 22 cartas;
  - As cartas serão posicionadas aleatoriamente na tela;
  - A pontuação começará com zero pontos;
- Caso o jogo seja carregado, os dados do arquivo binário no qual o jogo foi salvo devem ser reutilizados. Esses dados são responsáveis por definir a pontuação, posição das cartas, quais cartas foram encontradas e quais cartas ainda estão ocultas;
- O programa deve permitir que o(a) jogador(a) saia em qualquer momento do jogo;
- O programa deve permitir que durante o jogo, seja possível retornar ao menu inicial;
- Durante o jogo, o programa deve exibir a matriz do jogo da memória e a pontuação do(a) jogador(a);
- Ao finalizar o jogo, o programa deve apresentar:
  - A pontuação final;
  - Uma opção para jogar novamente;
  - Uma opção para retornar ao menu inicial;
  - Uma opção para sair;

## 1.3 DESENVOLVIMENTO DO PROGRAMA

- O programa deve ser desenvolvido em linguagem C, utilizando conceitos como funções, ponteiros, alocação dinâmica de memória, registros e arquivos;
- O programa deve ser desenvolvido em trios da mesma turma;

## 1.4 BÔNUS COM INTERFACE GRÁFICA

- Caso não atinja a nota máxima, é possível obter até 3,0 pontos adicionais no trabalho prático ao desenvolver uma interface gráfica sem bugs para o jogo com a biblioteca allegro 5;
- Na seção Tutorial, Software e links do Moodle, estão disponíveis:
  - O tutorial para instalação da biblioteca Allegro 5;
  - Um exemplo de código utilizando a biblioteca Allegro 5;

## 1.5 ENTREGA

- O código fonte do programa deve ser entregue devidamente comentado e organizado, com uma explicação clara de cada parte do código;
- A entrega será realizada em dia e horário agendado no planejamento da disciplina.

## 1.6 APRESENTAÇÃO E AVALIAÇÃO

- A apresentação será realizada em dia e horário agendado no planejamento da disciplina;
- Todos os alunos do grupo serão arguidos sobre o desenvolvimento do programa;
- A nota será individual, conforme desempenho na apresentação do programa. Os pesos são:
  - Programa: 6,0
  - Apresentação: 4,0

## 1.7 CONSIDERAÇÕES FINAIS

Além desse trabalho ter como objetivo desenvolver habilidades de programação em C, ele também promove o desenvolvimento da cooperação, da lógica de programação, de conceitos de organização, manipulação e armazenamento de dados. Qualquer dúvida ou problema encontrado durante o desenvolvimento do trabalho deve ser discutido com o professor responsável para orientação adicional.
