#ifndef REPGEN_H
#define REPGEN_H

#include "Consulta.h"
#include "DataHora.h"
#include "ErroHealthSync.h"
#include "IRepositorio.h"
#include "Paciente.h"
#include <cstddef>
#include <expected>
#include <mutex>
#include <optional>
#include <vector>

// -----------------------------------------------------------------------------
// RepGen: repositorio em memoria. As operacoes de escrita sao atomicas (mutex),
// simulando a transacao ACID usada para impedir conflitos de horario.
// -----------------------------------------------------------------------------
class RepGen : public IRepositorio {
public:
    RepGen();
    RepGen(const RepGen& outro);
    RepGen& operator=(const RepGen& outro);
    ~RepGen() override;

    // atribui id e grava; CpfDuplicado se o CPF ja existe
    std::expected<Paciente, ErroHealthSync> inserirPaciente(const Paciente& p) override;

    // verifica o conflito (medico + horario) e grava na MESMA secao critica
    std::expected<Consulta, ErroHealthSync> inserirConsultaSeLivre(
        const Consulta& c) override;

    std::optional<Paciente> buscarPaciente(int id) const override;
    std::vector<Paciente> listarPacientes() const override;

    std::optional<Consulta> buscarConsulta(int id) const override;
    bool atualizarConsulta(const Consulta& c) override;
    std::vector<Consulta> listarConsultasDoDia(const DataHora& dia) const override;

    std::size_t totalPacientes() const override;
    std::size_t totalConsultas() const override;

private:
    mutable std::mutex mtx_;
    std::vector<Paciente> pacientes_;
    std::vector<Consulta> consultas_;
    int proximoIdPaciente_;
    int proximoIdConsulta_;
};

#endif  // REPGEN_H