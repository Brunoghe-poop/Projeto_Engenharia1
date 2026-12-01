#ifndef SERVICOAGENDA_H
#define SERVICOAGENDA_H

#include "Consulta.h"
#include "DataHora.h"
#include "ErroHealthSync.h"
#include "IRepositorio.h"
#include "IServicoAgenda.h"
#include "Medico.h"
#include "Paciente.h"
#include "Sessao.h"
#include <expected>
#include <vector>

class ServicoAgenda : public IServicoAgenda {
public:
    ServicoAgenda();
    explicit ServicoAgenda(IRepositorio& repo);
    ServicoAgenda(const ServicoAgenda& outro);
    ServicoAgenda& operator=(const ServicoAgenda& outro);
    ~ServicoAgenda() override;

    // CASO-02
    std::expected<Consulta, ErroHealthSync> agendarConsulta(
        const Paciente& paciente, const Medico& medico, const DataHora& horario,
        const Sessao& sessao) override;

    // CASO-03 (consultas canceladas nao sao devolvidas)
    std::expected<std::vector<Consulta>, ErroHealthSync> consultarAgenda(
        const DataHora& dia, const Sessao& sessao) override;

    // Agenda individual do medico logado (so o proprio medico, sem dados clinicos)
    std::expected<std::vector<Consulta>, ErroHealthSync> consultarAgendaDoMedico(
        const DataHora& dia, const Sessao& sessao) override;

private:
    IRepositorio* repo_;
};

#endif  // SERVICOAGENDA_H