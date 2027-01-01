@echo off
setlocal
title Circuit Clash
pushd "%~dp0" || goto fail
for %%F in (assets\plan.png src\core.h src\core.cpp src\solver.cpp src\main.cpp src\match.h src\history.h src\ui.h src\report.cpp src\board.cpp src\draw.h src\ui.cpp bin\CircuitClash.exe) do (
  if not exist "%%F" (
    echo Missing %%F. Merge all four contributions and pull the latest main branch.
    goto fail
  )
)
echo Starting Circuit Clash. This window will close when the game exits.
start "" /wait "bin\CircuitClash.exe"
if errorlevel 1 goto fail
popd
exit /b 0
:fail
echo Unable to start the game. Check README.md for the build steps.
pause
exit /b 1
