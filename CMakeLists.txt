cmake_minimum_required(VERSION 4.1)
project(Perceptron)

set(CMAKE_CXX_STANDARD 20)

add_executable(Perceptron main.cpp
        perceptron.cpp
        perceptron.h
        cmake-build-debug/FigureCreator.cpp
        cmake-build-debug/FigureCreator.h)
