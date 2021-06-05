cmake_minimum_required(VERSION 3.15)
project(SemestralWork)

set(CMAKE_CXX_STANDARD 17)

add_executable(SemestralWork src/main.cpp src/CApplication.cpp src/CApplication.h src/CHandler.cpp src/CHandler.h src/CLoader.cpp src/CLoader.h src/ECommand.h src/CExpression.cpp src/CExpression.h src/EOperation.h src/CMatrix.cpp src/CMatrix.h src/CVariableMat.cpp src/CVariableMat.h src/CSparseMat.cpp src/CSparseMat.h src/CDenseMat.cpp src/CDenseMat.h src/CCalculator.cpp src/CCalculator.h)