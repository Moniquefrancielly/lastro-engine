#pragma once

#include "lastro/common.hpp"

namespace ronin {

// 4. PARADIGMA POO: HERANÇA, POLIMORFISMO E RESERVA FRACIONADA DE LASTROS
class Lastro {
private:
    std::string idLastro;
    Centavos valorNominalCentavos;
    bool vencido;
    Centavos valorReservado;

public:
    Lastro(std::string id, Centavos valor, bool isVencido = false)
        : idLastro(std::move(id)), valorNominalCentavos(valor), vencido(isVencido), valorReservado(0) {
        if (valor <= 0) throw std::invalid_argument("Lastro: valor nominal deve ser positivo.");
    }

    virtual ~Lastro() = default;

    const std::string& getId() const { return idLastro; }
    Centavos getValorNominal() const { return valorNominalCentavos; }
    bool isVencido() const { return vencido; }
    Centavos getValorReservado() const { return valorReservado; }

    Centavos valorLivre() const { return vencido ? 0 : (valorAceito() - valorReservado); }

    Centavos reservar(Centavos solicitado) {
        const Centavos efetivo = std::min(solicitado, valorLivre());
        if (efetivo > 0) valorReservado += efetivo;
        return efetivo;
    }

    virtual Centavos valorAceito() const = 0;
    virtual std::string getDescricao() const = 0;

protected:
    // Haircut em pontos-base (bps): 800 = 8,00%. Aritmética 100% inteira.
    static Centavos aplicarHaircut(Centavos valor, int haircutPontosBase) {
        return valor * (10000 - haircutPontosBase) / 10000;
    }
};

class LastroDinheiro : public Lastro {
public:
    LastroDinheiro(std::string id, Centavos valor) : Lastro(std::move(id), valor) {}
    Centavos valorAceito() const override { return getValorNominal(); }
    std::string getDescricao() const override { return "Espécie em Caixa / Reserva Primária (100% Liquidez)"; }
};

class LastroTitulo : public Lastro {
private:
    int haircutPontosBase;

public:
    LastroTitulo(std::string id, Centavos valor, int haircutBps, bool isVencido = false)
        : Lastro(std::move(id), valor, isVencido), haircutPontosBase(haircutBps) {
        if (haircutBps < 0 || haircutBps > 10000) {
            throw std::invalid_argument("Haircut deve estar entre 0 e 10000 bps.");
        }
    }

    Centavos valorAceito() const override {
        return isVencido() ? 0 : aplicarHaircut(getValorNominal(), haircutPontosBase);
    }
    std::string getDescricao() const override { return "Debênture Corporativa / Título Soberano (Haircut Aplicado)"; }
};

class LastroImovel : public Lastro {
public:
    LastroImovel(std::string id, Centavos valor) : Lastro(std::move(id), valor) {}
    Centavos valorAceito() const override { return aplicarHaircut(getValorNominal(), 4000); }  // 40% haircut
    std::string getDescricao() const override { return "Imóvel Comercial Registrado em Cartório (Haircut 40%)"; }
};

} // namespace ronin
