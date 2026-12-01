#include "FabricaRepositorio.h"
#include "RepGen.h"

std::unique_ptr<IRepositorio> FabricaRepositorio::criarRepositorio() {
    return std::make_unique<RepGen>();
}
