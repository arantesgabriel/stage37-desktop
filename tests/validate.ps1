param([string]$Dir="build2")
$path=(Resolve-Path "$Dir/Stage_artefacts/Release/VST3/Stage37 Desktop.vst3").Path
$proc=Start-Process -WindowStyle Hidden -FilePath deps/val/pluginval.exe -ArgumentList "--strictness-level 5 --validate `"$path`"" -RedirectStandardOutput "$Dir/pluginval.log" -RedirectStandardError "$Dir/validator-errors.log" -PassThru -Wait
Get-Content "$Dir/pluginval.log" -Tail 12
"exit=$($proc.ExitCode)" | Add-Content "$Dir/pluginval.log"
Copy-Item "$Dir/pluginval.log" docs/pluginval.txt -Force
exit $proc.ExitCode
