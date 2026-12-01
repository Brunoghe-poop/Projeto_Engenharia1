CXX = g++
CFLAGS = -Wall -Wextra -std=c++23 -fPIC -Isrc
LDFLAGS = -Lbin -Wl,-rpath,'$$ORIGIN'

MODEL_SRC = src/Consulta.cpp src/DadosPaciente.cpp src/DataHora.cpp \
            src/ErroHealthSync.cpp src/Medico.cpp src/Paciente.cpp \
            src/Perfil.cpp src/RegistroClinico.cpp src/Sessao.cpp \
            src/StatusConsulta.cpp src/Usuario.cpp

REPO_SRC = src/RepGen.cpp src/FabricaRepositorio.cpp

SERVICE_SRC = src/ServicoAgenda.cpp src/ServicoHistorico.cpp \
              src/ServicoPacientes.cpp src/FabricaServicos.cpp

UNIT_SRC = $(wildcard test/unit/*.cpp)
FUNC_SRC = $(wildcard test/funcional/*.cpp)

all: bin/healthsync bin/unit_tests bin/funcional_tests

bin/libhs_model.so: $(MODEL_SRC)
	mkdir -p bin
	$(CXX) $(CFLAGS) -shared $^ -o $@

bin/libhs_repo.so: $(REPO_SRC) bin/libhs_model.so
	$(CXX) $(CFLAGS) -shared $(REPO_SRC) $(LDFLAGS) -lhs_model -o $@

bin/libhs_service.so: $(SERVICE_SRC) bin/libhs_model.so
	$(CXX) $(CFLAGS) -shared $(SERVICE_SRC) $(LDFLAGS) -lhs_model -o $@

bin/healthsync: src/main.cpp bin/libhs_service.so bin/libhs_repo.so bin/libhs_model.so
	$(CXX) $(CFLAGS) src/main.cpp $(LDFLAGS) -lhs_service -lhs_repo -lhs_model -o $@

bin/funcional_tests: $(FUNC_SRC) bin/libhs_service.so bin/libhs_repo.so bin/libhs_model.so
	$(CXX) $(CFLAGS) $(FUNC_SRC) $(LDFLAGS) -lhs_service -lhs_repo -lhs_model -o $@

bin/unit_tests: $(UNIT_SRC) bin/libhs_service.so bin/libhs_repo.so bin/libhs_model.so
	$(CXX) $(CFLAGS) $(UNIT_SRC) $(LDFLAGS) -lhs_service -lhs_repo -lhs_model -o $@

run: bin/healthsync
	./bin/healthsync

unit: bin/unit_tests
	./bin/unit_tests

funcional: bin/funcional_tests
	./bin/funcional_tests

tests: unit funcional

clean:
	rm -f bin/*