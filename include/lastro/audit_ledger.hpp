#pragma once

#include "lastro/common.hpp"

namespace ronin {

// 8. TRILHA DE AUDITORIA IMUTÁVEL (LEDGER APPEND-ONLY + HASH FNV-1a 64-BIT)
class LedgerAuditoria {
private:
    struct Registro {
        std::string texto;
        std::uint64_t hash;
    };
    std::vector<Registro> registros;

    // FNV-1a 64-bit determinístico para encadeamento de blocos de auditoria
    static std::uint64_t calcularHashFNV1a(std::uint64_t anterior, const std::string& texto) {
        std::uint64_t hash = 14695981039346656037ULL ^ anterior;
        for (unsigned char c : texto) {
            hash ^= c;
            hash *= 1099511628211ULL;
        }
        return hash;
    }

public:
    void registrar(const std::string& texto) {
        const std::uint64_t anterior = registros.empty() ? 0ULL : registros.back().hash;
        registros.push_back({texto, calcularHashFNV1a(anterior, texto)});
    }

    bool verificarIntegridade() const {
        std::uint64_t anterior = 0ULL;
        for (const auto& r : registros) {
            if (calcularHashFNV1a(anterior, r.texto) != r.hash) return false;
            anterior = r.hash;
        }
        return true;
    }

    void limpar() { registros.clear(); }

    void exibir() const {
        std::cout << "\n" << cor::CYAN << cor::BOLD
                  << "____________________________________________________________________\n"
                  << "         TRILHA DE AUDITORIA IMUTÁVEL (LEDGER B2B + HASH)           \n"
                  << "_____________________________________________________________________\n"
                  << cor::RESET;
        if (registros.empty()) {
            std::cout << " [Nenhum registro no ledger até o momento]\n";
        } else {
            for (size_t i = 0; i < registros.size(); ++i) {
                std::ostringstream hexHash;
                hexHash << "0x" << std::hex << std::uppercase << std::setw(16) << std::setfill('0') << registros[i].hash;
                std::cout << " [" << (i + 1) << "] [" << cor::YELLOW << hexHash.str() << cor::RESET << "] "
                          << registros[i].texto << "\n";
            }
            const bool integro = verificarIntegridade();
            std::cout << "\n Integridade da cadeia criptográfica: "
                      << (integro ? (std::string(cor::GREEN) + cor::BOLD + "INTACTA [OK]")
                                  : (std::string(cor::RED) + cor::BOLD + "VIOLADA [FALHA]"))
                      << cor::RESET << "\n";
        }
        std::cout << cor::CYAN << cor::BOLD
                  << "_____________________________________________________________________\n"
                  << cor::RESET;
    }
};

} // namespace ronin
