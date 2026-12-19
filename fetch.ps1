$ErrorActionPreference='Stop'
Set-Location $PSScriptRoot
New-Item -Force -ItemType Directory deps | Out-Null
function Get-PinnedSource([string]$repo,[string]$dir,[string]$rev){
 if(!(Test-Path "$dir/.git")){
  git init $dir
  git -C $dir remote add origin "https://github.com/$repo.git"
  git -C $dir fetch --depth=1 origin $rev
  if($LASTEXITCODE){throw "fetch $repo"}
  git -C $dir checkout --detach FETCH_HEAD
 }
 if((git -C $dir rev-parse HEAD) -ne $rev){throw "$dir requer $rev"}
 if(git -C $dir status --porcelain --untracked-files=no){throw "$dir possui mudanças locais"}
}
Get-PinnedSource williamteclado/stage37 upstream 27f16e0d1068f46bb006f01f9b09e8cbff5f85de
Get-PinnedSource juce-framework/JUCE deps/JUCE d6181bde38d858c283c3b7bf699ce6340c050b5d
function Get-PinnedDownload([string]$url,[string]$file,[string]$hash){
 if(!(Test-Path $file)){curl.exe -fsSL $url -o $file}
 if((Get-FileHash $file).Hash -ne $hash){throw "Integridade de $file"}
}
Get-PinnedDownload https://github.com/WebAssembly/wabt/releases/download/1.0.42/wabt-1.0.42-windows-x64.tar.gz deps/w42.tar.gz 62F1EB2B51AA57CF0F0B8BA333BF2C72A049930AA9C5DE01DCAD271C4FE48C88
Get-PinnedDownload https://download.steinberg.net/sdk_downloads/ASIO-SDK_2.3.4_2025-10-15.zip deps/asio.zip D5EBF0C20DD2C5F43771FD0C1418F4B361BF52434EE670097CFA6B3A335E2ECA
Get-PinnedDownload https://github.com/Tracktion/pluginval/releases/download/v1.0.3/pluginval_Windows.zip deps/pluginval.zip 4D83BDE21AEBAF4D52EC0CA6D9F0C7119AD4181288EB82DA103FADE31A8523AD
if(!(Test-Path deps/wabt-1.0.42)){tar -xf deps/w42.tar.gz -C deps}
if(!(Test-Path deps/asio)){Expand-Archive deps/asio.zip deps/asio}
if(!(Test-Path deps/val)){Expand-Archive deps/pluginval.zip deps/val}
