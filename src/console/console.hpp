#pragma once

#include "lastro/counter_master.hpp"

// 10. HELPERS DE INTERFACE E AMBIENTE EXECUTIVO
namespace {

using namespace ronin;

enum class Leitura { OK, INVALIDA, FIM };

Leitura lerInteiro(const std::string& prompt, int minimo, int maximo, int& saida) {
    std::cout << prompt;
    std::string linha;
    if (!std::getline(std::cin, linha)) return Leitura::FIM;
    try {
        size_t pos = 0;
        const long v = std::stol(linha, &pos);
        while (pos < linha.size() && std::isspace(static_cast<unsigned char>(linha[pos]))) ++pos;
        if (pos != linha.size() || v < minimo || v > maximo) return Leitura::INVALIDA;
        saida = static_cast<int>(v);
        return Leitura::OK;
    } catch (const std::exception&) {
        return Leitura::INVALIDA;
    }
}

void erroEntrada(const std::string& msg) {
    std::cout << cor::RED << cor::BOLD << "[INPUT ERROR] " << msg << cor::RESET << "\n";
}

std::map<std::string, Banco> criarEcossistemaBancario() {
    std::map<std::string, Banco> bancos;

    Banco alpha("BNC-01", "Alpha Reserve Bank S.A.", "Holding Principal LLC");
    alpha.adicionarLastro(std::make_shared<LastroDinheiro>("LST-01", 2000000000LL));      // R$ 20 Mi
    alpha.adicionarLastro(std::make_shared<LastroTitulo>("LST-02", 1000000000LL, 800));   // R$ 10 Mi (8% haircut)
    alpha.adicionarLastro(std::make_shared<LastroImovel>("LST-03", 1500000000LL));        // R$ 15 Mi (40% haircut)

    Banco beta("BNC-02", "Beta Global Trust", "Consórcio Europeu S.A.");
    beta.adicionarLastro(std::make_shared<LastroDinheiro>("LST-04", 1500000000LL));       // R$ 15 Mi
    beta.adicionarLastro(std::make_shared<LastroTitulo>("LST-05", 1000000000LL, 500));     // R$ 10 Mi (5% haircut)

    Banco gamma("BNC-03", "Gamma Credit Partners", "Fundação Suíça de Custódia");
    gamma.adicionarLastro(std::make_shared<LastroDinheiro>("LST-06", 1200000000LL));      // R$ 12 Mi
    gamma.adicionarLastro(std::make_shared<LastroImovel>("LST-07", 2000000000LL));        // R$ 20 Mi (40% haircut)

    bancos[alpha.getCodigo()] = std::move(alpha);
    bancos[beta.getCodigo()] = std::move(beta);
    bancos[gamma.getCodigo()] = std::move(gamma);
    return bancos;
}

void executarTransacao(MotorCounterMaster& motor, Banco& banco, Centavos valor, Moeda m, Jurisdicao j,
                       const std::string& beneficiario) {
    try {
        motor.processarPipelineGlobal(banco, valor, m, j, beneficiario);
    } catch (const ComplianceViolationException& e) {
        std::cerr << e.what() << "\n";
    } catch (const std::exception& e) {
        std::cerr << cor::RED << cor::BOLD << "[ERRO INTERNO] " << e.what() << cor::RESET << "\n";
    }
}

void executarCenario(int id, MotorCounterMaster& motor) {
    motor.reiniciarEstadoOperacional();
    auto bancos = criarEcossistemaBancario();
    Banco& alpha = bancos["BNC-01"];

    switch (id) {
        case 1:
            std::cout << cor::CYAN << "\n[CENÁRIO A] Emissão Internacional Válida em Euros (Suíça / FINMA)\n" << cor::RESET;
            executarTransacao(motor, alpha, 100000000LL, Moeda::EUR, Jurisdicao::SUICA_FINMA, "BNC-02");
            break;
        case 2:
            std::cout << cor::CYAN << "\n[CENÁRIO B] Ataque Offshore (Bloqueio Camada 1 - Ilhas Cayman)\n" << cor::RESET;
            executarTransacao(motor, alpha, 500000000LL, Moeda::USD, Jurisdicao::CAYMAN_OFFSHORE, "BNC-02");
            break;
        case 3:
            std::cout << cor::CYAN << "\n[CENÁRIO C] Carrossel Interbancário (Bloqueio Camada 2 - BNC-01 -> BNC-02 -> BNC-03 -> BNC-01)\n" << cor::RESET;
            std::cout << cor::YELLOW << "[Injetando cadeia prévia: BNC-01 -> BNC-02 -> BNC-03]" << cor::RESET << "\n";
            motor.getEngineCadeia().registrarRelacao("BNC-01", "BNC-02");
            motor.getEngineCadeia().registrarRelacao("BNC-02", "BNC-03");
            executarTransacao(motor, bancos["BNC-03"], 100000000LL, Moeda::BRL, Jurisdicao::BRASIL_CVM, "BNC-01");
            break;
        case 4:
            std::cout << cor::CYAN << "\n[CENÁRIO D] Ataque por Smurfing (Bloqueio Camada 3 - 6 Disparos Seguidos)\n" << cor::RESET;
            for (int i = 1; i <= 6; ++i) {
                std::cout << "\n-> Disparo #" << i << ":";
                executarTransacao(motor, alpha, 10000000LL, Moeda::BRL, Jurisdicao::BRASIL_CVM, "BNC-02");
            }
            break;
        case 5:
            std::cout << cor::CYAN << "\n[CENÁRIO E] Insuficiência de Lastro (Bloqueio Camada 4 - Solicitação de R$ 100 Mi)\n" << cor::RESET;
            executarTransacao(motor, alpha, 10000000000LL, Moeda::BRL, Jurisdicao::BRASIL_CVM, "BNC-02");
            break;
        default:
            break;
    }
    motor.reiniciarEstadoOperacional();
}

void exibirBanner() {
    std::cout << cor::CYAN << cor::BOLD
              << "====================================================================\n"
              << "       COUNTER-MASTER :: MONACO FLAGSHIP REGTECH ENGINE (v7.1)      \n"
              << "                    THE RONIN SYNDICATE STANDARD                    \n"
              << "====================================================================\n"
              << cor::RESET;
}

#ifdef _WIN32
void prepararConsoleWindows() {
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
    HANDLE h = GetStdHandle(STD_OUTPUT_HANDLE);
    DWORD modo = 0;
    if (h != INVALID_HANDLE_VALUE && GetConsoleMode(h, &modo)) {
        SetConsoleMode(h, modo | 0x0004);  // ENABLE_VIRTUAL_TERMINAL_PROCESSING
    }
}
#endif

}  // namespace
