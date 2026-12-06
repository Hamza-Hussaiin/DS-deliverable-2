@echo off
set SFML_DIR=D:\Downloads\SFML-2.6.1-windows-vc17-64-bit\SFML-2.6.1
cl /std:c++17 /EHsc /MD /I"%SFML_DIR%\include" main.cpp Game.cpp Renderer.cpp StatePanel.cpp Graph.cpp GraphAlgorithms.cpp Validator.cpp LevelManager.cpp /link /LIBPATH:"%SFML_DIR%\lib" sfml-graphics.lib sfml-window.lib sfml-system.lib sfml-audio.lib /OUT:VaultHeist2.exe
echo.
echo Run this file from Developer Command Prompt for VS, or from the VS Code terminal after loading the VS developer environment.
echo If the build worked, copy all dll files from %SFML_DIR%\bin next to VaultHeist2.exe and run it.
pause
