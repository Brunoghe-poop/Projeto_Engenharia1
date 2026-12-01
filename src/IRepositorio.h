#ifndef IREPOSITORIO_H
#define IREPOSITORIO_H

#include "Consulta.h"
#include "DataHora.h"
#include "ErroHealthSync.h"
#include "Paciente.h"
#include <cstddef>
#include <expected>
#include <optional>
#include <stdexcept>
#include <vector>

class IRepositorio {
public:
    virtual ~IRepositorio() = default;

    virtual std::expected<Paciente, ErroHealthSync> inserirPaciente(const Paciente& p) = 0;
    virtual std::expected<Consulta, ErroHealthSync> inserirConsultaSeLivre(const Consulta& c) = 0;

    virtual std::optional<Paciente> buscarPaciente(int id) const = 0;
    virtual std::vector<Paciente> listarPacientes() const = 0;

    virtual std::optional<Consulta> buscarConsulta(int id) const = 0;
    virtual bool atualizarConsulta(const Consulta& c) = 0;
    virtual std::vector<Consulta> listarConsultasDoDia(const DataHora& dia) const = 0;

    virtual std::size_t totalPacientes() const = 0;
    virtual std::size_t totalConsultas() const = 0;

    static IRepositorio& exigir(IRepositorio* repo) {
        if (repo == nullptr) {
            throw std::runtime_error("Servico sem repositorio associado");
        }
        return *repo;
    }
};

#endif  // IREPOSITORIO_H