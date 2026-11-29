#pragma once

#include "lastro/common.hpp"

namespace ronin {

// 7. MATRIZ DE EXPOSIÇÃO INTERBANCÁRIA (ANÁLISE BILATERAL 2D)
class MatrizExposicao {
public:
    static constexpr std::size_t N = 3;

private:
    std::array<std::string, N> codigos{{"BNC-01", "BNC-02", "BNC-03"}};
    std::array<std::array<Centavos, N>, N> valores{};

    std::size_t indiceDe(const std::string& codigo) const {
        for (std::size_t i = 0; i < N; ++i) {
            if (codigos[i] == codigo) return i;
        }
        return N;
    }

public:
    bool registrar(const std::string& origem, const std::string& destino, Centavos valor) {
        const std::size_t i = indiceDe(origem);
        const std::size_t j = indiceDe(destino);
        if (i == N || j == N || valor <= 0) return false;
        valores[i][j] += valor;
        return true;
    }

    Centavos totalEmitido(std::size_t i) const {
        return std::accumulate(valores[i].begin(), valores[i].end(), 0LL);
    }

    Centavos totalRecebido(std::size_t j) const {
        Centavos soma = 0;
        for (std::size_t i = 0; i < N; ++i) soma += valores[i][j];
        return soma;
    }

    void limpar() {
        for (auto& linha : valores) linha.fill(0);
    }

    void exibir() const {
        constexpr int COL_ROTULO = 16;
        constexpr int COL_VALOR = 18;

        std::cout << "\n" << cor::CYAN << cor::BOLD
                  << "____________________________________________________________________\n"
                  << "          MATRIZ DE EXPOSIÇÃO INTERBANCÁRIA (BILATERAL B2B)         \n"
                  << "____________________________________________________________________\n"
                  << cor::RESET;

        std::cout << std::left << std::setw(COL_ROTULO) << "DE \\ PARA" << std::right;
        for (std::size_t j = 0; j < N; ++j) std::cout << std::setw(COL_VALOR) << codigos[j];
        std::cout << std::setw(COL_VALOR) << "TOTAL EMITIDO" << "\n";

        for (std::size_t i = 0; i < N; ++i) {
            std::cout << std::left << std::setw(COL_ROTULO) << codigos[i] << std::right;
            for (std::size_t j = 0; j < N; ++j) {
                const std::string celula = (valores[i][j] == 0) ? "-" : formatarMoeda(valores[i][j]);
                std::cout << std::setw(COL_VALOR) << celula;
            }
            std::cout << std::setw(COL_VALOR) << formatarMoeda(totalEmitido(i)) << "\n";
        }

        std::cout << std::left << std::setw(COL_ROTULO) << "TOTAL RECEBIDO" << std::right;
        for (std::size_t j = 0; j < N; ++j) std::cout << std::setw(COL_VALOR) << formatarMoeda(totalRecebido(j));
        std::cout << "\n" << cor::CYAN << cor::BOLD
                  << "____________________________________________________________________\n"
                  << cor::RESET;
    }
};

} // namespace ronin
