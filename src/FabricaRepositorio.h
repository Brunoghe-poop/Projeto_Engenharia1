#ifndef FABRICAREPOSITORIO_H
#define FABRICAREPOSITORIO_H

#include "IRepositorio.h"
#include <memory>

class FabricaRepositorio {
public:
    static std::unique_ptr<IRepositorio> criarRepositorio();
};

#endif  // FABRICAREPOSITORIO_H