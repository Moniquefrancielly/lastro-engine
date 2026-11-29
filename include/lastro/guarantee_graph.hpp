#pragma once

#include "lastro/common.hpp"

namespace ronin {

// 6. CADEIA RECURSIVA & DETECÇÃO DE CARROSSEL DE GARANTIAS (ZERO-COPY DFS)
class CadeiaGarantiasEngine {
private:
    std::map<std::string, std::set<std::string>> arestas;

    bool podeAlcancar(const std::string& atual, const std::string& alvo, std::set<std::string>& visitados) const {
        if (atual == alvo) return true;
        if (!visitados.insert(atual).second) return false;

        const auto it = arestas.find(atual);
        if (it != arestas.end()) {
            for (const auto& vizinho : it->second) {
                if (podeAlcancar(vizinho, alvo, visitados)) return true;
            }
        }
        return false;
    }

public:
    void registrarRelacao(const std::string& origem, const std::string& destino) {
        arestas[origem].insert(destino);
    }

    void limparRelacoes() { arestas.clear(); }

    // Verifica se adicionar (origem -> destino) fecha ciclo sem clonar o grafo inteiro
    bool criariaCiclo(const std::string& origem, const std::string& destino) const {
        if (origem == destino) return true;
        std::set<std::string> visitados;
        return podeAlcancar(destino, origem, visitados);
    }
};

} // namespace ronin
