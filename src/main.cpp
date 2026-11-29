#include "console/console.hpp"

// 11. MAIN (INTERFACE EXECUTIVA DE ALTO PADRÃO)
int main() {
#ifdef _WIN32
    prepararConsoleWindows();
#endif

    exibirBanner();

    MotorCounterMaster motor;
    auto bancosSessao = criarEcossistemaBancario();

    while (true) {
        std::cout << "\n" << cor::BOLD << "--- MENU EXECUTIVO B2B (MÔNACO ROOM) ---" << cor::RESET << "\n"
                  << "1. [BANCA TEST] Bateria de Cenários Automatizados (Demonstração Prática)\n"
                  << "2. Entrada Manual Multi-Banco (Saneamento, Câmbio & Grafo Ao Vivo)\n"
                  << "3. Exibir Ledger Imutável de Auditoria B2B (Hashes Encadeados)\n"
                  << "4. Exibir Matriz de Exposição Interbancária (Bilateral 2D)\n"
                  << "5. Reiniciar Sessão (Carteiras, Grafo, Contadores, Matriz e Ledger)\n"
                  << "6. Encerrar Sessão (Mônaco Mode)\n";

        int opcao = 0;
        Leitura r = lerInteiro("Escolha uma opção: ", 1, 6, opcao);
        if (r == Leitura::FIM) break;
        if (r == Leitura::INVALIDA) {
            erroEntrada("Opção inválida. Digite um número de 1 a 6.");
            continue;
        }

        if (opcao == 1) {
            std::cout << "\n" << cor::BOLD << "=== BATERIA DE CENÁRIOS DE AUDITORIA DE REGTECH ===" << cor::RESET << "\n"
                      << "1. Cenário A :: Emissão Internacional Válida em Euros (Suíça / FINMA)\n"
                      << "2. Cenário B :: Ataque Offshore (Bloqueio Camada 1 - Cayman)\n"
                      << "3. Cenário C :: Carrossel Interbancário (Bloqueio Camada 2 - Grafo Circular)\n"
                      << "4. Cenário D :: Ataque por Smurfing (Bloqueio Camada 3 - Alta Frequência)\n"
                      << "5. Cenário E :: Insuficiência de Lastro (Bloqueio Camada 4 - Solvência)\n"
                      << "6. Executar todos os cenários em sequência\n";

            int sub = 0;
            r = lerInteiro("Escolha o cenário a executar: ", 1, 6, sub);
            if (r == Leitura::FIM) break;
            if (r == Leitura::INVALIDA) {
                erroEntrada("Cenário inválido. Digite de 1 a 6.");
                continue;
            }

            if (sub == 6) {
                for (int i = 1; i <= 5; ++i) executarCenario(i, motor);
            } else {
                executarCenario(sub, motor);
            }
        } else if (opcao == 2) {
            int origOp = 1, destOp = 2, moedaOp = 1, jurOp = 1;

            r = lerInteiro("\nBanco Emissor (1-BNC-01 Alpha, 2-BNC-02 Beta, 3-BNC-03 Gamma): ", 1, 3, origOp);
            if (r == Leitura::FIM) break;
            if (r == Leitura::INVALIDA) { erroEntrada("Banco emissor inválido."); continue; }

            r = lerInteiro("Banco Beneficiário (1-BNC-01 Alpha, 2-BNC-02 Beta, 3-BNC-03 Gamma): ", 1, 3, destOp);
            if (r == Leitura::FIM) break;
            if (r == Leitura::INVALIDA) { erroEntrada("Banco beneficiário inválido."); continue; }

            std::cout << "Valor na moeda nativa (ex: 1500000.00): ";
            std::string texto;
            if (!std::getline(std::cin, texto)) break;
            Centavos nativo = 0;
            if (!parseValorEmCentavos(texto, nativo) || nativo <= 0 || nativo > LIMITE_MAXIMO_CENTAVOS) {
                erroEntrada("Valor inválido (use até 2 casas decimais, positivo e até R$ 1 tri).");
                continue;
            }

            r = lerInteiro("Moeda (1-BRL, 2-USD [5,50], 3-EUR [6,00]): ", 1, 3, moedaOp);
            if (r == Leitura::FIM) break;
            if (r == Leitura::INVALIDA) { erroEntrada("Opção de moeda inválida."); continue; }

            r = lerInteiro("Jurisdição (1-Brasil, 2-EUA, 3-Suíça, 4-Cayman Offshore): ", 1, 4, jurOp);
            if (r == Leitura::FIM) break;
            if (r == Leitura::INVALIDA) { erroEntrada("Opção de jurisdição inválida."); continue; }

            const std::string codOrig = (origOp == 1) ? "BNC-01" : (origOp == 2 ? "BNC-02" : "BNC-03");
            const std::string codDest = (destOp == 1) ? "BNC-01" : (destOp == 2 ? "BNC-02" : "BNC-03");
            const Moeda m = (moedaOp == 2) ? Moeda::USD : (moedaOp == 3 ? Moeda::EUR : Moeda::BRL);
            const Jurisdicao j = (jurOp == 2)   ? Jurisdicao::EUA_SEC
                                 : (jurOp == 3) ? Jurisdicao::SUICA_FINMA
                                 : (jurOp == 4) ? Jurisdicao::CAYMAN_OFFSHORE
                                                : Jurisdicao::BRASIL_CVM;

            executarTransacao(motor, bancosSessao[codOrig], nativo, m, j, codDest);
        } else if (opcao == 3) {
            motor.getLedger().exibir();
        } else if (opcao == 4) {
            motor.getMatriz().exibir();
        } else if (opcao == 5) {
            motor.reiniciarTudo();
            bancosSessao = criarEcossistemaBancario();
            std::cout << cor::YELLOW << cor::BOLD << "[SISTEMA] Sessão reiniciada com sucesso." << cor::RESET << "\n";
        } else {
            break;
        }
    }

    std::cout << "\n" << cor::CYAN << cor::BOLD
              << "====================================================================\n"
              << "[SYSTEM] \"Eu sou um ronin. Eu quero, eu construo, eu executo.\"\n"
              << "Autonomia e Domínio.\n"
              << "====================================================================\n"
              << cor::RESET;

    return 0;
}
