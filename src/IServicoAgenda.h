// src/IServicoAgenda.h
#ifndef ISERVICOAGENDA_H
#define ISERVICOAGENDA_H

#include "Consulta.h"
#include "DataHora.h"
#include "ErroHealthSync.h"
#include "Medico.h"
#include "Paciente.h"
#include "Sessao.h"
#include <expected>
#include <vector>

class IServicoAgenda {
public:
    virtual ~IServicoAgenda() = default;

    virtual std::expected<Consulta, ErroHealthSync> agendarConsulta(
        const Paciente& paciente, const Medico& medico, const DataHora& horario,
        const Sessao& sessao) = 0;

    virtual std::expected<std::vector<Consulta>, ErroHealthSync> consultarAgenda(
        const DataHora& dia, const Sessao& sessao) = 0;

    virtual std::expected<std::vector<Consulta>, ErroHealthSync> consultarAgendaDoMedico(
        const DataHora& dia, const Sessao& sessao) = 0;
};

#endif  // ISERVICOAGENDA_H