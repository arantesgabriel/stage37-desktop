param([string]$Dir="build",[string]$Target="all",[string]$Asio="deps/asio/ASIOSDK/common")
$ErrorActionPreference='Stop'
Set-Location $PSScriptRoot
$env:Path="$PWD\deps\tools\cmake\data\bin;$PWD\deps\tools\bin;$env:Path"
$vs=& "${env:ProgramFiles(x86)}\Microsoft Visual Studio\Installer\vswhere.exe" -latest -products * -all -property installationPath
Import-Module "$vs\Common7\Tools\Microsoft.VisualStudio.DevShell.dll"
Enter-VsDevShell -VsInstallPath $vs -SkipAutomaticLocation -DevCmdArguments '-arch=x64 -host_arch=x64'
$env:VSLANG="1033"
if(!(Test-Path "$Dir/build.ninja")){
 node catalog.cjs
 if($LASTEXITCODE){throw 'catálogo'}
 cmake -S . -B $Dir -G Ninja '-DCMAKE_BUILD_TYPE=Release' "-DASIO_DIR=$Asio"
 if($LASTEXITCODE){throw 'configure'}
}
cmake --build $Dir --target $Target --parallel 6
if($LASTEXITCODE){throw 'build'}
