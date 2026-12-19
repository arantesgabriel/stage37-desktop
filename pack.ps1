param([string]$Dir='build2')
$ErrorActionPreference='Stop'
$out="$Dir/Stage_artefacts/Release"
New-Item dist -ItemType Directory -Force | Out-Null
Copy-Item "$out/Standalone/Stage37 Desktop.exe" dist/ -Force
Copy-Item "$out/VST3/Stage37 Desktop.vst3" dist/ -Recurse -Force
Copy-Item README.md,BUILD.md,THIRD_PARTY_NOTICES.md,docs/HARDWARE_CHECKLIST.md,fonts/OFL.txt dist -Force
Get-ChildItem dist -Recurse -File | Where-Object {$_.Extension -in '.exe','.vst3','.json'} | ForEach-Object {
 (Get-FileHash $_.FullName).Hash+"  "+[IO.Path]::GetRelativePath("$PWD/dist",$_.FullName)
} | Set-Content dist/SHA256SUMS.txt
New-Item dist/docs -ItemType Directory -Force | Out-Null
Copy-Item docs/vst3.png dist/docs -Force
Compress-Archive -Path 'dist/*' -DestinationPath 'Stage37-Desktop-Win64.zip' -Force

