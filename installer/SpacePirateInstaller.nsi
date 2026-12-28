; ====================================================================
; SPACEPIRATE INSTALLER MANIFEST
; ====================================================================
;!define MUI_ICON "assets\icons\SpacePirate.ico"
;!define MUI_UNICON "assets\icons\SpacePirate.ico"

!include "MUI2.nsh"

Name "SpacePirate"
OutFile "SpacePirateSetup.exe"
InstallDir "$PROGRAMFILES64\SpacePirate"

RequestExecutionLevel admin

; ====================================================================
; MODERN UI PAGES
; ====================================================================
!define MUI_ABORTWARNING
!define MUI_WELCOMEPAGE_TITLE "Welcome to SpacePirate Setup"

!insertmacro MUI_PAGE_WELCOME
!insertmacro MUI_PAGE_DIRECTORY
!insertmacro MUI_PAGE_COMPONENTS
!insertmacro MUI_PAGE_INSTFILES
!insertmacro MUI_PAGE_FINISH

!insertmacro MUI_UNPAGE_WELCOME
!insertmacro MUI_UNPAGE_CONFIRM
!insertmacro MUI_UNPAGE_INSTFILES
!insertmacro MUI_UNPAGE_FINISH

!insertmacro MUI_LANGUAGE "English"

; ====================================================================
; CORE INSTALLATION
; ====================================================================
Section "Core Application (Required)" SecCore
    SectionIn RO

    SetOutPath "$INSTDIR"

    ; Wait briefly if SpacePirate.exe is still open during an update
    IntOp $0 0 + 0
    LoopRetry:
        ClearErrors
        FileOpen $1 "$INSTDIR\SpacePirate.exe" "a"
        IfErrors Locked
        FileClose $1
        Goto Unlocked
    Locked:
        IntOp $0 $0 + 1
        StrCmp $0 100 LoopFail
        Sleep 50
        Goto LoopRetry
    LoopFail:
    Unlocked:

    File "${BUILD_DIR}\SpacePirate.exe"
    File /nonfatal "${BUILD_DIR}\*.dll"
    File /nonfatal "${BUILD_DIR}\assets.pak"

    WriteUninstaller "$INSTDIR\uninstall.exe"

    ; Add/Remove Programs entry
    WriteRegStr HKLM "Software\Microsoft\Windows\CurrentVersion\Uninstall\SpacePirate" "DisplayName" "SpacePirate"
    WriteRegStr HKLM "Software\Microsoft\Windows\CurrentVersion\Uninstall\SpacePirate" "UninstallString" '"$INSTDIR\uninstall.exe"'
    WriteRegStr HKLM "Software\Microsoft\Windows\CurrentVersion\Uninstall\SpacePirate" "DisplayIcon" '"$INSTDIR\SpacePirate.exe"'
    WriteRegStr HKLM "Software\Microsoft\Windows\CurrentVersion\Uninstall\SpacePirate" "DisplayVersion" "0.0.0"
SectionEnd

; ====================================================================
; OPTIONAL SHORTCUTS
; ====================================================================
Section "Start Menu Shortcut" SecStartMenu
    IfSilent SkipStartMenu
        CreateDirectory "$SMPROGRAMS\SpacePirate"
        CreateShortcut "$SMPROGRAMS\SpacePirate\SpacePirate.lnk" "$INSTDIR\SpacePirate.exe" "" "$INSTDIR\SpacePirate.exe" 0
        CreateShortcut "$SMPROGRAMS\SpacePirate\Uninstall SpacePirate.lnk" "$INSTDIR\uninstall.exe"
    SkipStartMenu:
SectionEnd

Section "Desktop Shortcut" SecDesktop
    IfSilent SkipDesktop
        CreateShortcut "$DESKTOP\SpacePirate.lnk" "$INSTDIR\SpacePirate.exe" "" "$INSTDIR\SpacePirate.exe" 0
    SkipDesktop:
SectionEnd

; ====================================================================
; POST-INSTALL
; ====================================================================
Section "-Post"
    IfSilent +1 NotSilent
        Exec '"$INSTDIR\SpacePirate.exe"'
    NotSilent:
SectionEnd

; ====================================================================
; UNINSTALL
; ====================================================================
Section "Uninstall"
    Delete "$SMPROGRAMS\SpacePirate\SpacePirate.lnk"
    Delete "$SMPROGRAMS\SpacePirate\Uninstall SpacePirate.lnk"
    RMDir "$SMPROGRAMS\SpacePirate"
    Delete "$DESKTOP\SpacePirate.lnk"

    DeleteRegKey HKLM "Software\Microsoft\Windows\CurrentVersion\Uninstall\SpacePirate"
    RMDir /r "$INSTDIR"
SectionEnd

; ====================================================================
; COMPONENT DESCRIPTIONS
; ====================================================================
!insertmacro MUI_FUNCTION_DESCRIPTION_BEGIN
    !insertmacro MUI_DESCRIPTION_TEXT ${SecCore} "SpacePirate executable, runtime DLLs, and assets.pak."
    !insertmacro MUI_DESCRIPTION_TEXT ${SecStartMenu} "Adds SpacePirate to the Start Menu."
    !insertmacro MUI_DESCRIPTION_TEXT ${SecDesktop} "Adds a SpacePirate shortcut on the Desktop."
!insertmacro MUI_FUNCTION_DESCRIPTION_END