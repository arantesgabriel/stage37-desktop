Unicode true
RequestExecutionLevel user
SetCompressor /SOLID zlib
!include "MUI2.nsh"
!include "x64.nsh"
!define APP "Stage37 Desktop"
!define KEY "Software\Microsoft\Windows\CurrentVersion\Uninstall\Stage37Independent"
Name "${APP}"
OutFile "..\buildSetup\Stage37-Setup-x64.exe"
InstallDir "$LOCALAPPDATA\Programs\Stage37 Desktop"
VIProductVersion "1.1.0.0"
VIAddVersionKey "ProductName" "${APP}"
VIAddVersionKey "FileDescription" "Instalador do Stage37 Desktop"
VIAddVersionKey "FileVersion" "1.1.0"
VIAddVersionKey "LegalCopyright" "Stage37 Desktop contributors | GPLv3"
!define MUI_WELCOMEPAGE_TITLE "Instalar Stage37 Desktop"
!define MUI_WELCOMEPAGE_TEXT "O aplicativo será instalado para seu usuário, com um atalho na Área de Trabalho.$\r$\n$\r$\nFeche o Stage37 antes de atualizar. Seus favoritos e performances serão mantidos.$\r$\n$\r$\nProjeto independente de código aberto, sem garantia. GPLv3 e JUCE AGPLv3. Licenças e link dos fontes na pasta do programa."
!define MUI_WELCOMEPAGE_BUTTON "Instalar"
!insertmacro MUI_PAGE_WELCOME
!insertmacro MUI_PAGE_INSTFILES
!define MUI_FINISHPAGE_RUN "$INSTDIR\Stage37 Desktop.exe"
!define MUI_FINISHPAGE_RUN_TEXT "Abrir Stage37 Desktop agora"
!insertmacro MUI_PAGE_FINISH
!insertmacro MUI_UNPAGE_CONFIRM
!insertmacro MUI_UNPAGE_INSTFILES
!insertmacro MUI_LANGUAGE "PortugueseBR"

Function .onInit
 ${IfNot} ${RunningX64}
  MessageBox MB_ICONSTOP "É necessário Windows x64." /SD IDOK
  Abort
 ${EndIf}
FunctionEnd

Section
 SetShellVarContext current
 SetOutPath "$INSTDIR"
 SetOverwrite on
 File "..\dist\Stage37 Desktop.exe"
 File "..\dist\README.md"
 File "..\dist\THIRD_PARTY_NOTICES.md"
 File "..\dist\OFL.txt"
 File "..\dist\HARDWARE_CHECKLIST.md"
 File "..\dist\Licencas.txt"
 WriteUninstaller "$INSTDIR\Desinstalar.exe"
 IfSilent done
 CreateShortcut "$DESKTOP\Stage37 Desktop.lnk" "$INSTDIR\Stage37 Desktop.exe"
 CreateShortcut "$SMPROGRAMS\Stage37 Desktop.lnk" "$INSTDIR\Stage37 Desktop.exe"
 WriteRegStr HKCU "${KEY}" "DisplayName" "${APP}"
 WriteRegStr HKCU "${KEY}" "DisplayVersion" "1.1.0"
 WriteRegStr HKCU "${KEY}" "DisplayIcon" "$INSTDIR\Stage37 Desktop.exe"
 WriteRegStr HKCU "${KEY}" "UninstallString" '$\"$INSTDIR\Desinstalar.exe$\"'
 WriteRegDWORD HKCU "${KEY}" "NoModify" 1
 WriteRegDWORD HKCU "${KEY}" "NoRepair" 1
 done:
SectionEnd

Section "Uninstall"
 SetShellVarContext current
 Delete "$INSTDIR\Stage37 Desktop.exe"
 Delete "$INSTDIR\README.md"
 Delete "$INSTDIR\THIRD_PARTY_NOTICES.md"
 Delete "$INSTDIR\OFL.txt"
 Delete "$INSTDIR\HARDWARE_CHECKLIST.md"
 Delete "$INSTDIR\Licencas.txt"
 Delete "$INSTDIR\Desinstalar.exe"
 IfSilent done
 Delete "$DESKTOP\Stage37 Desktop.lnk"
 Delete "$SMPROGRAMS\Stage37 Desktop.lnk"
 DeleteRegKey HKCU "${KEY}"
 done:
 RMDir "$INSTDIR"
SectionEnd
