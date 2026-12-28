param(
    [Parameter(Mandatory)] [string] $Repository,
    [string] $Conan = 'conan',
    [ValidateSet('Release','Debug')] [string] $Mode = 'Release'
)
$ErrorActionPreference = 'Stop'
$revision = 'b1907aaa885b631974b5f6467e0f2b0a6f69e1f2'
$source = (Resolve-Path -LiteralPath $Repository).Path
$root = Split-Path $PSScriptRoot
$work = Join-Path $root "build/lark/$Mode"
$profile = Join-Path $PSScriptRoot 'msvc192'
$lock = Join-Path $PSScriptRoot 'conan.lock'
function Invoke-BuildStep {
    $exe, $params = $args
    & $exe @params
    if ($LASTEXITCODE -ne 0) { throw "$exe failed ($LASTEXITCODE)" }
}

New-Item -ItemType Directory -Force "$work/sdk" | Out-Null
Push-Location $work
try {
    # Configure an export only. Lark's CMake writes into the source tree.
    Invoke-BuildStep git -C $source archive --format=tar "--output=$work/sdk.tar" $revision src assets CMakeLists.txt '*.cmake' conanfile.py fonts.conf.win32.in snippet/CMakeLists.txt
    Invoke-BuildStep tar -xf sdk.tar -C sdk
    $options = @('install','sdk','-of','.','-nr','-pr:a',$profile,'-s:h',"build_type=$Mode",
        '-o','&:shared=False','-o','&:with_cairo=False','-o','&:with_opengl=False','-o','&:with_gtest=False')
    $options += "--lockfile=$lock"
    Invoke-BuildStep $Conan @options
    Invoke-BuildStep cmake -S sdk -B build -G 'Visual Studio 16 2019' -A x64 -T v142 '-DCMAKE_TOOLCHAIN_FILE=generators/conan_toolchain.cmake' '-DPACKAGE_VERSION=1.0.0' -Dwith_cairo=OFF -Dwith_opengl=OFF -Dwith_gtest=OFF -DCMAKE_POLICY_DEFAULT_CMP0091=NEW "-DCMAKE_CONFIGURATION_TYPES=$Mode" -DBUILD_SHARED_LIBS=OFF -DCCACHE_EXECUTABLE=OFF
    Invoke-BuildStep cmake --build build --config $Mode --parallel 4
    Invoke-BuildStep cmake --install build --config $Mode
} finally { Pop-Location }
