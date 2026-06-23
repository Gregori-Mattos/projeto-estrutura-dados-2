# Analisador de Rotas de Rede com Grafos (GraphRoute)

Este projeto foi desenvolvido como trabalho final para a disciplina de **Estrutura de Dados II** do curso de Ciência da Computação. A aplicação modela a topologia de uma rede de computadores a partir de logs de `traceroute`, utilizando a teoria dos grafos para realizar análises de conectividade e desempenho.

## Funcionalidades

- **Carga Dinâmica**: Leitura de arquivos `.log` (CSV) para construção de um grafo direcionado em memória.
- **Visualização**: Geração de arquivos `.dot` e exportação para formatos de imagem (PNG) ou documento (PDF) via Graphviz.
- **Menor Caminho**: Cálculo da rota com o menor número de saltos entre dois IPs usando o algoritmo de Busca em Largura (BFS).
- **Análise de Diâmetro**: Cálculo da maior distância possível entre dois nós conectados no grafo.
- **Roteadores Críticos**: Identificação dos 5 nós com maior grau de entrada (in-degree), representando os principais hubs da rede.

## Tecnologias Utilizadas

- **Linguagem**: C++
- **Estruturas de Dados**: Lista de Adjacência (`unordered_map`), Filas (`queue`), Conjuntos (`unordered_set`).
- **Visualização**: Graphviz (ferramenta externa para renderização de grafos).

## Pré-requisitos

Para rodar o projeto em um ambiente Linux (Ubuntu), instale as dependências necessárias:

```bash
sudo apt-get update
sudo apt-get install -y g++ graphviz
```

## Como Compilar e Executar

1. **Compilação**:
   No terminal, dentro da pasta do projeto, execute:
   ```bash
   g++ graphroute.cpp -o graphroute
   ```

2. **Execução**:
   ```bash
   ./graphroute input_1.log
   ```

## Estrutura do Arquivo de Log

O programa espera um arquivo CSV com o seguinte cabeçalho:
`prb_id,probe_src,dst_addr,hop,hop_from,hop_to,rtt`

Linhas com saltos inválidos (`*`) ou campos vazios são automaticamente ignoradas durante a sanitização dos dados.

## Algoritmos Implementados

- **Busca em Largura (BFS)**: Utilizada para garantir o menor número de saltos no cálculo de rotas e para o cálculo do diâmetro.
- **Lista de Adjacência**: Escolhida pela eficiência de memória e tempo em grafos esparsos (como são as redes de internet).

---
**Desenvolvido para fins acadêmicos.**
