#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <unordered_map>
#include <unordered_set>
#include <queue>
#include <algorithm>
#include <iomanip>

using namespace std;

// Estrutura para representar o Grafo
class Graph
{
private:
    // Lista de adjacência: IP -> lista de IPs vizinhos
    unordered_map<string, unordered_set<string>> adj;
    // Para calcular grau de entrada rapidamente
    unordered_map<string, int> inDegree;
    string logFileName;

public:
    Graph(string filename) : logFileName(filename) {}

    bool loadFromLog()
    {
        ifstream file(logFileName);
        if (!file.is_open())
        {
            return false;
        }

        string line, header;
        // Pular cabeçalho
        if (!getline(file, header))
            return false;

        int verticesCount = 0;
        int edgesCount = 0;

        while (getline(file, line))
        {
            if (line.empty())
                continue;

            stringstream ss(line);
            string item;
            vector<string> fields;
            while (getline(ss, item, ','))
            { // Changed delimiter to > to handle commas in fields
                fields.push_back(item);
            }

            // prb_id,probe_src,dst_addr,hop,hop_from,hop_to,rtt
            if (fields.size() < 6)
                continue;

            string from = fields[4];
            string to = fields[5];

            // Sanitização
            if (from.empty() || to.empty() || to == "*" || from == "*")
                continue;

            // Adicionar vértices se não existirem
            if (adj.find(from) == adj.end())
            {
                adj[from] = unordered_set<string>();
                if (inDegree.find(from) == inDegree.end())
                    inDegree[from] = 0;
            }
            if (adj.find(to) == adj.end())
            {
                adj[to] = unordered_set<string>();
                if (inDegree.find(to) == inDegree.end())
                    inDegree[to] = 0;
            }

            // Adicionar aresta (evitando duplicatas pelo unordered_set)
            if (adj[from].find(to) == adj[from].end())
            {
                adj[from].insert(to);
                inDegree[to]++;
                edgesCount++;
            }
        }

        file.close();
        cout << "Grafo de roteamento inicializado!" << endl;
        cout << "Vértices únicos (IPs): " << adj.size() << " | Arestas: " << edgesCount << endl;
        return true;
    }

    // Substitua a função generateDot (por volta da linha 97) por esta:
    void generateDot(string filename, string title = "Grafo de Roteamento", const vector<string> &highlightPath = {})
    {
        ofstream out(filename);
        if (!out)
            return;

        out << "digraph G {\n";
        out << "    label=\"" << title << "\";\n";
        out << "    labelloc=\"t\";\n";

        for (auto const &[u, neighbors] : adj)
        {
            for (auto const &v : neighbors)
            { // CORREÇÃO: Apenas 'v', pois não há 'weight'
                bool highlight = false;
                for (size_t i = 0; i + 1 < highlightPath.size(); ++i)
                {
                    if (highlightPath[i] == u && highlightPath[i + 1] == v)
                    {
                        highlight = true;
                        break;
                    }
                }
                out << "    \"" << u << "\" -> \"" << v << "\" [label=\"1\""; // Usando '1' como peso padrão
                if (highlight)
                    out << ", color=red, penwidth=2.0";
                out << "];\n";
            }
        }
        out << "}\n";
        out.close();
    }

    vector<string> findShortestPath(string start, string end)
    {
        if (adj.find(start) == adj.end() || adj.find(end) == adj.end())
        {
            return {};
        }

        queue<string> q;
        unordered_map<string, string> parent;
        unordered_set<string> visited;

        q.push(start);
        visited.insert(start);
        bool found = false;

        while (!q.empty())
        {
            string curr = q.front();
            q.pop();

            if (curr == end)
            {
                found = true;
                break;
            }

            for (const string &neighbor : adj[curr])
            {
                if (visited.find(neighbor) == visited.end())
                {
                    visited.insert(neighbor);
                    parent[neighbor] = curr;
                    q.push(neighbor);
                }
            }
        }

        if (!found)
            return {};

        vector<string> path;
        for (string curr = end; curr != start; curr = parent[curr])
        {
            path.push_back(curr);
        }
        path.push_back(start);
        reverse(path.begin(), path.end());
        return path;
    }

    int getBfsMaxDist(string start)
    {
        queue<pair<string, int>> q;
        unordered_set<string> visited;
        q.push({start, 0});
        visited.insert(start);
        int maxD = 0;

        while (!q.empty())
        {
            auto [curr, d] = q.front();
            q.pop();
            maxD = max(maxD, d);

            for (const string &neighbor : adj[curr])
            {
                if (visited.find(neighbor) == visited.end())
                {
                    visited.insert(neighbor);
                    q.push({neighbor, d + 1});
                }
            }
        }
        return maxD;
    }

    int calculateDiameter()
    {
        int diameter = 0;
        for (auto const &[u, _] : adj)
        {
            diameter = max(diameter, getBfsMaxDist(u));
        }
        return diameter;
    }

    void identifyCriticalRouters()
    {
        vector<pair<string, int>> routers(inDegree.begin(), inDegree.end());
        sort(routers.begin(), routers.end(), [](const pair<string, int> &a, const pair<string, int> &b)
             { return a.second > b.second; });

        cout << "\nTop 5 Roteadores Críticos (Maior Grau de Entrada):" << endl;
        for (int i = 0; i < min(5, (int)routers.size()); ++i)
        {
            cout << i + 1 << ". IP: " << routers[i].first << " | Grau de Entrada: " << routers[i].second << endl;
        }
    }

    const string &getLogFileName() const { return logFileName; }
};

void showExportMenu(string dotFile, string baseName)
{
    cout << "\nSelecione o formato de saída do Graphviz:" << endl;
    cout << "1. Tela (Tenta abrir visualizador)" << endl;
    cout << "2. Imagem (PNG)" << endl;
    cout << "3. Documento (PDF)" << endl;
    cout << "Opção: ";
    int opt;
    cin >> opt;

    string cmd;
    string output;
    switch (opt)
    {
    case 1:
        // No Linux geralmente usamos \'display\' ou \'xdg-open\' após gerar uma imagem temporária
        cmd = "dot -Tpng " + dotFile + " -o /tmp/graph_temp.png && xdg-open /tmp/graph_temp.png";
        system(cmd.c_str());
        break;
    case 2:
        output = baseName + ".png";
        cmd = "dot -Tpng " + dotFile + " -o " + output;
        if (system(cmd.c_str()) == 0)
            cout << "Arquivo " << output << " gerado com sucesso" << endl;
        break;
    case 3:
        output = baseName + ".pdf";
        cmd = "dot -Tpdf " + dotFile + " -o " + output;
        if (system(cmd.c_str()) == 0)
            cout << "Arquivo " << output << " gerado com sucesso" << endl;
        break;
    default:
        cout << "Opção inválida." << endl;
    }
}

int main(int argc, char *argv[])
{
    if (argc < 2)
    {
        cerr << "Erro: Caminho do arquivo de log não fornecido." << endl;
        cerr << "Uso: " << argv[0] << " <arquivo.log>" << endl;
        return 1;
    }

    string logPath = argv[1];
    Graph g(logPath);

    if (!g.loadFromLog())
    {
        cerr << "Erro: Não foi possível abrir o arquivo " << logPath << endl;
        return 1;
    }

    int choice;
    do
    {
        cout << "\n================================================" << endl;
        cout << "1. Exibir Grafo Completo" << endl;
        cout << "2. Encontrar Menor Caminho" << endl;
        cout << "3. Calcular o Diâmetro do Grafo" << endl;
        cout << "4. Identificar Roteadores Críticos" << endl;
        cout << "0. Sair" << endl;
        cout << "================================================" << endl;
        cout << "Escolha uma opção: ";
        cin >> choice;

        if (choice == 1)
        {
            g.generateDot("temp_graph.dot");
            showExportMenu("temp_graph.dot", logPath);
        }
        else if (choice == 2)
        {
            string src, dst;
            cout << "Digite o IP de Origem: ";
            cin >> src;
            cout << "Digite o IP de Destino: ";
            cin >> dst;

            vector<string> path = g.findShortestPath(src, dst);
            if (path.empty())
            {
                cout << "\nNenhuma conectividade entre os nós." << endl;
            }
            else
            {
                cout << "\nCaminho encontrado (" << path.size() - 1 << " saltos):" << endl;
                for (size_t i = 0; i < path.size(); ++i)
                {
                    cout << path[i] << (i == path.size() - 1 ? "" : " -> ");
                }
                cout << endl;

                g.generateDot("temp_path.dot", logPath + "_path", path);
                showExportMenu("temp_path.dot", logPath + "_path");
            }
        }
        else if (choice == 3)
        {
            cout << "\nCalculando diâmetro (isso pode levar um tempo em grafos grandes)..." << endl;
            int d = g.calculateDiameter();
            cout << "Diâmetro do grafo: " << d << endl;
        }
        else if (choice == 4)
        {
            g.identifyCriticalRouters();
        }

    } while (choice != 0);

    return 0;
}
