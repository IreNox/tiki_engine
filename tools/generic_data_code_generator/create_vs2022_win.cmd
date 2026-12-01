@echo off
..\..\build_tools\tiki_build\premake_tb.exe --to=build vs2022
if errorlevel 1 goto error
goto exit

:error
pause

:exit
