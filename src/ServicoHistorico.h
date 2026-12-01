#ifndef SERVICOHISTORICO_H
#define SERVICOHISTORICO_H

#include "ErroHealthSync.h"
#include "IRepositorio.h"
#include "IServicoHistorico.h"
#include "Sessao.h"
#include <expected>
#include <optional>
#include <string>

class ServicoHistorico : public IServicoHistorico {
public:
    ServicoHistorico();
    explicit ServicoHistorico(IRepositorio& repo);
    ServicoHistorico(const ServicoHistorico& outro);
    ServicoHistorico& operator=(const ServicoHistorico& outro);
    ~ServicoHistorico() override;

    // CASO-04 e CASO-05: apenas o medico vinculado a consulta
    bool registrarDiagnostico(int idConsulta, const std::string& texto,
                              const Sessao& sessao) override;
    bool registrarPrescricao(int idConsulta, const std::string& texto,
                             const Sessao& sessao) override;

    // Sigilo clinico: administrativos recebem AcessoNegado
    std::expected<std::string, ErroHealthSync> consultarDiagnostico(
        int idConsulta, const Sessao& sessao) override;
    std::expected<std::string, ErroHealthSync> consultarPrescricao(
        int idConsulta, const Sessao& sessao) override;

    std::optional<ErroHealthSync> getUltimoErro() const override;

private:
    bool registrar(int idConsulta, const std::string& texto,
                   const Sessao& sessao, bool ehDiagnostico);
    std::expected<std::string, ErroHealthSync> consultar(
        int idConsulta, const Sessao& sessao, bool ehDiagnostico);

    IRepositorio* repo_;
    std::optional<ErroHealthSync> ultimoErro_;
};

#endif  // SERVICOHISTORICO_H