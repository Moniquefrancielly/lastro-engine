#pragma once

#include <algorithm>
#include <array>
#include <cctype>
#include <cstdint>
#include <iomanip>
#include <iostream>
#include <limits>
#include <map>
#include <memory>
#include <numeric>
#include <set>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

#ifdef _WIN32
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#endif

// CÓDIGOS DE COR ANSI - MÔNACO EXECUTIVE TERMINAL (WAYSTAR / RONIN STANDARD)
namespace cor {
constexpr const char* RESET    = "\033[0m";
constexpr const char* BOLD     = "\033[1m";
constexpr const char* RED      = "\033[31m";
constexpr const char* GREEN    = "\033[32m";
constexpr const char* YELLOW   = "\033[33m";
constexpr const char* CYAN     = "\033[36m";
constexpr const char* WHITE    = "\033[37m";
}  // namespace cor

namespace ronin {

// 1. TIPAGEM MONETÁRIA ESTRITA (CENTAVOS - ZERO ERROS IEEE 754)
using Centavos = long long;

// Teto de sanidade: R$ 1 trilhão. Impede integer overflow na multiplicação cambial.
constexpr Centavos LIMITE_MAXIMO_CENTAVOS = 100000000000000LL;

inline std::string formatarCentavos(Centavos valor) {
    const bool negativo = valor < 0;
    const unsigned long long absoluto =
        negativo ? 0ULL - static_cast<unsigned long long>(valor) : static_cast<unsigned long long>(valor);

    std::string reais = std::to_string(absoluto / 100);
    for (int i = static_cast<int>(reais.size()) - 3; i > 0; i -= 3) {
        reais.insert(static_cast<size_t>(i), ".");
    }

    const unsigned long long cents = absoluto % 100;
    const std::string sufixo = (cents < 10 ? "0" : "") + std::to_string(cents);
    return (negativo ? "-" : "") + reais + "," + sufixo;
}

inline std::string formatarMoeda(Centavos valor) {
    return "R$ " + formatarCentavos(valor);
}

// Converte string ("1500000.50" ou "1500000,50") para centavos SEM passar por double.
inline bool parseValorEmCentavos(const std::string& texto, Centavos& saida) {
    std::string s;
    for (char c : texto) {
        if (!std::isspace(static_cast<unsigned char>(c))) s += c;
    }
    if (s.empty()) return false;

    const size_t sep = s.find_first_of(".,");
    const std::string inteira = s.substr(0, sep);
    std::string fracao = (sep == std::string::npos) ? "" : s.substr(sep + 1);

    auto soDigitos = [](const std::string& x) {
        return std::all_of(x.begin(), x.end(), [](char c) { return std::isdigit(static_cast<unsigned char>(c)) != 0; });
    };

    if (inteira.empty() || inteira.size() > 15 || fracao.size() > 2) return false;
    if (!soDigitos(inteira) || !soDigitos(fracao)) return false;

    while (fracao.size() < 2) fracao += '0';
    saida = std::stoll(inteira) * 100 + std::stoll(fracao);
    return true;
}

// 2. EXCEÇÃO CORPORATIVA DE REGTECH (COMPLIANCE CRITICAL)
class ComplianceViolationException : public std::runtime_error {
private:
    int camada;

public:
    ComplianceViolationException(int numeroCamada, const std::string& msg)
        : std::runtime_error(std::string(cor::RED) + cor::BOLD + "[MONACO REGTECH ALERT] " + msg + cor::RESET),
          camada(numeroCamada) {}

    int getCamada() const { return camada; }
};

// 3. ENUMERAÇÕES DE CÂMBIO, MOEDAS E JURISDIÇÕES INTERNACIONAIS
enum class Moeda { BRL, USD, EUR };

inline std::string moedaParaTexto(Moeda m) {
    switch (m) {
        case Moeda::BRL: return "BRL (Real Brasileiro)";
        case Moeda::USD: return "USD (Dólar Americano)";
        case Moeda::EUR: return "EUR (Euro)";
    }
    return "BRL";
}

// Taxa inteira em centésimos de real: 550 = R$ 5,50.
inline int taxaCambioCentesimos(Moeda m) {
    switch (m) {
        case Moeda::USD: return 550;
        case Moeda::EUR: return 600;
        case Moeda::BRL: return 100;
    }
    return 100;
}

inline Centavos converterParaBRL(Centavos valorNativo, Moeda m) {
    return (valorNativo * taxaCambioCentesimos(m) + 50) / 100;
}

enum class Jurisdicao { BRASIL_CVM, EUA_SEC, SUICA_FINMA, CAYMAN_OFFSHORE };

inline std::string jurisdicaoParaTexto(Jurisdicao j) {
    switch (j) {
        case Jurisdicao::BRASIL_CVM:      return "Brasil (CVM / BACEN)";
        case Jurisdicao::EUA_SEC:         return "EUA (SEC / Fed)";
        case Jurisdicao::SUICA_FINMA:     return "Suíça (FINMA)";
        case Jurisdicao::CAYMAN_OFFSHORE: return "Ilhas Cayman (Offshore Opaca)";
    }
    return "Desconhecida";
}

} // namespace ronin
