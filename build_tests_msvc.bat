@echo off
cl /std:c++17 /EHsc Graph.cpp GraphAlgorithms.cpp Validator.cpp LevelManager.cpp test_main.cpp /Fe:run_tests.exe
run_tests.exe
pause
