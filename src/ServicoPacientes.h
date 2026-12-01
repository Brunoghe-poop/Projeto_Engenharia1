#ifndef SERVICOPACIENTES_H
#define SERVICOPACIENTES_H

#include "DadosPaciente.h"
#include "ErroHealthSync.h"
#include "IRepositorio.h"
#include "IServicoPacientes.h"
#include "Paciente.h"
#include "Sessao.h"
#include <expected>
#include <optional>
#include <vector>

class ServicoPacientes : public IServicoPacientes {
public:
    ServicoPacientes();
    explicit ServicoPacientes(IRepositorio& repo);
    ServicoPacientes(const ServicoPacientes& outro);
    ServicoPacientes& operator=(const ServicoPacientes& outro);
    ~ServicoPacientes() override;

    // CASO-01. Devolve false e registra o motivo em getUltimoErro()
    bool cadastrar(const DadosPaciente& dados, Paciente& criado,
                   const Sessao& sessao) override;
    // Consultas de pacientes (mesma permissao da recepcao)
    std::expected<Paciente, ErroHealthSync> buscarPorId(int id, const Sessao& sessao) override;
    std::expected<std::vector<Paciente>, ErroHealthSync> listar(const Sessao& sessao) override;

    std::optional<ErroHealthSync> getUltimoErro() const override;

private:
    IRepositorio* repo_;
    std::optional<ErroHealthSync> ultimoErro_;
};

#endif  // SERVICOPACIENTES_H