#include "FabricaServicos.h"
#include "ServicoAgenda.h"
#include "ServicoHistorico.h"
#include "ServicoPacientes.h"

std::unique_ptr<IServicoPacientes> FabricaServicos::criarServicoPacientes(IRepositorio& repo) {
    return std::make_unique<ServicoPacientes>(repo);
}

std::unique_ptr<IServicoAgenda> FabricaServicos::criarServicoAgenda(IRepositorio& repo) {
    return std::make_unique<ServicoAgenda>(repo);
}

std::unique_ptr<IServicoHistorico> FabricaServicos::criarServicoHistorico(IRepositorio& repo) {
    return std::make_unique<ServicoHistorico>(repo);
}
