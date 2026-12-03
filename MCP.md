# Conectar uma IA aos documentos do jogo

O servidor local oferece a ferramenta de leitura `ler_contexto_projeto`. A cada chamada ela devolve o conteúdo atual de `AGENTS.md`, do enunciado original, dos requisitos, do roadmap e do guia de lógica comentada, com o nome de cada arquivo. Ao atualizar uma regra nos documentos, a próxima consulta já recebe a mudança.

## Configuração no Windows

No aplicativo de IA que aceita servidores MCP locais, cadastre um servidor com o nome `jogo-da-memoria` e transporte `stdio`. Use o executável e o argumento do exemplo abaixo. Em clientes com configuração JSON no formato `mcpServers`, acrescente esta entrada à configuração existente.

```json
{
  "mcpServers": {
    "jogo-da-memoria": {
      "command": "C:/Program Files/nodejs/node.exe",
      "args": ["C:/caminho/Algoritimos2CCH/mcp-projeto.mjs"]
    }
  }
}
```

O cliente inicia o processo. O servidor usa apenas módulos incluídos no Node.js e a revisão MCP `2025-11-25`. Substitua o caminho em `args` pelo caminho local do arquivo e ajuste o caminho do Node.js em `command` conforme a instalação na sua máquina.

## Conferir a conexão

Peça à IA: **“Consulte a ferramenta ler_contexto_projeto e diga quantas pessoas participam de uma partida, indicando o arquivo em que encontrou a regra.”** A resposta deve refletir o conteúdo atual de `01-requisitos.md`. Se o aplicativo só conseguir ler arquivos, abra [AGENTS.md](AGENTS.md) e os quatro documentos indicados nele.

O transporte e a descoberta da ferramenta seguem a [especificação de stdio](https://modelcontextprotocol.io/specification/2025-11-25/basic/transports) e a [especificação de ferramentas](https://modelcontextprotocol.io/specification/2025-11-25/server/tools).
