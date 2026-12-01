#include <iostream>
#include <optional>
#include <string>
#include <vector>

#include "Consulta.h"
#include "DadosPaciente.h"
#include "DataHora.h"
#include "ErroHealthSync.h"
#include "Medico.h"
#include "Paciente.h"
#include "Perfil.h"
#include "FabricaRepositorio.h"
#include "FabricaServicos.h"
#include "IRepositorio.h"
#include "IServicoAgenda.h"
#include "IServicoHistorico.h"
#include "IServicoPacientes.h"

namespace {

// Lancada quando a entrada padrao acaba (Ctrl+D / arquivo redirecionado)
struct FimDeEntrada {};

// ----------------------------- entrada e saida -------------------------------
std::string aparar(const std::string& s) {
    const char* espacos = " \t\r\n";
    const std::size_t ini = s.find_first_not_of(espacos);
    if (ini == std::string::npos) return "";
    return s.substr(ini, s.find_last_not_of(espacos) - ini + 1);
}

std::string lerLinha(const std::string& pergunta) {
    std::cout << pergunta << std::flush;
    std::string linha;
    if (!std::getline(std::cin, linha)) throw FimDeEntrada{};
    return aparar(linha);
}

int lerInteiro(const std::string& pergunta) {
    while (true) {
        const std::string texto = lerLinha(pergunta);
        try {
            std::size_t usados = 0;
            const int valor = std::stoi(texto, &usados);
            if (usados == texto.size()) return valor;
        } catch (const std::exception&) {
        }
        std::cout << "  Digite um numero inteiro.\n";
    }
}

std::string mensagem(ErroHealthSync e) {
    switch (e) {
        case ErroHealthSync::CpfDuplicado:   return "ja existe paciente com esse CPF.";
        case ErroHealthSync::HorarioOcupado: return "o medico ja tem consulta nesse horario.";
        case ErroHealthSync::AcessoNegado:   return "acesso negado para o seu perfil.";
        case ErroHealthSync::DadosInvalidos: return "dados invalidos (confira nome, CPF, data e hora).";
        case ErroHealthSync::NaoEncontrado:  return "registro nao encontrado.";
    }
    return "erro desconhecido.";
}

void erro(ErroHealthSync e) { std::cout << "  [ERRO] " << mensagem(e) << "\n"; }
void erro(const std::optional<ErroHealthSync>& e) {
    if (e) erro(*e);
}

void imprimirConsulta(const Consulta& c) {
    std::cout << "  #" << c.getId() << "  " << c.getDataHora().str()
              << "  Paciente: " << c.getNomePaciente()
              << "  Medico: " << c.getMedico().getNome()
              << "  [" << c.getStatusStr() << "]\n";
}

void imprimirAgenda(const std::vector<Consulta>& agenda) {
    if (agenda.empty()) {
        std::cout << "  Nenhuma consulta nessa data.\n";
        return;
    }
    for (const Consulta& c : agenda) imprimirConsulta(c);
}

// Le "AAAA-MM-DD" e devolve a data (hora 00:00); invalida se mal formatada
DataHora lerDia() {
    return DataHora(lerLinha("  Data (AAAA-MM-DD): ") + " 00:00");
}

// ------------------------------ casos de uso ---------------------------------
struct Clinica {
    IServicoPacientes& pacientes;
    IServicoAgenda& agenda;
    IServicoHistorico& historico;
    const std::vector<Medico>& medicos;
};

void cadastrarPaciente(Clinica& cl, const Sessao& sessao) {  // CASO-01
    std::cout << "\n-- Cadastrar paciente --\n";
    const std::string nome = lerLinha("  Nome: ");
    const std::string cpf = lerLinha("  CPF (11 digitos): ");
    const std::string tel = lerLinha("  Telefone (opcional): ");

    Paciente criado;
    if (cl.pacientes.cadastrar(DadosPaciente(nome, cpf, tel), criado, sessao)) {
        std::cout << "  Paciente cadastrado com sucesso. ID: " << criado.getId() << "\n";
    } else {
        erro(cl.pacientes.getUltimoErro());
    }
}

void listarPacientes(Clinica& cl, const Sessao& sessao) {
    std::cout << "\n-- Pacientes cadastrados --\n";
    auto lista = cl.pacientes.listar(sessao);
    if (!lista) return erro(lista.error());
    if (lista->empty()) std::cout << "  Nenhum paciente cadastrado.\n";
    for (const Paciente& p : *lista) {
        std::cout << "  ID " << p.getId() << "  " << p.getNome() << "  CPF " << p.getCpf() << "\n";
    }
}

void agendarConsulta(Clinica& cl, const Sessao& sessao) {  // CASO-02
    std::cout << "\n-- Agendar consulta --\n";
    const int idPaciente = lerInteiro("  ID do paciente: ");
    auto paciente = cl.pacientes.buscarPorId(idPaciente, sessao);
    if (!paciente) return erro(paciente.error());

    std::cout << "  Medicos disponiveis:\n";
    for (const Medico& m : cl.medicos) {
        std::cout << "    ID " << m.getId() << "  " << m.getNome() << "  (" << m.getExpediente() << ")\n";
    }
    const int idMedico = lerInteiro("  ID do medico: ");
    const Medico* escolhido = nullptr;
    for (const Medico& m : cl.medicos) {
        if (m.getId() == idMedico) escolhido = &m;
    }
    if (escolhido == nullptr) return erro(ErroHealthSync::NaoEncontrado);

    const DataHora horario(lerLinha("  Data e hora (AAAA-MM-DD HH:MM): "));
    auto consulta = cl.agenda.agendarConsulta(*paciente, *escolhido, horario, sessao);
    if (!consulta) return erro(consulta.error());

    std::cout << "  Consulta agendada com sucesso:\n";
    imprimirConsulta(*consulta);
}

void verAgendaGeral(Clinica& cl, const Sessao& sessao) {  // CASO-03
    std::cout << "\n-- Agenda geral do dia --\n";
    auto agenda = cl.agenda.consultarAgenda(lerDia(), sessao);
    if (!agenda) return erro(agenda.error());
    imprimirAgenda(*agenda);
}

void verMinhaAgenda(Clinica& cl, const Sessao& sessao) {
    std::cout << "\n-- Minha agenda do dia --\n";
    auto agenda = cl.agenda.consultarAgendaDoMedico(lerDia(), sessao);
    if (!agenda) return erro(agenda.error());
    imprimirAgenda(*agenda);
}

void registrarClinico(Clinica& cl, const Sessao& sessao, bool diagnostico) {  // CASO-04 e 05
    std::cout << (diagnostico ? "\n-- Registrar diagnostico --\n" : "\n-- Registrar prescricao --\n");
    const int idConsulta = lerInteiro("  ID da consulta: ");
    const std::string texto = lerLinha(diagnostico ? "  Diagnostico: " : "  Prescricao: ");

    const bool ok = diagnostico ? cl.historico.registrarDiagnostico(idConsulta, texto, sessao)
                                : cl.historico.registrarPrescricao(idConsulta, texto, sessao);
    if (ok) std::cout << "  Registro gravado no historico da consulta #" << idConsulta << ".\n";
    else erro(cl.historico.getUltimoErro());
}

void lerClinico(Clinica& cl, const Sessao& sessao, bool diagnostico) {
    std::cout << (diagnostico ? "\n-- Ler diagnostico --\n" : "\n-- Ler prescricao --\n");
    const int idConsulta = lerInteiro("  ID da consulta: ");
    auto texto = diagnostico ? cl.historico.consultarDiagnostico(idConsulta, sessao)
                             : cl.historico.consultarPrescricao(idConsulta, sessao);
    if (!texto) return erro(texto.error());
    std::cout << "  " << (diagnostico ? "Diagnostico: " : "Prescricao: ") << *texto << "\n";
}

// ------------------------------- telas ---------------------------------------
// Repete o menu ate o usuario escolher 0 (voltar a tela de login)
void menuPrincipal(Clinica& cl, const Sessao& sessao) {
    while (true) {
        std::cout << "\n=== HealthSync | " << sessao.getUsuario().getNome()
                  << " (" << paraString(sessao.getPerfil()) << ") ===\n"
                  << " 1 - Cadastrar paciente\n"
                  << " 2 - Listar pacientes\n"
                  << " 3 - Agendar consulta\n"
                  << " 4 - Ver agenda geral do dia\n";

                  if(sessao.getPerfil() == Perfil::Medico){
                    std::cout << " 5 - Ver minha agenda do dia\n"
                  << " 6 - Registrar diagnostico\n"
                  << " 7 - Registrar prescricao\n";
                  }
                  
                  std:: cout << " 8 - Ler diagnostico\n"
                  << " 9 - Ler prescricao\n"
                  << " 0 - Trocar de usuario\n";
        switch (lerInteiro("Opcao: ")) {
            case 1: cadastrarPaciente(cl, sessao); break;
            case 2: listarPacientes(cl, sessao); break;
            case 3: agendarConsulta(cl, sessao); break;
            case 4: verAgendaGeral(cl, sessao); break;
            case 5: verMinhaAgenda(cl, sessao); break;
            case 6: registrarClinico(cl, sessao, true); break;
            case 7: registrarClinico(cl, sessao, false); break;
            case 8: lerClinico(cl, sessao, true); break;
            case 9: lerClinico(cl, sessao, false); break;
            case 0: return;
            default: std::cout << "  Opcao invalida.\n";
        }
    }
}

}  // namespace

int main() {
    // Carga inicial (a gestao de usuarios esta fora do escopo desta sprint)
    const Usuario recepcionista(1, "Ana Lima", Perfil::Recepcionista);

    const std::vector<Medico> medicos = {
        Medico(4, "Dr. Marcos", "Seg a Sex, 8h-12h"),
        Medico(5, "Dra. Helena", "Seg a Sex, 13h-18h"),
    };

   auto repo = FabricaRepositorio::criarRepositorio();
    auto servicoPacientes = FabricaServicos::criarServicoPacientes(*repo);
    auto servicoAgenda = FabricaServicos::criarServicoAgenda(*repo);
    auto servicoHistorico = FabricaServicos::criarServicoHistorico(*repo);
    Clinica clinica{*servicoPacientes, *servicoAgenda, *servicoHistorico, medicos};

    try {
        while (true) {
            std::cout << "\n=== HealthSync - Gestao de Consultas ===\n"
                      << "Entrar como:\n"
                      << " 1 - " << recepcionista.getNome() << " (Recepcionista)\n";
            for (std::size_t i = 0; i < medicos.size(); ++i) {
                std::cout << " " << i + 2 << " - " << medicos[i].getNome() << " (Medico)\n";
            }
            std::cout << " 0 - Sair\n\n";

            const int opcao = lerInteiro("Opcao: ");
            if (opcao == 0) break;
            if (opcao == 1) {
                menuPrincipal(clinica, Sessao(recepcionista));
            } else if (opcao >= 2 && opcao < static_cast<int>(medicos.size()) + 2) {
                menuPrincipal(clinica, Sessao(medicos[opcao - 2]));
            } else {
                std::cout << "  Opcao invalida.\n";
            }
        }
    } catch (const FimDeEntrada&) {
        std::cout << "\n";
    }
    std::cout << "Ate logo!\n";
    return 0;
}
