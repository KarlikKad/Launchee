#ifndef AppVersion
  #define AppVersion "0.3.1"
#endif

[Setup]
AppId={{1D61E046-6317-4B44-9DF5-64B76D018E23}
AppName=LivingDeck
AppVersion={#AppVersion}
AppVerName=LivingDeck {#AppVersion}
AppPublisher=KarlikKad
AppPublisherURL=https://github.com/KarlikKad/LivingDeck
AppSupportURL=https://github.com/KarlikKad/LivingDeck/issues
AppUpdatesURL=https://github.com/KarlikKad/LivingDeck/releases/latest
DefaultDirName={localappdata}\Programs\LivingDeck
DefaultGroupName=LivingDeck
DisableProgramGroupPage=yes
PrivilegesRequired=lowest
ArchitecturesAllowed=x64
ArchitecturesInstallIn64BitMode=x64
UninstallDisplayIcon={app}\livingdeck.exe
OutputDir=..\dist\installer
OutputBaseFilename=LivingDeck-Setup-x64
Compression=lzma2
SolidCompression=yes
WizardStyle=modern
CloseApplications=yes

[Tasks]
Name: "desktopicon"; Description: "Create a desktop shortcut"; GroupDescription: "Additional shortcuts:"; Flags: unchecked

[Files]
Source: "..\dist\LivingDeck\*"; DestDir: "{app}"; Flags: ignoreversion recursesubdirs createallsubdirs

[Icons]
Name: "{autoprograms}\LivingDeck"; Filename: "{app}\livingdeck.exe"; WorkingDir: "{app}"
Name: "{autodesktop}\LivingDeck"; Filename: "{app}\livingdeck.exe"; WorkingDir: "{app}"; Tasks: desktopicon

[Run]
Filename: "{app}\livingdeck.exe"; Description: "Launch LivingDeck"; Flags: postinstall nowait skipifsilent
