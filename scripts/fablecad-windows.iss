#define AppVersion "2.3.1"

[Setup]
AppId=FableCAD.2027
AppName=FableCAD 2027
AppVersion={#AppVersion}
AppVerName=FableCAD 2027 {#AppVersion}
AppPublisher=FableCAD
AppPublisherURL=https://www.fablecad.com
AppSupportURL=https://www.fablecad.com/contact
AppUpdatesURL=https://www.fablecad.com/download
VersionInfoVersion={#AppVersion}
VersionInfoProductName=FableCAD 2027
VersionInfoDescription=FableCAD 2027 Setup
DefaultDirName={localappdata}\Programs\FableCAD 2027
DefaultGroupName=FableCAD 2027
DisableProgramGroupPage=yes
PrivilegesRequired=lowest
ArchitecturesAllowed=x64compatible
ArchitecturesInstallIn64BitMode=x64compatible
#ifdef Trial
OutputBaseFilename=FableCAD-2027-{#AppVersion}-Trial-Windows-x64
#else
OutputBaseFilename=FableCAD-2027-{#AppVersion}-Windows-x64
#endif
SetupIconFile=..\librecad\res\images\fablecad.ico
UninstallDisplayIcon={app}\FableCAD.exe
UninstallDisplayName=FableCAD 2027
LicenseFile=..\licenses\gpl-2.0.txt
CloseApplications=yes
ChangesAssociations=yes
; Pick the language of Windows without asking; English when it is not listed.
ShowLanguageDialog=no
Compression=lzma2
SolidCompression=yes

[Languages]
Name: "en"; MessagesFile: "compiler:Default.isl"
Name: "it"; MessagesFile: "compiler:Languages\Italian.isl"
Name: "de"; MessagesFile: "compiler:Languages\German.isl"
Name: "fr"; MessagesFile: "compiler:Languages\French.isl"
Name: "es"; MessagesFile: "compiler:Languages\Spanish.isl"
Name: "ptbr"; MessagesFile: "compiler:Languages\BrazilianPortuguese.isl"
Name: "pt"; MessagesFile: "compiler:Languages\Portuguese.isl"

[CustomMessages]
en.AssociateFiles=Open DWG and DXF drawings with FableCAD 2027
it.AssociateFiles=Apri i disegni DWG e DXF con FableCAD 2027
de.AssociateFiles=DWG- und DXF-Zeichnungen mit FableCAD 2027 öffnen
fr.AssociateFiles=Ouvrir les dessins DWG et DXF avec FableCAD 2027
es.AssociateFiles=Abrir los dibujos DWG y DXF con FableCAD 2027
ptbr.AssociateFiles=Abrir desenhos DWG e DXF com o FableCAD 2027
pt.AssociateFiles=Abrir desenhos DWG e DXF com o FableCAD 2027
en.FileTypes=File types:
it.FileTypes=Tipi di file:
de.FileTypes=Dateitypen:
fr.FileTypes=Types de fichiers :
es.FileTypes=Tipos de archivo:
ptbr.FileTypes=Tipos de arquivo:
pt.FileTypes=Tipos de ficheiro:
en.DwgDrawing=DWG drawing
it.DwgDrawing=Disegno DWG
de.DwgDrawing=DWG-Zeichnung
fr.DwgDrawing=Dessin DWG
es.DwgDrawing=Dibujo DWG
ptbr.DwgDrawing=Desenho DWG
pt.DwgDrawing=Desenho DWG
en.DxfDrawing=DXF drawing
it.DxfDrawing=Disegno DXF
de.DxfDrawing=DXF-Zeichnung
fr.DxfDrawing=Dessin DXF
es.DxfDrawing=Dibujo DXF
ptbr.DxfDrawing=Desenho DXF
pt.DxfDrawing=Desenho DXF

[Tasks]
Name: "desktopicon"; Description: "{cm:CreateDesktopIcon}"; GroupDescription: "{cm:AdditionalIcons}"
Name: "associate"; Description: "{cm:AssociateFiles}"; GroupDescription: "{cm:FileTypes}"

[Files]
Source: "{#StagingDir}\*"; DestDir: "{app}"; Flags: ignoreversion recursesubdirs createallsubdirs

[Icons]
Name: "{group}\FableCAD 2027"; Filename: "{app}\FableCAD.exe"
Name: "{autodesktop}\FableCAD 2027"; Filename: "{app}\FableCAD.exe"; Tasks: desktopicon

[Registry]
; Per-user file types. FableCAD becomes the default only where no other
; program already owns the extension; otherwise it is offered in "Open with".
Root: HKA; Subkey: "Software\Classes\.dwg"; ValueType: string; ValueName: ""; ValueData: "FableCAD.2027.dwg"; Flags: createvalueifdoesntexist uninsdeletevalue; Tasks: associate
Root: HKA; Subkey: "Software\Classes\.dwg\OpenWithProgids"; ValueType: string; ValueName: "FableCAD.2027.dwg"; ValueData: ""; Flags: uninsdeletevalue; Tasks: associate
Root: HKA; Subkey: "Software\Classes\FableCAD.2027.dwg"; ValueType: string; ValueName: ""; ValueData: "{cm:DwgDrawing}"; Flags: uninsdeletekey; Tasks: associate
Root: HKA; Subkey: "Software\Classes\FableCAD.2027.dwg\DefaultIcon"; ValueType: string; ValueName: ""; ValueData: "{app}\FableCAD.exe,0"; Tasks: associate
Root: HKA; Subkey: "Software\Classes\FableCAD.2027.dwg\shell\open\command"; ValueType: string; ValueName: ""; ValueData: """{app}\FableCAD.exe"" ""%1"""; Tasks: associate
Root: HKA; Subkey: "Software\Classes\.dxf"; ValueType: string; ValueName: ""; ValueData: "FableCAD.2027.dxf"; Flags: createvalueifdoesntexist uninsdeletevalue; Tasks: associate
Root: HKA; Subkey: "Software\Classes\.dxf\OpenWithProgids"; ValueType: string; ValueName: "FableCAD.2027.dxf"; ValueData: ""; Flags: uninsdeletevalue; Tasks: associate
Root: HKA; Subkey: "Software\Classes\FableCAD.2027.dxf"; ValueType: string; ValueName: ""; ValueData: "{cm:DxfDrawing}"; Flags: uninsdeletekey; Tasks: associate
Root: HKA; Subkey: "Software\Classes\FableCAD.2027.dxf\DefaultIcon"; ValueType: string; ValueName: ""; ValueData: "{app}\FableCAD.exe,0"; Tasks: associate
Root: HKA; Subkey: "Software\Classes\FableCAD.2027.dxf\shell\open\command"; ValueType: string; ValueName: ""; ValueData: """{app}\FableCAD.exe"" ""%1"""; Tasks: associate
Root: HKA; Subkey: "Software\Classes\Applications\FableCAD.exe"; ValueType: string; ValueName: "FriendlyAppName"; ValueData: "FableCAD 2027"; Flags: uninsdeletekey
Root: HKA; Subkey: "Software\Classes\Applications\FableCAD.exe\SupportedTypes"; ValueType: string; ValueName: ".dwg"; ValueData: ""
Root: HKA; Subkey: "Software\Classes\Applications\FableCAD.exe\SupportedTypes"; ValueType: string; ValueName: ".dxf"; ValueData: ""
Root: HKA; Subkey: "Software\Classes\Applications\FableCAD.exe\shell\open\command"; ValueType: string; ValueName: ""; ValueData: """{app}\FableCAD.exe"" ""%1"""

[Run]
Filename: "{app}\FableCAD.exe"; Description: "{cm:LaunchProgram,FableCAD 2027}"; Flags: nowait postinstall skipifsilent
; Automatic updates install silently: start the updated program again.
Filename: "{app}\FableCAD.exe"; Flags: nowait; Check: WizardSilent
