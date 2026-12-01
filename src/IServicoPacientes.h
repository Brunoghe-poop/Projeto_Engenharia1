// src/IServicoPacientes.h
#ifndef ISERVICOPACIENTES_H
#define ISERVICOPACIENTES_H

#include "DadosPaciente.h"
#include "ErroHealthSync.h"
#include "Paciente.h"
#include "Sessao.h"
#include <expected>
#include <optional>
#include <vector>

class IServicoPacientes {
public:
    virtual ~IServicoPacientes() = default;

    virtual bool cadastrar(const DadosPaciente& dados, Paciente& criado,
                           const Sessao& sessao) = 0;
    virtual std::expected<Paciente, ErroHealthSync> buscarPorId(int id, const Sessao& sessao) = 0;
    virtual std::expected<std::vector<Paciente>, ErroHealthSync> listar(const Sessao& sessao) = 0;
    virtual std::optional<ErroHealthSync> getUltimoErro() const = 0;
};

#endif  // ISERVICOPACIENTES_H