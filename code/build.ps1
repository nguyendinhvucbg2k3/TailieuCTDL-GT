# Script bien dich & chay test tu dong cho Windows (ho tro gcc, clang, MSVC cl)
param(
    [ValidateSet("all", "app", "test", "run", "clean")]
    [string]$Target = "all"
)

$ErrorActionPreference = "Stop"
$Root = Split-Path -Parent $MyInvocation.MyCommand.Path
$BuildDir = Join-Path $Root "build"

if ($Target -eq "clean") {
    if (Test-Path $BuildDir) { Remove-Item -Recurse -Force $BuildDir }
    Write-Host "Da xoa thu muc build/." -ForegroundColor Green
    exit 0
}

if (-not (Test-Path $BuildDir)) {
    New-Item -ItemType Directory -Path $BuildDir | Out-Null
}

$CoreSrc = @(
    (Join-Path $Root "src\utils.c"),
    (Join-Path $Root "src\sorting_basic.c"),
    (Join-Path $Root "src\sorting_advanced.c"),
    (Join-Path $Root "src\searching.c"),
    (Join-Path $Root "src\linked_list.c"),
    (Join-Path $Root "src\stack_queue.c"),
    (Join-Path $Root "src\bst.c")
)

$MainSrc = Join-Path $Root "src\main.c"
$TestSrc = Join-Path $Root "tests\test_all.c"
$AppExe  = Join-Path $BuildDir "ctdl_app.exe"
$TestExe = Join-Path $BuildDir "test_all.exe"

$Compiler = $null
$CompilerExe = $null
if (Get-Command gcc -ErrorAction SilentlyContinue) {
    $Compiler = "gcc"; $CompilerExe = "gcc"
} elseif (Get-Command clang -ErrorAction SilentlyContinue) {
    $Compiler = "clang"; $CompilerExe = "clang"
} else {
    $candidates = @(
        "C:\msys64\ucrt64\bin\gcc.exe",
        "C:\msys64\mingw64\bin\gcc.exe",
        "C:\MinGW\bin\gcc.exe"
    )
    $toolchainGlob = Get-ChildItem "E:\VeloceDrive\.toolchain\llvm-mingw\*\bin\gcc.exe" -ErrorAction SilentlyContinue | Select-Object -ExpandProperty FullName
    if ($toolchainGlob) { $candidates = @($toolchainGlob) + $candidates }

    foreach ($cand in $candidates) {
        if (Test-Path $cand) {
            $Compiler = "gcc"
            $CompilerExe = $cand
            break
        }
    }
}

if (-not $Compiler -and (Get-Command cl -ErrorAction SilentlyContinue)) {
    $Compiler = "cl"; $CompilerExe = "cl"
}

if (-not $Compiler) {
    Write-Error "Khong tim thay trinh bien dich C (gcc, clang, hoac cl). Hay cai MinGW-w64 hoac Visual Studio Build Tools."
    exit 1
}

Write-Host "Dang su dung trinh bien dich: $Compiler ($CompilerExe)" -ForegroundColor Cyan

if ($Compiler -eq "cl" -and [string]::IsNullOrWhiteSpace($env:INCLUDE)) {
    $dir = Split-Path -Parent (Get-Command cl).Source
    $vcvars = $null
    while (-not [string]::IsNullOrEmpty($dir)) {
        $cand = Join-Path $dir "Auxiliary\Build\vcvars64.bat"
        if (Test-Path $cand) { $vcvars = $cand; break }
        $cand2 = Join-Path $dir "devcmd.bat"
        if (Test-Path $cand2) { $vcvars = $cand2; break }
        $parent = Split-Path -Parent $dir
        if ($parent -eq $dir) { break }
        $dir = $parent
    }
    if ($vcvars) {
        Write-Host "Dang nap moi truong MSVC tu $vcvars..." -ForegroundColor DarkCyan
        $envDump = cmd /c "`"$vcvars`" >nul && set"
        foreach ($line in $envDump) {
            if ($line -match "^([^=]+)=(.*)$") {
                [System.Environment]::SetEnvironmentVariable($matches[1], $matches[2], "Process")
            }
        }
    }
}

function Compile-C {
    param([string[]]$Sources, [string]$OutExe)
    if ($Compiler -eq "gcc" -or $Compiler -eq "clang") {
        & $CompilerExe -std=c11 -Wall -Wextra -Wpedantic -O2 @Sources -o $OutExe
    } else {
        Push-Location $BuildDir
        try {
            & $CompilerExe /nologo /std:c11 /W4 /O2 /utf-8 /D_CRT_SECURE_NO_WARNINGS @Sources "/Fe:$OutExe"
        } finally {
            Pop-Location
        }
    }
    if ($LASTEXITCODE -ne 0) {
        throw "Bien dich that bai cho $OutExe"
    }
}

if ($Target -eq "all" -or $Target -eq "app" -or $Target -eq "run") {
    Write-Host "Bien dich chuong trinh chinh (ctdl_app.exe)..." -ForegroundColor Yellow
    Compile-C -Sources ($CoreSrc + $MainSrc) -OutExe $AppExe
    Write-Host "  -> Thanh cong: $AppExe" -ForegroundColor Green
}

if ($Target -eq "all" -or $Target -eq "test") {
    Write-Host "Bien dich va chay bo test tu dong (test_all.exe)..." -ForegroundColor Yellow
    Compile-C -Sources ($CoreSrc + $TestSrc) -OutExe $TestExe
    & $TestExe
    if ($LASTEXITCODE -ne 0) {
        throw "Co test bi fail!"
    }
}

if ($Target -eq "run") {
    & $AppExe
}
