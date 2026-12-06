@echo off
set SFML_DIR=C:\SFML
g++ -std=c++17 -Wall -Wextra -I"%SFML_DIR%\include" main.cpp Game.cpp Renderer.cpp StatePanel.cpp Graph.cpp GraphAlgorithms.cpp Validator.cpp LevelManager.cpp -o VaultHeist2.exe -L"%SFML_DIR%\lib" -lsfml-graphics -lsfml-window -lsfml-system
echo.
echo If the build worked, VaultHeist2.exe is ready.
echo Copy font.ttf into assets and copy the SFML dll files next to the exe, then run it.
pause
