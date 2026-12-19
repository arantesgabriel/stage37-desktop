$ErrorActionPreference='Stop'
if(Test-Path buildFresh){throw 'Escolha uma pasta vazia'}
New-Item -ItemType Directory buildFresh,buildFresh/docs | Out-Null
Copy-Item src,tests,fonts -Recurse -Destination buildFresh
Copy-Item docs/HARDWARE_CHECKLIST.md,docs/vst3.png buildFresh/docs
Copy-Item README.md,BUILD.md,THIRD_PARTY_NOTICES.md,*.ps1,CMakeLists.txt,catalog.cjs,bank-lock.json -Destination buildFresh
foreach($d in 'deps','upstream'){
 New-Item -ItemType Junction -Path "buildFresh/$d" -Target (Resolve-Path $d).Path | Out-Null
}
Set-Location buildFresh
& ./build.ps1 buildRelease *> clean.log
if(!$?){throw 'compile'}
& ./pack.ps1 buildRelease
deps/tools/cmake/data/bin/ctest.exe --test-dir buildRelease --output-on-failure -V *> docs/ctest.txt
if($LASTEXITCODE){throw 'ctest'}
buildRelease/checks.exe --device *> docs/device.txt
if($LASTEXITCODE){throw 'device'}
& ./tests/validate.ps1 buildRelease
if($LASTEXITCODE){throw 'pluginval'}

