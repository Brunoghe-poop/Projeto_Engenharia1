#include "ServicoHistorico.h"

ServicoHistorico::ServicoHistorico() : repo_(nullptr), ultimoErro_() {}
ServicoHistorico::ServicoHistorico(IRepositorio& repo) : repo_(&repo), ultimoErro_() {}

ServicoHistorico::ServicoHistorico(const ServicoHistorico& outro)
    : repo_(outro.repo_), ultimoErro_(outro.ultimoErro_) {}

ServicoHistorico& ServicoHistorico::operator=(const ServicoHistorico& outro) {
    if (this != &outro) {
        repo_ = outro.repo_;
        ultimoErro_ = outro.ultimoErro_;
    }
    return *this;
}

ServicoHistorico::~ServicoHistorico() {}

bool ServicoHistorico::registrarDiagnostico(int idConsulta, const std::string& texto,
                                            const Sessao& sessao) {
    return registrar(idConsulta, texto, sessao, true);
}

bool ServicoHistorico::registrarPrescricao(int idConsulta, const std::string& texto,
                                           const Sessao& sessao) {
    return registrar(idConsulta, texto, sessao, false);
}

std::expected<std::string, ErroHealthSync> ServicoHistorico::consultarDiagnostico(
    int idConsulta, const Sessao& sessao) {
    return consultar(idConsulta, sessao, true);
}

std::expected<std::string, ErroHealthSync> ServicoHistorico::consultarPrescricao(
    int idConsulta, const Sessao& sessao) {
    return consultar(idConsulta, sessao, false);
}

std::optional<ErroHealthSync> ServicoHistorico::getUltimoErro() const {
    return ultimoErro_;
}

bool ServicoHistorico::registrar(int idConsulta, const std::string& texto,
                                 const Sessao& sessao, bool ehDiagnostico) {
    ultimoErro_.reset();
    IRepositorio& repo = IRepositorio::exigir(repo_);

    // perfil verificado ANTES da busca: nao revela se a consulta existe
    if (sessao.getPerfil() != Perfil::Medico) {
        ultimoErro_ = ErroHealthSync::AcessoNegado;
        return false;
    }
    std::optional<Consulta> consulta = repo.buscarConsulta(idConsulta);
    if (!consulta) {
        ultimoErro_ = ErroHealthSync::NaoEncontrado;
        return false;
    }
    if (consulta->getMedico().getId() != sessao.getIdUsuario()) {  // CA-04.1
        ultimoErro_ = ErroHealthSync::AcessoNegado;
        return false;
    }
    if (texto.empty()) {
        ultimoErro_ = ErroHealthSync::DadosInvalidos;
        return false;
    }

    RegistroClinico& registro = consulta->obterOuCriarRegistro();
    if (ehDiagnostico) registro.setDiagnostico(texto);
    else registro.setPrescricao(texto);

    return repo.atualizarConsulta(*consulta);
}

std::expected<std::string, ErroHealthSync> ServicoHistorico::consultar(
    int idConsulta, const Sessao& sessao, bool ehDiagnostico) {
    IRepositorio& repo = IRepositorio::exigir(repo_);

    if (sessao.getPerfil() != Perfil::Medico) {  // CA-04.2
        return std::unexpected(ErroHealthSync::AcessoNegado);
    }
    std::optional<Consulta> consulta = repo.buscarConsulta(idConsulta);
    if (!consulta) return std::unexpected(ErroHealthSync::NaoEncontrado);
    if (consulta->getMedico().getId() != sessao.getIdUsuario()) {
        return std::unexpected(ErroHealthSync::AcessoNegado);
    }

    const RegistroClinico* registro = consulta->getRegistro();
    if (registro == nullptr) return std::unexpected(ErroHealthSync::NaoEncontrado);

    const std::string& texto =
        ehDiagnostico ? registro->getDiagnostico() : registro->getPrescricao();
    if (texto.empty()) return std::unexpected(ErroHealthSync::NaoEncontrado);
    return texto;
}