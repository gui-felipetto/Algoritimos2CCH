# Jogo da memória · Algoritmos II · UTFPR Dois Vizinhos

Quem chega ao projeto deve começar pelo enunciado e pelos três guias abaixo. O objetivo é desenvolver em trio um jogo da memória em C e, depois da lógica, acrescentar as telas com Allegro 5. O servidor MCP é uma ferramenta de consulta à documentação do trio.

1. Leia o [enunciado original](00-enunciado-original.md), que contém as seções 1.1 a 1.7 enviadas pelos professores.
2. Leia os [requisitos e decisões confirmadas](01-requisitos.md) para conhecer as regras da partida, como preparar o tabuleiro, como pontuar e quando salvar.
3. Consulte o [roadmap](02-roadmap.md) para identificar a etapa de desenvolvimento e os testes correspondentes. As caixas de verificação registram o andamento.
4. Use o [guia de lógica comentada](03-logica-comentada.md) para explicar em português o que cada trecho de C faz no jogo. Os exemplos ilustram como comentar e trabalhar com os dados.

O enunciado dos professores orienta a implementação. Respeite as decisões já confirmadas pelo grupo. Se uma escolha que muda o comportamento do jogo continuar aberta, pergunte ao grupo antes de implementá-la. Se houver divergência entre os documentos, mostre os trechos ao grupo para esclarecimento.

Ao trabalhar no jogo, use os conceitos da disciplina: funções, ponteiros, registros, matriz dinâmica e arquivos binários. Ao explicar uma alteração, indique qual regra ela atende e como conferir seu efeito em uma partida.

Em um aplicativo com o servidor MCP conectado, chame `ler_contexto_projeto` para obter este guia, o enunciado original e os três documentos na versão que estiver no disco. Para configurar o servidor, consulte o [guia do MCP](MCP.md).

A lógica do jogo e a versão de terminal estão em [memoria_cod.c](memoria_cod.c). A interface gráfica está em [memoria_allegro.c](memoria_allegro.c) e usa as mesmas funções da partida. O [guia de testes](TESTAR.md) explica como executar e registra as decisões provisórias desta versão.
