#pragma once

#include "lastro/collateral.hpp"

namespace ronin {

// 5. ESTRUTURA DO BANCO E CARTEIRA MULTI-MOEDAS
class Banco {
private:
    std::string codigo;
    std::string nome;
    std::string controladorFinal;
    std::vector<std::shared_ptr<Lastro>> carteiraLastros;

public:
    Banco() = default;
    Banco(std::string cod, std::string n, std::string controlador)
        : codigo(std::move(cod)), nome(std::move(n)), controladorFinal(std::move(controlador)) {}

    const std::string& getCodigo() const { return codigo; }
    const std::string& getNome() const { return nome; }
    const std::string& getControlador() const { return controladorFinal; }

    void adicionarLastro(const std::shared_ptr<Lastro>& l) { carteiraLastros.push_back(l); }

    Centavos calcularTotalLastroDisponivel() const {
        return std::accumulate(carteiraLastros.begin(), carteiraLastros.end(), 0LL,
                               [](Centavos acc, const std::shared_ptr<Lastro>& l) { return acc + l->valorLivre(); });
    }

    Centavos reservarLastro(Centavos valor) {
        Centavos restante = valor;
        for (const auto& l : carteiraLastros) {
            if (restante <= 0) break;
            restante -= l->reservar(restante);
        }
        return restante;
    }
};

} // namespace ronin
