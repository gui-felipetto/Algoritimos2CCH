import { readFile } from 'node:fs/promises';
import { createInterface } from 'node:readline';

const documentos = [
  'AGENTS.md', '00-enunciado-original.md', '01-requisitos.md', '02-roadmap.md', '03-logica-comentada.md'
];
const ferramenta = {
  name: 'ler_contexto_projeto',
  description: 'Lê as orientações do grupo, o enunciado original, requisitos, decisões, roadmap e exemplos de lógica comentada do jogo da memória.',
  inputSchema: { type: 'object', properties: {}, additionalProperties: false },
  annotations: { readOnlyHint: true, openWorldHint: false }
};

async function lerContexto() {
  const content = [];
  for (const nome of documentos) {
    try {
      const texto = await readFile(new URL(nome, import.meta.url), 'utf8');
      content.push({ type: 'text', text: nome + '\n\n' + texto });
    } catch {
      return { isError: true, content: [{ type: 'text', text: 'Falha ao ler o arquivo do projeto: ' + nome }] };
    }
  }
  return { content };
}

function responder(id, resposta) {
  process.stdout.write(JSON.stringify({ jsonrpc: '2.0', id, ...resposta }) + '\n');
}

function erro(id, code, message) {
  responder(id, { error: { code, message } });
}

// Cada linha contém uma mensagem MCP. A saída fica reservada às respostas do protocolo.
const entrada = createInterface({ input: process.stdin, crlfDelay: Infinity });
for await (const linha of entrada) {
  let pedido;
  try {
    pedido = JSON.parse(linha);
  } catch {
    erro(null, -32700, 'JSON inválido.');
    continue;
  }
  if (pedido?.jsonrpc !== '2.0' || typeof pedido.method !== 'string') {
    erro(null, -32600, 'Requisição inválida.');
    continue;
  }
  if (!Object.hasOwn(pedido, 'id')) continue; // Notificações não recebem resposta.
  const { id, method, params } = pedido;
  switch (method) {
    case 'initialize':
      responder(id, { result: {
        protocolVersion: '2025-11-25',
        capabilities: { tools: {} },
        serverInfo: { name: 'jogo-da-memoria-alg2', version: '1.0.0' },
        instructions: 'Consulte ler_contexto_projeto antes de trabalhar no jogo.'
      } });
      break;
    case 'ping':
      responder(id, { result: {} });
      break;
    case 'tools/list':
      responder(id, { result: { tools: [ferramenta] } });
      break;
    case 'tools/call': {
      const argumentos = params?.arguments === undefined ? {} : params.arguments;
      if (params?.name !== ferramenta.name || !argumentos || typeof argumentos !== 'object' ||
          Array.isArray(argumentos) || Object.keys(argumentos).length > 0) {
        erro(id, -32602, 'Use ler_contexto_projeto sem argumentos.');
        break;
      }
      responder(id, { result: await lerContexto() });
      break;
    }
    default:
      erro(id, -32601, 'Método desconhecido.');
  }
}
