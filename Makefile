#Project: 	Matrix Calculator
#autor:		Martin Rajdl rajdlma1

PROGRAM = rajdlma1
SAVEFILE = savefile.dat
DOC = doc


CXX = g++
CXX_FLAGS = -std=c++17 -Wall -pedantic -Wextra


MKDIR = mkdir -p
BUILD_DIR = build


all: compile doc run

compile: $(PROGRAM)

run: $(PROGRAM)
	./$(PROGRAM)

.PHONY: doc
 doc:
	doxygen

clean:
	rm -rf $(PROGRAM) $(BUILD_DIR) $(SAVEFILE) $(DOC)


$(PROGRAM): $(BUILD_DIR)/main.o $(BUILD_DIR)/CApplication.o $(BUILD_DIR)/CHandler.o $(BUILD_DIR)/CLoader.o $(BUILD_DIR)/CExpression.o $(BUILD_DIR)/CCalculator.o $(BUILD_DIR)/CDenseMat.o $(BUILD_DIR)/CSparseMat.o
	$(CXX) $(CXX_FLAGS) $^ -o $@


$(BUILD_DIR)/%.o: src/%.cpp
	$(MKDIR) $(BUILD_DIR)
	$(CXX) $(CXX_FLAGS) $< -c -o $@


#Dependencies
$(BUILD_DIR)/CApplication.o: src/CApplication.cpp src/CApplication.h src/CHandler.h \
 src/CLoader.h src/ECommand.h src/CMatrix.h src/CExpression.h \
 src/CCalculator.h src/EOperation.h
$(BUILD_DIR)/CCalculator.o: src/CCalculator.cpp src/CCalculator.h src/CMatrix.h
$(BUILD_DIR)/CDenseMat.o: src/CDenseMat.cpp src/CDenseMat.h src/CMatrix.h
$(BUILD_DIR)/CExpression.o: src/CExpression.cpp src/CExpression.h src/CMatrix.h \
 src/CCalculator.h src/EOperation.h
$(BUILD_DIR)/CHandler.o: src/CHandler.cpp src/CHandler.h src/CLoader.h src/ECommand.h \
 src/CMatrix.h src/CExpression.h src/CCalculator.h src/EOperation.h
$(BUILD_DIR)/CLoader.o: src/CLoader.cpp src/CLoader.h src/ECommand.h
$(BUILD_DIR)/CMatrix.o: src/CMatrix.h
$(BUILD_DIR)/CSparseMat.o: src/CSparseMat.cpp src/CSparseMat.h src/CMatrix.h
$(BUILD_DIR)/main.o: src/main.cpp src/CApplication.h src/CHandler.h src/CLoader.h \
 src/ECommand.h src/CMatrix.h src/CExpression.h src/CCalculator.h \
 src/EOperation.h
