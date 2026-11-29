# Arquitetura do Lastro Engine

## Visão geral

O programa recebe uma solicitação de garantia, valida os dados e as regras operacionais e, se aprovada, reserva lastros e atualiza os registros internos da simulação.

```text
Entrada pelo terminal
        |
        v
MotorCounterMaster
        |
        +--> Saneamento da solicitação
        |
        +--> Validação da jurisdição
        |
        +--> CadeiaGarantiasEngine (DFS / ciclos)
        |
        +--> Controle de frequência
        |
        +--> Banco / Lastro (solvência e reserva)
        |
        +--> MatrizExposicao
        |
        +--> LedgerAuditoria
```

## Módulos

| Arquivo | Responsabilidade |
|---|---|
| `common.hpp` | Tipos monetários, moedas, jurisdições, formatação e exceção de compliance |
| `collateral.hpp` | Abstração `Lastro` e especializações de dinheiro, título e imóvel |
| `bank.hpp` | Instituição bancária, carteira e reserva de lastros |
| `guarantee_graph.hpp` | Grafo direcionado e detecção de ciclos por DFS |
| `exposure_matrix.hpp` | Matriz de valores emitidos e recebidos entre bancos |
| `audit_ledger.hpp` | Registros em memória e verificação do encadeamento FNV-1a |
| `counter_master.hpp` | Coordenação das etapas de validação e aprovação |
| `src/console/console.hpp` | Entrada, saída, dados de demonstração e cenários |
| `src/main.cpp` | Inicialização e menu principal |

## Fluxo de aprovação

Uma transação aprovada passa pelas validações do motor. Em seguida, o sistema reserva o valor solicitado na carteira do banco emissor, registra a relação entre emissor e beneficiário, atualiza a matriz bilateral e adiciona um evento ao ledger.

Uma transação rejeitada gera um registro de rejeição no ledger e lança `ComplianceViolationException`, que é tratada pela camada de interface.

## Observações

Esta documentação descreve o comportamento implementado no código. Os nomes de camadas e conceitos regulatórios fazem parte do cenário acadêmico simulado e não representam certificação ou conformidade regulatória real.
