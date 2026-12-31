[Setup]
AppName=SKY KEYS Dj Tony
AppVersion=0.1.0
DefaultDirName={commoncf64}\VST3\SKY KEYS Dj Tony.vst3
DisableDirPage=yes
ArchitecturesAllowed=x64compatible
ArchitecturesInstallIn64BitMode=x64compatible
PrivilegesRequired=admin
OutputDir=Output
OutputBaseFilename=SkyKeys_Setup

[Files]
Source: "..\build\SkyKeys_artefacts\Release\VST3\SKY KEYS Dj Tony.vst3\*"; DestDir: "{app}"; Flags: recursesubdirs ignoreversion
