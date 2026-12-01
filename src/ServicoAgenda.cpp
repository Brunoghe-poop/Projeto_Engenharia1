#include "ServicoAgenda.h"

#include <algorithm>

ServicoAgenda::ServicoAgenda() : repo_(nullptr) {}
ServicoAgenda::ServicoAgenda(IRepositorio& repo) : repo_(&repo) {}
ServicoAgenda::ServicoAgenda(const ServicoAgenda& outro) : repo_(outro.repo_) {}

ServicoAgenda& ServicoAgenda::operator=(const ServicoAgenda& outro) {
    if (this != &outro) repo_ = outro.repo_;
    return *this;
}

ServicoAgenda::~ServicoAgenda() {}

std::expected<Consulta, ErroHealthSync> ServicoAgenda::agendarConsulta(
    const Paciente& paciente, const Medico& medico, const DataHora& horario,
    const Sessao& sessao) {
    IRepositorio& repo = IRepositorio::exigir(repo_);

    if (!temPermissaoRecepcao(sessao.getPerfil())) {
        return std::unexpected(ErroHealthSync::AcessoNegado);
    }
    if (paciente.getId() <= 0 || medico.getId() <= 0 || !horario.ehValida() ||
        horario.ehPassado()) {
        return std::unexpected(ErroHealthSync::DadosInvalidos);  // CA-02.3
    }
    return repo.inserirConsultaSeLivre(Consulta(paciente, medico, horario));
}

std::expected<std::vector<Consulta>, ErroHealthSync> ServicoAgenda::consultarAgenda(
    const DataHora& dia, const Sessao& sessao) {
    IRepositorio& repo = IRepositorio::exigir(repo_);

    if (!temPermissaoRecepcao(sessao.getPerfil())) {
        return std::unexpected(ErroHealthSync::AcessoNegado);
    }
    if (!dia.ehValida()) {
        return std::unexpected(ErroHealthSync::DadosInvalidos);
    }

    std::vector<Consulta> agenda;
    for (const Consulta& c : repo.listarConsultasDoDia(dia)) {
        if (c.getStatus() != StatusConsulta::Cancelada) agenda.push_back(c);  // CA-03.2
    }
    std::sort(agenda.begin(), agenda.end(),
              [](const Consulta& a, const Consulta& b) {
                  return a.getDataHora() < b.getDataHora();
              });
    return agenda;
}

std::expected<std::vector<Consulta>, ErroHealthSync> ServicoAgenda::consultarAgendaDoMedico(
    const DataHora& dia, const Sessao& sessao) {
    IRepositorio& repo = IRepositorio::exigir(repo_);

    if (sessao.getPerfil() != Perfil::Medico) {
        return std::unexpected(ErroHealthSync::AcessoNegado);
    }
    if (!dia.ehValida()) {
        return std::unexpected(ErroHealthSync::DadosInvalidos);
    }

    std::vector<Consulta> agenda;
    for (const Consulta& c : repo.listarConsultasDoDia(dia)) {
        if (c.getStatus() != StatusConsulta::Cancelada &&
            c.getMedico().getId() == sessao.getIdUsuario()) {
            agenda.push_back(c);
        }
    }
    std::sort(agenda.begin(), agenda.end(),
              [](const Consulta& a, const Consulta& b) {
                  return a.getDataHora() < b.getDataHora();
              });
    return agenda;
}