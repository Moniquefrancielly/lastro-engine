#pragma once

#include "lastro/bank.hpp"
#include "lastro/guarantee_graph.hpp"
#include "lastro/exposure_matrix.hpp"
#include "lastro/audit_ledger.hpp"

namespace ronin {

// 9. MOTOR COUNTER-MASTER (PIPELINE DE COMPLIANCE DE NÍVEL EXECUTIVO)
class MotorCounterMaster {
private:
    static constexpr int LIMITE_REQUISICOES_NA_JANELA = 5;

    LedgerAuditoria ledger;
    CadeiaGarantiasEngine engineCadeia;
    MatrizExposicao matriz;
    std::map<std::string, int> requisicoesPorBanco;

    [[noreturn]] void rejeitar(int camada, const std::string& titulo, const std::string& codigoBanco,
                               const std::string& mensagem) {
        ledger.registrar("REJEITADO [Camada " + std::to_string(camada) + " - " + titulo + "] (" + codigoBanco + ")");
        throw ComplianceViolationException(camada, mensagem);
    }

public:
    CadeiaGarantiasEngine& getEngineCadeia() { return engineCadeia; }
    const LedgerAuditoria& getLedger() const { return ledger; }
    const MatrizExposicao& getMatriz() const { return matriz; }

    void reiniciarEstadoOperacional() {
        requisicoesPorBanco.clear();
        engineCadeia.limparRelacoes();
    }

    void reiniciarTudo() {
        reiniciarEstadoOperacional();
        ledger.limpar();
        matriz.limpar();
    }

    void processarPipelineGlobal(Banco& banco, Centavos valorNativo, Moeda moeda, Jurisdicao jur,
                                 const std::string& beneficiario) {
        const std::string& cod = banco.getCodigo();

        // CAMADA 0: Saneamento de Entrada e Integridade Estrutural
        if (valorNativo <= 0 || valorNativo > LIMITE_MAXIMO_CENTAVOS) {
            rejeitar(0, "Saneamento", cod, "SANEAMENTO :: Valor deve ser estritamente positivo e dentro do teto operacional.");
        }
        if (cod == beneficiario) {
            rejeitar(0, "Auto-Lastro", cod, "SANEAMENTO :: Instituição não pode emitir garantia para si mesma.");
        }

        // Contabiliza frequência por instituição após saneamento básico
        const int freqAtual = ++requisicoesPorBanco[cod];
        const Centavos valorBRL = converterParaBRL(valorNativo, moeda);

        std::cout << "\n" << cor::WHITE << "--------------------------------------------------------------------"
                  << cor::RESET << "\n";
        std::cout << cor::CYAN << cor::BOLD << "[MONACO ENGINE] Interceptando Transação B2B :: " << banco.getNome()
                  << " -> " << beneficiario << cor::RESET << "\n";
        std::cout << ">> Valor Nativo: " << formatarCentavos(valorNativo) << " (" << moedaParaTexto(moeda) << ")\n";
        std::cout << ">> Câmbio Convertido (BRL): " << formatarMoeda(valorBRL) << "\n";
        std::cout << ">> Controlador UBO Registrado: " << banco.getControlador() << "\n";
        std::cout << ">> Jurisdição de Custódia: " << jurisdicaoParaTexto(jur) << "\n";

        // CAMADA 1: Blindagem Cross-Border & Paraísos Fiscais
        if (jur == Jurisdicao::CAYMAN_OFFSHORE) {
            rejeitar(1, "Paraíso Fiscal", cod,
                     "CAMADA 1 :: Origem em paraíso fiscal sem custódia auditada. Bloqueio regulatório ativado!");
        }

        // CAMADA 2: Detecção Recursiva de Carrossel Interbancário (Grafo A -> B -> C -> A)
        if (engineCadeia.criariaCiclo(cod, beneficiario)) {
            rejeitar(2, "Fraude Circular", cod,
                     "CAMADA 2 :: Ciclo recursivo interbancário detectado! Alavancagem circular proibida.");
        }

        // CAMADA 3: Controle de Alta Frequência por Instituição (Anti-Smurfing)
        if (freqAtual > LIMITE_REQUISICOES_NA_JANELA) {
            rejeitar(3, "Alta Frequência", cod,
                     "CAMADA 3 :: Volume anômalo de requisições na janela (" + std::to_string(freqAtual) +
                         "/" + std::to_string(LIMITE_REQUISICOES_NA_JANELA) + "). Bloqueio por Smurfing!");
        }

        // CAMADA 4: Solvência Estrita e Prevenção de Double Pledging (Centavos)
        const Centavos saldoDisponivel = banco.calcularTotalLastroDisponivel();
        if (valorBRL > saldoDisponivel) {
            rejeitar(4, "Insuficiência de Lastro", cod,
                     "CAMADA 4 :: Saldo insuficiente ou lastro comprometido! Solicitado: " +
                         formatarMoeda(valorBRL) + " | Disponível: " + formatarMoeda(saldoDisponivel));
        }

        // APROVAÇÃO E CONGELAMENTO FRACIONADO DE ATIVOS
        if (banco.reservarLastro(valorBRL) != 0) {
            throw std::logic_error("Falha crítica de consistência: reserva incompleta após validação.");
        }

        engineCadeia.registrarRelacao(cod, beneficiario);
        matriz.registrar(cod, beneficiario, valorBRL);
        ledger.registrar("APROVADO: Garantia de " + formatarMoeda(valorBRL) + " emitida por " + cod + " para " +
                         beneficiario);

        std::cout << cor::GREEN << cor::BOLD
                  << ">> [STATUS]: TRANSAÇÃO VALIDADA E IMUNIZADA | Lastro Livre Restante: "
                  << formatarMoeda(banco.calcularTotalLastroDisponivel()) << cor::RESET << "\n";
    }
};

} // namespace ronin
