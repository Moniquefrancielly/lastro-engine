# Lastro Engine

Simulador acadêmico em C++ de um motor de validação de lastros e garantias interbancárias. O projeto demonstra como regras de solvência, análise de relacionamentos entre instituições e trilhas de auditoria podem ser organizadas em um pipeline de validação.

> **Aviso:** este projeto é uma simulação educacional. Não é um sistema bancário, mecanismo de liquidação, ferramenta de investimento ou solução de compliance pronta para uso real.

## Funcionalidades

- **Gestão de lastros:** dinheiro, títulos e imóveis, com cálculo de valor aceito e aplicação de haircut.
- **Reserva fracionada:** controle do valor comprometido para evitar reutilização do mesmo saldo disponível.
- **Precisão monetária:** valores representados em centavos inteiros, sem utilizar `float` ou `double` nas operações monetárias.
- **Conversão cambial demonstrativa:** BRL, USD e EUR com taxas fixas definidas no código.
- **Detecção de ciclos:** busca em profundidade (DFS) para identificar ciclos na cadeia de garantias.
- **Exposição interbancária:** matriz bilateral de valores emitidos e recebidos.
- **Auditoria em memória:** registros encadeados por hash FNV-1a de 64 bits e verificação de consistência.
- **Pipeline de validação:** saneamento, jurisdição, ciclo, frequência de requisições e suficiência de lastro.
- **Cenários demonstrativos:** casos válidos e situações de bloqueio, além de entrada manual pelo terminal.

## Arquitetura

```text
lastro-engine/
├── include/
│   └── lastro/
│       ├── common.hpp
│       ├── collateral.hpp
│       ├── bank.hpp
│       ├── guarantee_graph.hpp
│       ├── exposure_matrix.hpp
│       ├── audit_ledger.hpp
│       └── counter_master.hpp
├── src/
│   ├── main.cpp
│   └── console/
│       └── console.hpp
├── docs/
│   └── architecture.md
├── CMakeLists.txt
└── README.md
```

Os módulos foram separados por responsabilidade. As implementações das classes permanecem nos respectivos headers nesta primeira organização, evitando alterar a lógica original do trabalho.

## Requisitos

Para compilar e executar o projeto, é necessário ter instalado:

- **GCC/G++** – compilador C++.
- **CMake** – ferramenta de configuração da compilação.
- **Make** – ferramenta de execução das etapas de compilação.

No Windows, o ambiente utilizado neste projeto é o **MSYS2 UCRT64**.

Para instalar as ferramentas pelo MSYS2 UCRT64:

```bash
pacman -S mingw-w64-ucrt-x86_64-gcc mingw-w64-ucrt-x86_64-cmake mingw-w64-ucrt-x86_64-make
```

Certifique-se de que a pasta `C:\msys64\ucrt64\bin` esteja adicionada ao PATH do Windows.

## Como compilar

Clone o repositório:

```bash
git clone https://github.com/Moniquefrancielly/lastro-engine.git
```

Acesse a pasta do projeto:

```bash
cd lastro-engine
```

Configure a compilação com CMake:

```bash
cmake -S . -B build -G "MinGW Makefiles"
```

Compile o projeto:

```bash
cmake --build build
```

## Como executar

**Windows (MSYS2 UCRT64):**

```powershell
.\build\lastro_engine.exe
```

**Linux:**

```bash
./build/lastro_engine
```

## Pipeline de validação

1. **Saneamento:** verifica valor positivo, limite operacional e impede emissão para a própria instituição.
2. **Jurisdição:** bloqueia o cenário offshore definido como não auditado na simulação.
3. **Cadeia de garantias:** impede a inclusão de uma relação que forme um ciclo.
4. **Frequência:** limita a quantidade de requisições por banco na sessão.
5. **Solvência:** compara o valor convertido com o lastro disponível e reserva os ativos necessários.

Após a aprovação, o motor registra a relação, atualiza a matriz de exposição e adiciona um evento ao ledger.

## Limitações conhecidas da simulação

- As instituições e suas carteiras são dados fixos de demonstração.
- As taxas de câmbio são constantes no código, não cotações em tempo real.
- A matriz de exposição considera três códigos de bancos predefinidos.
- O ledger existe apenas durante a execução: não há persistência em arquivo ou banco de dados.
- FNV-1a é utilizado para demonstrar encadeamento e verificação de integridade; não é uma função hash criptográfica adequada para garantir segurança ou não repúdio.
- O limite de frequência é contado por sessão, sem uma janela temporal real.
- O modelo não implementa concorrência, autenticação, autorização ou integração com instituições financeiras.

## Conceitos utilizados

- C++17 e programação orientada a objetos
- Encapsulamento, herança e polimorfismo
- STL (`vector`, `map`, `set`, `array`, `shared_ptr`)
- Recursão e busca em profundidade (DFS)
- Matrizes e algoritmos de acumulação
- Exceções e validação de entradas
- Aritmética inteira para valores monetários

## Contexto

Projeto acadêmico desenvolvido para explorar estruturas de dados, orientação a objetos e regras de validação em um cenário financeiro fictício.