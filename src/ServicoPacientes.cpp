#include "ServicoPacientes.h"

ServicoPacientes::ServicoPacientes() : repo_(nullptr), ultimoErro_() {}
ServicoPacientes::ServicoPacientes(IRepositorio& repo) : repo_(&repo), ultimoErro_() {}

ServicoPacientes::ServicoPacientes(const ServicoPacientes& outro)
    : repo_(outro.repo_), ultimoErro_(outro.ultimoErro_) {}

ServicoPacientes& ServicoPacientes::operator=(const ServicoPacientes& outro) {
    if (this != &outro) {
        repo_ = outro.repo_;  // ponteiro nao proprietario: copia rasa
        ultimoErro_ = outro.ultimoErro_;
    }
    return *this;
}

ServicoPacientes::~ServicoPacientes() {}  // nao e dono do repositorio

bool ServicoPacientes::cadastrar(const DadosPaciente& dados, Paciente& criado,
                                 const Sessao& sessao) {
    ultimoErro_.reset();
    IRepositorio& repo = IRepositorio::exigir(repo_);

    if (!temPermissaoRecepcao(sessao.getPerfil())) {
        ultimoErro_ = ErroHealthSync::AcessoNegado;
        return false;
    }
    if (dados.getNome().empty() || Paciente::normalizarCpf(dados.getCpf()).size() != 11) {
        ultimoErro_ = ErroHealthSync::DadosInvalidos;
        return false;
    }

    auto resultado = repo.inserirPaciente(
        Paciente(0, dados.getNome(), dados.getCpf(), dados.getTelefone()));
    if (!resultado) {
        ultimoErro_ = resultado.error();
        return false;
    }
    criado = *resultado;
    return true;
}

std::optional<ErroHealthSync> ServicoPacientes::getUltimoErro() const {
    return ultimoErro_;
}

std::expected<Paciente, ErroHealthSync> ServicoPacientes::buscarPorId(
    int id, const Sessao& sessao) {
    IRepositorio& repo = IRepositorio::exigir(repo_);
    if (!temPermissaoRecepcao(sessao.getPerfil())) {
        return std::unexpected(ErroHealthSync::AcessoNegado);
    }
    std::optional<Paciente> p = repo.buscarPaciente(id);
    if (!p) return std::unexpected(ErroHealthSync::NaoEncontrado);
    return *p;
}

std::expected<std::vector<Paciente>, ErroHealthSync> ServicoPacientes::listar(
    const Sessao& sessao) {
    IRepositorio& repo = IRepositorio::exigir(repo_);
    if (!temPermissaoRecepcao(sessao.getPerfil())) {
        return std::unexpected(ErroHealthSync::AcessoNegado);
    }
    return repo.listarPacientes();
}