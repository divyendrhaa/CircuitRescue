param([switch]$Test)
$ErrorActionPreference = 'Stop'
Push-Location -LiteralPath $PSScriptRoot
try {
    $gpp = 'D:\apps\CodeBlocks\MinGW\bin\g++.exe'
    if ($env:CXX) { $gpp = $env:CXX }
    elseif (!(Test-Path -LiteralPath $gpp)) {
        $gpp = (Get-Command g++.exe -ErrorAction SilentlyContinue).Source
    }
    if (!$gpp -or !(Test-Path -LiteralPath $gpp)) { throw 'Set CXX to the full path of your MinGW g++.exe, or use the packaged EXE.' }
    $env:Path = (Split-Path -Parent $gpp) + ';' + $env:Path
    $version = & $gpp -dumpversion
    if ($LASTEXITCODE -ne 0 -or [int]($version.Split('.')[0]) -lt 7) { throw 'Use MinGW-w64 GCC 7 or newer with C++17 support.' }
    Write-Host "Building with $gpp (GCC $version)"
    New-Item -ItemType Directory -Force -Path bin | Out-Null
    $flags = @('-std=c++17','-Wall','-Wextra','-O2','-static')
    if ($Test) {
        & $gpp @flags src/core.cpp src/solver.cpp tests/test.cpp -o bin/Tests.exe
        if ($LASTEXITCODE -ne 0) { throw 'Test build failed.' }
        & .\bin\Tests.exe
        if ($LASTEXITCODE -ne 0) { throw 'Tests failed.' }
    } else {
        & $gpp @flags -s -mwindows src/core.cpp src/solver.cpp src/ui.cpp src/board.cpp src/report.cpp src/main.cpp -o bin/CircuitClash-new.exe -lgdiplus -lgdi32 -luser32
        if ($LASTEXITCODE -ne 0) { throw 'Build failed. Compiler messages are above. The existing game has been kept.' }
        Move-Item -Force -LiteralPath bin/CircuitClash-new.exe -Destination bin/CircuitClash.exe
        Write-Host 'Ready: bin\CircuitClash.exe'
    }
} finally { Pop-Location }
