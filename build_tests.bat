@echo off
g++ -std=c++17 -Wall -Wextra Graph.cpp GraphAlgorithms.cpp Validator.cpp LevelManager.cpp test_main.cpp -o run_tests.exe
run_tests.exe
pause
