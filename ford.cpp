
#include <bits/stdc++.h> // biblioteca c++
using namespace std;


typedef vector<vector<pair<int, double>>> LP;           


void leituraGrafo(LP &G, int m) {
    int a, b;
    double c;

    while (m--) {
        cin >> a >> b >> c;

        if (!cin || a < 0 || a >= (int)G.size() ||
            b < 0 || b >= (int)G.size()) {
            cout << "Aresta invalida." << endl;
            exit(1);
        }

        G[a].push_back(make_pair(b, c));

        
    }
}

void escritaGrafo(LP &G) {
    int n = G.size();

    cout << "Lista de Adjacencia:" << endl;

    for (int u = 0; u < n; u++) {
        cout << u << ": ";

        for (auto v : G[u]) {
            cout << "[(" << u << "," << v.first
                 << ") w: " << v.second << "] ";
        }

        cout << endl;
    }
}

void bellmanFord(LP &G, int origem) {
    int n = G.size();
    const double INF = 1e15;

    vector<double> dist(n, INF);

   
    dist[origem] = 0;

    
    for (int i = 1; i < n; i++) {
        for (int u = 0; u < n; u++) {
            for (auto v : G[u]) {

                
                if (dist[u] != INF &&
                    dist[u] + v.second < dist[v.first]) {

                    dist[v.first] = dist[u] + v.second;
                }
            }
        }
    }

    // Verifica se existe ciclo negativo
    for (int u = 0; u < n; u++) {
        for (auto v : G[u]) {

            if (dist[u] != INF &&
                dist[u] + v.second < dist[v.first]) {

                cout << "Existe ciclo negativo alcancavel a partir da origem." << endl;
                return;
            }
        }
    }

    // Mostra os menores custos
    cout << "Menores custos a partir do vertice "
         << origem << ":" << endl;

    for (int u = 0; u < n; u++) {
        if (dist[u] == INF) {
            cout << "Vertice " << u
                 << ": sem caminho" << endl;
        } else {
            cout << "Vertice " << u
                 << ": " << dist[u] << endl;
        }
    }
}

int main() {
    int n, m;
    cin >> n >> m;

    if (n <= 0 || m < 0) {
        cout << "Entrada invalida." << endl;
        return 1;
    }

    LP Grafo;
    Grafo.assign(n, vector<pair<int, double>>());

    leituraGrafo(Grafo, m);
    escritaGrafo(Grafo);

    cout << "Total Vertices: " << n << endl;
    cout << "Total Arestas: " << m << endl;

    // Executa a partir do vertice 0
    bellmanFord(Grafo, 0);

    return 0;
}