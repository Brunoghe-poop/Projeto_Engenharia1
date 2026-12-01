#ifndef ISERVICOHISTORICO_H
#define ISERVICOHISTORICO_H

#include "ErroHealthSync.h"
#include "Sessao.h"
#include <expected>
#include <optional>
#include <string>

class IServicoHistorico {
public:
    virtual ~IServicoHistorico() = default;

    virtual bool registrarDiagnostico(int idConsulta, const std::string& texto,
                                      const Sessao& sessao) = 0;
    virtual bool registrarPrescricao(int idConsulta, const std::string& texto,
                                     const Sessao& sessao) = 0;

    virtual std::expected<std::string, ErroHealthSync> consultarDiagnostico(
        int idConsulta, const Sessao& sessao) = 0;
    virtual std::expected<std::string, ErroHealthSync> consultarPrescricao(
        int idConsulta, const Sessao& sessao) = 0;

    virtual std::optional<ErroHealthSync> getUltimoErro() const = 0;
};

#endif  // ISERVICOHISTORICO_H