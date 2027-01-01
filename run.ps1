$ErrorActionPreference = 'Stop'
$game = Join-Path $PSScriptRoot 'bin\CircuitClash.exe'
if (!(Test-Path -LiteralPath $game)) { & "$PSScriptRoot\build.ps1" }
$p = Start-Process -FilePath $game -WorkingDirectory $PSScriptRoot -Wait -PassThru
if ($p.ExitCode -ne 0) { throw "Circuit Clash exited with code $($p.ExitCode). Check the extracted folder." }
