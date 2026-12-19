param([switch]$SkipBuild)
$ErrorActionPreference='Stop'
$PSNativeCommandUseErrorActionPreference=$true
Set-Location $PSScriptRoot
if(!$SkipBuild){
 & ./fetch.ps1
 & ./build.ps1 buildSetup
}
if(!(Test-Path deps/nsis.zip)){
 curl.exe -fsSL --retry 3 https://downloads.sourceforge.net/project/nsis/NSIS%203/3.11/nsis-3.11.zip -o deps/nsis.zip
}
if((Get-FileHash deps/nsis.zip).Hash -ne 'C7D27F780DDB6CFFB4730138CD1591E841F4B7EDB155856901CDF5F214394FA1'){throw 'NSIS hash'}
if(!(Test-Path deps/nsis-3.11)){tar -xf deps/nsis.zip -C deps}
& ./pack.ps1 buildSetup
$modules='deps/JUCE/modules'
@(
 Get-Content THIRD_PARTY_NOTICES.md
 Get-Content upstream/CREDITS.md
 Get-Content upstream/app/dsp/ambi.c -First 18
 Get-Content upstream/app/dsp/gpl/fmini.c -First 8
 Get-Content upstream/LICENSE,installer/AGPL.txt,upstream/base/LICENSE,upstream/base/LICENSES/Apache-2.0.txt
 Get-Content installer/GeneralUser.txt,fonts/OFL.txt,deps/nsis-3.11/COPYING
 Get-Content deps/asio/ASIOSDK/LICENSE.txt,deps/JUCE/LICENSE.md
 foreach($f in @('juce_audio_processors/format_types/VST3_SDK/LICENSE.txt','juce_audio_formats/codecs/flac/Flac Licence.txt','juce_audio_formats/codecs/oggvorbis/Ogg Vorbis Licence.txt','juce_graphics/fonts/harfbuzz/COPYING','juce_graphics/unicode/sheenbidi/LICENSE','juce_graphics/image_formats/pnglib/LICENSE','juce_graphics/image_formats/jpglib/README','juce_core/zip/zlib/README','juce_audio_processors/format_types/LV2_SDK/lv2/COPYING')){
  Get-Content "$modules/$f"
 }
) | Set-Content dist/Licencas.txt -Encoding utf8BOM
& deps/nsis-3.11/makensis.exe /INPUTCHARSET UTF8 installer/Stage37.nsi
$setup='buildSetup/Stage37-Setup-x64.exe'
$test=Join-Path $PWD ('buildSetup/Install test '+[guid]::NewGuid())
$proc=Start-Process $setup -WindowStyle Hidden -ArgumentList "/S /D=$test" -Wait -PassThru
if($proc.ExitCode -ne 0){throw 'Falha ao instalar'}
foreach($f in 'Stage37 Desktop.exe','README.md','Licencas.txt','THIRD_PARTY_NOTICES.md','HARDWARE_CHECKLIST.md','OFL.txt'){
 if((Get-FileHash "$test/$f").Hash -ne (Get-FileHash "dist/$f").Hash){throw "Installer mismatch $f"}
}
if(!(Test-Path "$test/Desinstalar.exe")){throw 'Uninstaller'}
Write-Output "Instalação verificada em $test"
# Corresponding source: original editable inputs, scripts, exact generated C and linked libraries.
$src=Join-Path $PWD ('buildSetup/source-'+[guid]::NewGuid())
New-Item -Type Directory $src,"$src/deps","$src/upstream","$src/generated","$src/deps/asio/ASIOSDK" | Out-Null
git archive HEAD -o buildSetup/project.tar
tar -xf buildSetup/project.tar -C $src
git -C upstream archive HEAD -o "$PWD/buildSetup/stage.tar" app/dsp base/include base/LICENSE base/LICENSES web/wasm.c montar.sh CREDITS.md LICENSE docs/banco.js docs/piano.js docs/piano_leve.js docs/extras.js docs/fmini.js docs/motor.js docs/motor_wasm.js docs/app.js
tar -xf buildSetup/stage.tar -C "$src/upstream"
git -C deps/JUCE archive HEAD -o "$PWD/buildSetup/juce.tar"
New-Item -Type Directory "$src/deps/JUCE" | Out-Null
tar -xf buildSetup/juce.tar -C "$src/deps/JUCE"
Copy-Item -Recurse deps/asio/ASIOSDK/common "$src/deps/asio/ASIOSDK/"
Copy-Item deps/asio/ASIOSDK/LICENSE.txt "$src/deps/asio/ASIOSDK/"
New-Item -Type Directory "$src/deps/wabt-1.0.42" | Out-Null
Copy-Item -Recurse deps/wabt-1.0.42/include,deps/wabt-1.0.42/share "$src/deps/wabt-1.0.42/"
Copy-Item generated/dsp.c,generated/dsp.h,generated/sounds.h,generated/pool.bin "$src/generated/"
Copy-Item dist/Licencas.txt $src
tar -czf buildSetup/Stage37-Source.tar.gz -C $src .
Get-FileHash $setup,buildSetup/Stage37-Source.tar.gz | ForEach-Object {$_.Hash+'  '+[IO.Path]::GetFileName($_.Path)} | Set-Content buildSetup/SHA256SUMS.txt

