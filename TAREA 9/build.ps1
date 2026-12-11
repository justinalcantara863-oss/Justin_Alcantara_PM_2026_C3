$ErrorActionPreference = 'Stop'

$root = $PSScriptRoot
$mingwBin = 'C:\Program Files\CodeBlocks\MinGW\bin'
$gcc = Join-Path $mingwBin 'gcc.exe'
$dlltool = Join-Path $mingwBin 'dlltool.exe'
$ncursesDll = Join-Path $mingwBin 'libncurses6.dll'
$build = Join-Path $root 'build'
$deps = Join-Path $root 'deps\ncurses'
$importLibrary = Join-Path $build 'libncurses6.a'

foreach ($required in @($gcc, $dlltool, $ncursesDll)) {
    if (-not (Test-Path -LiteralPath $required)) {
        throw "No se encontró $required. Instala Code::Blocks con MinGW y ncurses."
    }
}

New-Item -ItemType Directory -Path $build -Force | Out-Null
$env:PATH = "$mingwBin;$env:PATH"

& $dlltool --input-def (Join-Path $deps 'libncurses6.def') `
    --dllname 'libncurses6.dll' --output-lib $importLibrary
if ($LASTEXITCODE -ne 0) { throw 'No se pudo preparar la biblioteca ncurses para MinGW.' }

$flags = @('-std=c11', '-Wall', '-Wextra', '-Wpedantic', '-Werror')
$pongSource = Join-Path $root 'ping_pong\src'
$pongTests = Join-Path $root 'ping_pong\tests\test_pong.c'
$chessSource = Join-Path $root 'ajedrez\src'
$chessTests = Join-Path $root 'ajedrez\tests\test_chess.c'

& $gcc @flags "-I$pongSource" `
    (Join-Path $pongSource 'pong.c') $pongTests `
    '-o' (Join-Path $build 'test_pong.exe')
if ($LASTEXITCODE -ne 0) { throw 'Falló la compilación de las pruebas de ping pong.' }
& (Join-Path $build 'test_pong.exe')
if ($LASTEXITCODE -ne 0) { throw 'Fallaron las pruebas de ping pong.' }
Write-Host 'Ping pong: pruebas correctas.'

& $gcc @flags "-I$chessSource" `
    (Join-Path $chessSource 'chess.c') $chessTests `
    '-o' (Join-Path $build 'test_chess.exe')
if ($LASTEXITCODE -ne 0) { throw 'Falló la compilación de las pruebas de ajedrez.' }
& (Join-Path $build 'test_chess.exe')
if ($LASTEXITCODE -ne 0) { throw 'Fallaron las pruebas de ajedrez.' }
Write-Host 'Ajedrez: pruebas correctas.'

& $gcc @flags "-I$deps" "-I$pongSource" `
    (Join-Path $pongSource 'pong.c') (Join-Path $pongSource 'main.c') `
    $importLibrary '-o' (Join-Path $build 'ping_pong.exe')
if ($LASTEXITCODE -ne 0) { throw 'Falló la compilación del juego de ping pong.' }

& $gcc @flags "-I$deps" "-I$chessSource" `
    (Join-Path $chessSource 'chess.c') (Join-Path $chessSource 'main.c') `
    $importLibrary '-o' (Join-Path $build 'ajedrez.exe')
if ($LASTEXITCODE -ne 0) { throw 'Falló la compilación del juego de ajedrez.' }

Write-Host 'Ambos juegos compilaron. Ejecuta .\build\ping_pong.exe o .\build\ajedrez.exe.'
