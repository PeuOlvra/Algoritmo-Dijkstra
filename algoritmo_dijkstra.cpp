#include <iostream>
#include <string>
#include <queue>
#include <vector>
#include <fstream>
#include <sstream>
#include <map>
#include <algorithm>
#include <limits>
using namespace std;

using Grafo = map <string, map<string, int>>;
using No = pair <int, string>;

//Processo para ler o arquivo
Grafo LerGrafo (const string& ArquivoGrafo) 
{
  Grafo grafo;
  ifstream arquivo(ArquivoGrafo);
  if (!arquivo.is_open()) 
  {
    cerr << "Erro ao abrir o arquivo";
    return grafo;
  }
  string linha;
  while (getline(arquivo, linha)) 
  {
    stringstream ss(linha);
    string origem, destino;
    int valor;
    if (ss >> origem >> destino >> valor) 
    {
      grafo[origem][destino] = valor;
      grafo[destino][origem] = valor;
    }
  }
  arquivo.close();
  return grafo;
}

// Algoritmo Dijkstra
pair <map<string, int>, map <string, string>>
dijkstra (const Grafo& grafo, const string& origem) 
{
  map <string, int> distancia;
  map <string, string> caminho;
  priority_queue <No, vector<No>, greater<No>> prioridade;
  for (const auto& par : grafo) 
  {
    distancia[par.first] = numeric_limits <int> ::max();
  }
  distancia[origem] = 0;
  prioridade.push({0, origem});
  while (!prioridade.empty()) 
  {
    int valor_atual = prioridade.top().first;
    string no_atual = prioridade.top().second;
    prioridade.pop();
    if (valor_atual > distancia[no_atual]) 
    {
      continue;
    }
    for (const auto& par : grafo.at(no_atual)) 
    {
      string proxNo = par.first;
      int valor_aresta = par.second;
      int nova_distancia = valor_atual + valor_aresta;
      if (nova_distancia < distancia[proxNo]) 
      {
        distancia[proxNo] = nova_distancia;
        caminho[proxNo] = no_atual;
        prioridade.push({nova_distancia, proxNo});
      }
    }
  }
  return {distancia, caminho};
}
vector <string> Caminho(const map<string, string>& caminho, const string& origem, const string& destino) 
{
  vector <string> caminho_final;
  string no_atual = destino;
  while (no_atual != origem) 
  {
    if (caminho.find(no_atual) == caminho.end()) 
    {
      return {};
    }
    caminho_final.push_back(no_atual);
    no_atual = caminho.at(no_atual);
  }
  caminho_final.push_back(origem);
  reverse(caminho_final.begin(), caminho_final.end());
  return caminho_final;
}
int main() 
{
  Grafo grafo = LerGrafo("grafo.txt");
  if (grafo.empty()) 
  {
    return 1;
  }
  string origem, destino;
  cout << "Digite o ponto de origem: ";
  cin >> origem;
  cout << "Digite o ponto de destino: ";
  cin >> destino;
  if (grafo.find(origem) == grafo.end() || grafo.find(destino) == grafo.end()) 
  {
    cout << "Origem ou destino nao encontrados no grafo.";
    return 1;
  }
  auto [distancia, caminho] = dijkstra (grafo, origem);
  vector<string> caminho_encontrado = Caminho(caminho, origem, destino);
  if (!caminho_encontrado.empty()) 
  {
    int valor_total = distancia[destino];
    cout << "\nMelhor caminho de " << origem << " para " << destino << ": ";
    for (size_t i = 0; i < caminho_encontrado.size(); ++i) 
    {
      cout << caminho_encontrado[i];
      if (i < caminho_encontrado.size() - 1) 
      {
        cout << " - ";
      }
    }
    cout << "\nValor total: " << valor_total;
  } 
  else 
  {
    cout << "\nNao foi possivel encontrar um caminho de " << origem << " para " << destino << "." << endl;
  }
  cout << "\n\n";
  return 0;
}
