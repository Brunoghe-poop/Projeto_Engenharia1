#ifndef FABRICASERVICOS_H
#define FABRICASERVICOS_H

#include "IRepositorio.h"
#include "IServicoAgenda.h"
#include "IServicoHistorico.h"
#include "IServicoPacientes.h"
#include <memory>

class FabricaServicos {
public:
    static std::unique_ptr<IServicoPacientes> criarServicoPacientes(IRepositorio& repo);
    static std::unique_ptr<IServicoAgenda> criarServicoAgenda(IRepositorio& repo);
    static std::unique_ptr<IServicoHistorico> criarServicoHistorico(IRepositorio& repo);
};

#endif  // FABRICASERVICOS_H