$ErrorActionPreference = 'Stop'

$sourceDir = Join-Path $PSScriptRoot '../bindings'
$buildDir = Join-Path $PSScriptRoot 'build'
$packageDir = Join-Path $PSScriptRoot 'src/pyshanks'

cmake -S $sourceDir -B $buildDir
if ($LASTEXITCODE -ne 0) {
    throw 'CMake configuration failed.'
}

cmake --build $buildDir --target pyshanks --config Release
if ($LASTEXITCODE -ne 0) {
    throw 'Building pyshanks failed.'
}

$extensionDir = Join-Path $buildDir 'Release'
$extension = Get-ChildItem -LiteralPath $extensionDir -Filter 'pyshanks*.pyd' -File
if (@($extension).Count -ne 1) {
    throw 'Expected exactly one compiled pyshanks extension.'
}

New-Item -ItemType Directory -Force $packageDir | Out-Null
Copy-Item -LiteralPath $extension.FullName -Destination $packageDir -Force
