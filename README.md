# HealthSync — Sistema de Gestão de Consultas

Sistema de gestão de consultas clínicas desenvolvido em **C++23**, estruturado em **Arquitetura em Camadas** com componentização via bibliotecas compartilhadas (`.so`), inversão de dependência por interfaces puras e instanciação desacoplada por fábricas.

## Arquitetura em Camadas e Componentização

O projeto separa responsabilidades em quatro camadas independentes, compiladas como bibliotecas dinâmicas em `bin/`:

| Camada | Componente (`.so`) | Responsabilidade | Interfaces e Fábricas Expostas |
| :--- | :--- | :--- | :--- |
| **1. Domínio (Model)** | `libhs_model.so` | Entidades, objetos de valor e regras estruturais (`Paciente`, `Medico`, `Consulta`, `DataHora`, `Usuario`, `Sessao`, `RegistroClinico`, enums) | Headers de domínio (`Paciente.h`, `Consulta.h`, etc.) |
| **2. Persistência (Repo)** | `libhs_repo.so` | Repositório em memória thread-safe (`RepGen`) com controle atômico via `std::mutex` | `IRepositorio.h`, `FabricaRepositorio.h` |
| **3. Negócio (Services)** | `libhs_service.so` | Casos de uso, validações temporais, controle de acesso por perfil e sigilo clínico (`ServicoPacientes`, `ServicoAgenda`, `ServicoHistorico`) | `IServicoPacientes.h`, `IServicoAgenda.h`, `IServicoHistorico.h`, `FabricaServicos.h` |
| **4. Apresentação / Testes** | `healthsync`, `unit_tests`, `funcional_tests` | Interface CLI interativa (`main.cpp`) e suítes de testes automatizados | Consome apenas interfaces e fábricas |

A camada de serviço (`libhs_service.so`) é linkada exclusivamente contra `libhs_model.so`, sem dependência de compilação ou linkagem com `libhs_repo.so`.

## Estrutura de Diretórios

    HealthSync/
    ├── bin/                   # Executáveis e bibliotecas dinâmicas (.so) gerados no build
    ├── src/                   # Código-fonte das camadas de domínio, persistência, serviços e CLI
    ├── test/
    │   ├── funcional/         # Testes funcionais regressivos (caixa-preta via fábricas)
    │   └── unit/              # Testes unitários (forma canônica, cópia profunda e regras isoladas)
    ├── Makefile               # Automação de compilação e execução das suítes
    └── README.md

## Requisitos e Compilação

- **Compilador:** `g++` com suporte a **C++23** (GCC 13+)
- **Ferramentas:** `make` e `valgrind` (opcional, para verificação de memória)

### Comandos Disponíveis

    make all        # Compila todas as bibliotecas compartilhadas (.so) e executáveis
    make run        # Compila e executa a aplicação principal (CLI)
    make tests      # Compila e executa todas as suítes de teste (unitários + funcionais)
    make unit       # Executa apenas os testes unitários
    make funcional  # Executa apenas os testes funcionais
    make clean      # Remove binários e bibliotecas compiladas de bin/

## Suíte de Testes

- **Testes Unitários (`./bin/unit_tests`):** 10 cenários cobrindo validação de datas e anos bissextos (`DataHora`), forma canônica e destrutor virtual (`Usuario`/`Medico`), cópia profunda de ponteiros (`Paciente` e `Consulta`), isolamento de cópia do repositório (`RepGen`), regras de CPF duplicado, bloqueio de datas passadas e filtragem de consultas canceladas.
- **Testes Funcionais (`./bin/funcional_tests`):**
  - **CT-01:** Cadastro de paciente com sucesso pela recepção.
  - **CT-02:** Agendamento de consulta em horário livre.
  - **CT-03:** Controle de concorrência e bloqueio de conflito de horário (`HorarioOcupado`).
  - **CT-04:** Garantia de sigilo clínico entre perfis (`AcessoNegado` para administrativos e permissão exclusiva ao médico vinculado).
