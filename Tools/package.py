#!/usr/bin/env python3
"""Package the built binaries and their self-contained, credited sound banks."""
import argparse,hashlib,os,platform,shutil,subprocess,tempfile,zipfile,plistlib
from pathlib import Path
VERSION='0.4.2'
ROOT=Path(__file__).resolve().parents[1]

def copy(src,dst):
 if src.is_dir():shutil.copytree(src,dst,dirs_exist_ok=True)
 else:dst.parent.mkdir(parents=True,exist_ok=True);shutil.copy2(src,dst)

def docs(dst):
 for name in ('README.md','README.ru.md','README.en.md','LICENSE','JUCE-LICENSE.md','SDK-LICENSE.txt'):
  if (ROOT/name).exists():copy(ROOT/name,dst/name)
 copy(ROOT/'Sound/NOTICE.md',dst/'Sound-Credits.md')
 copy(ROOT/'Assets/Bravura-LICENSE.txt',dst/'Bravura-LICENSE.txt')
 copy(ROOT/'docs',dst/'docs')
 copy(ROOT/'Assets/app-icon.png',dst/'Assets/app-icon.png')
 copy(ROOT/'Assets/Bravura-LICENSE.txt',dst/'Assets/Bravura-LICENSE.txt')
 copy(ROOT/'Sound/NOTICE.md',dst/'Sound/NOTICE.md')

def zipped(folder,out):
 # Keep executable modes; macOS bundles also carry their ad-hoc resource signatures.
 with zipfile.ZipFile(out,'w',zipfile.ZIP_DEFLATED,compresslevel=6) as z:
  for p in sorted(folder.rglob('*')):
   if p.is_file():z.write(p,str(Path(folder.name)/p.relative_to(folder)))

def main():
 p=argparse.ArgumentParser();p.add_argument('--build',type=Path,default=ROOT/'build');p.add_argument('--out',type=Path,default=ROOT/'dist');a=p.parse_args();a.build=a.build.resolve();a.out=a.out.resolve();a.out.mkdir(parents=True,exist_ok=True)
 artefacts=a.build/'BandPilot_artefacts/Release';system=platform.system()
 with tempfile.TemporaryDirectory(prefix='bandpilot-package-') as tmp:
  temp=Path(tmp);portable=temp/'BandPilot';portable.mkdir();copy(ROOT/'Sound',portable/'Sound');docs(portable)
  if system=='Darwin':
   app=artefacts/'Standalone/Band Pilot.app';binary=app/'Contents/MacOS/Band Pilot';arches=subprocess.check_output(['lipo','-archs',str(binary)],text=True).strip();arch='universal' if 'arm64' in arches and 'x86_64' in arches else arches
   pkgroot=temp/'pkgroot';bundles=[(app,Path('Applications/Band Pilot.app')),(artefacts/'AU/Band Pilot.component',Path('Library/Audio/Plug-Ins/Components/Band Pilot.component')),(artefacts/'VST3/Band Pilot.vst3',Path('Library/Audio/Plug-Ins/VST3/Band Pilot.vst3'))]
   for source,relative in bundles:
    dest=pkgroot/relative;copy(source,dest);docs(dest/'Contents/Resources')
    subprocess.run(['codesign','--force','--deep','--sign','-',str(dest)],check=True)
    subprocess.run(['codesign','--verify','--deep','--strict',str(dest)],check=True)
    copy(dest,portable/dest.name)
   copy(ROOT/'Sound',pkgroot/'Library/Application Support/Band Pilot')
   info=temp/'components.plist';subprocess.run(['pkgbuild','--analyze','--root',str(pkgroot),str(info)],check=True)
   components=plistlib.load(info.open('rb'))
   for c in components:c['BundleIsRelocatable']=False;c['BundleIsVersionChecked']=True
   plistlib.dump(components,info.open('wb'))
   subprocess.run(['pkgbuild','--root',str(pkgroot),'--component-plist',str(info),'--identifier','music.bandpilot.instrument','--version',VERSION,'--install-location','/',str(temp/'BandPilot-component.pkg')],check=True)
   subprocess.run(['productbuild','--distribution',str(ROOT/'Tools/Distribution.xml'),
                   '--resources',str(ROOT/'Tools/installer-resources'),'--package-path',str(temp),
                   str(a.out/f'BandPilot-{VERSION}-macOS-{arch}.pkg')],check=True)
   manifest=subprocess.check_output(['xar','-tf',str(a.out/f'BandPilot-{VERSION}-macOS-{arch}.pkg')],text=True).splitlines()
   for lang in ('en','ru'):
    for page in ('Welcome','Conclusion'):
     if f'Resources/{lang}.lproj/{page}.html' not in manifest:raise ValueError(f'Missing {lang} {page}')
   zipped(portable,a.out/f'BandPilot-{VERSION}-macOS-{arch}-portable.zip')
  elif system=='Windows':
   copy(artefacts/'Standalone/Band Pilot.exe',portable/'Band Pilot.exe');copy(artefacts/'VST3/Band Pilot.vst3',portable/'Band Pilot.vst3');zipped(portable,a.out/f'BandPilot-{VERSION}-win64-portable.zip')
   nsis=shutil.which('makensis') or str(Path(os.environ.get('ProgramFiles(x86)','C:/Program Files (x86)'))/'NSIS/makensis.exe')
   script=temp/'installer.nsi';out=a.out/f'BandPilot-{VERSION}-win64.exe'
   script.write_text(f'''Unicode True
!include "MUI2.nsh"
Name "Band Pilot"
OutFile "{out}"
InstallDir "$PROGRAMFILES64\\Band Pilot"
RequestExecutionLevel admin
!define MUI_ICON "{a.build}/BandPilot_artefacts/JuceLibraryCode/icon.ico"
!define MUI_WELCOMEPAGE_TITLE "$(StartTitle)"
!define MUI_WELCOMEPAGE_TEXT "$(StartText)"
!insertmacro MUI_PAGE_WELCOME
!insertmacro MUI_PAGE_LICENSE "{ROOT / 'LICENSE'}"
!insertmacro MUI_PAGE_DIRECTORY
!insertmacro MUI_PAGE_INSTFILES
!define MUI_FINISHPAGE_TITLE "$(DoneTitle)"
!define MUI_FINISHPAGE_TEXT "$(DoneText)"
!insertmacro MUI_PAGE_FINISH
!insertmacro MUI_UNPAGE_CONFIRM
!insertmacro MUI_UNPAGE_INSTFILES
!insertmacro MUI_LANGUAGE "English"
!insertmacro MUI_LANGUAGE "Russian"
!include "{ROOT / 'Tools/SetupText.nsh'}"
Section
 SetRegView 64
 SetShellVarContext all
 SetOutPath "$INSTDIR"
 File "{portable / 'Band Pilot.exe'}"
 File "{ROOT / 'README.md'}"
 File "{ROOT / 'README.ru.md'}"
 File "{ROOT / 'README.en.md'}"
 File "{ROOT / 'LICENSE'}"
 File "{ROOT / 'Assets/Bravura-LICENSE.txt'}"
 File "{portable / 'Sound-Credits.md'}"
 SetOutPath "$INSTDIR\\docs"
 File /r "{portable / 'docs'}\\*.*"
 SetOutPath "$INSTDIR\\Assets"
 File /r "{portable / 'Assets'}\\*.*"
 SetOutPath "$INSTDIR\\Sound"
 File "{ROOT / 'Sound/NOTICE.md'}"
 SetOutPath "$COMMONFILES64\\VST3\\Band Pilot.vst3"
 File /r "{portable / 'Band Pilot.vst3'}\\*.*"
 SetOutPath "$APPDATA\\Band Pilot"
 File /r "{ROOT / 'Sound'}\\*.*"
 SetOutPath "$INSTDIR"
 WriteUninstaller "$INSTDIR\\Uninstall.exe"
 CreateDirectory "$SMPROGRAMS\\Band Pilot"
 CreateShortcut "$SMPROGRAMS\\Band Pilot\\Band Pilot.lnk" "$INSTDIR\\Band Pilot.exe"
 WriteRegStr HKLM "Software\\Microsoft\\Windows\\CurrentVersion\\Uninstall\\BandPilot" "DisplayName" "Band Pilot"
 WriteRegStr HKLM "Software\\Microsoft\\Windows\\CurrentVersion\\Uninstall\\BandPilot" "UninstallString" '"$INSTDIR\\Uninstall.exe"'
SectionEnd
Section "Uninstall"
 SetShellVarContext all
 Delete "$SMPROGRAMS\\Band Pilot\\Band Pilot.lnk"
 RMDir "$SMPROGRAMS\\Band Pilot"
 RMDir /r "$COMMONFILES64\\VST3\\Band Pilot.vst3"
 RMDir /r "$APPDATA\\Band Pilot"
 RMDir /r "$INSTDIR"
 DeleteRegKey HKLM "Software\\Microsoft\\Windows\\CurrentVersion\\Uninstall\\BandPilot"
SectionEnd
''',encoding='utf-8')
   # CMake/JUCE versions may use a different .ico filename. Fall back to the default NSIS icon.
   if not (a.build/'BandPilot_artefacts/JuceLibraryCode/icon.ico').exists():script.write_text(script.read_text(encoding='utf-8').replace(f'!define MUI_ICON "{a.build}/BandPilot_artefacts/JuceLibraryCode/icon.ico"\n',''),encoding='utf-8')
   subprocess.run([nsis,'/INPUTCHARSET','UTF8',str(script)],check=True)
  else:
   copy(artefacts/'Standalone/Band Pilot',portable/'Band Pilot');copy(artefacts/'VST3/Band Pilot.vst3',portable/'Band Pilot.vst3');zipped(portable,a.out/f'BandPilot-{VERSION}-linux-x64-portable.zip')
   root=temp/'debroot';copy(portable/'Band Pilot',root/'usr/bin/band-pilot');copy(portable/'Band Pilot.vst3',root/'usr/lib/vst3/Band Pilot.vst3');copy(ROOT/'Sound',root/'usr/share/band-pilot');docs(root/'usr/share/doc/band-pilot');copy(ROOT/'Assets/app-icon.png',root/'usr/share/icons/hicolor/1024x1024/apps/band-pilot.png')
   desktop=root/'usr/share/applications/band-pilot.desktop';desktop.parent.mkdir(parents=True);desktop.write_text('[Desktop Entry]\nType=Application\nName=Band Pilot\nExec=band-pilot\nIcon=band-pilot\nCategories=AudioVideo;Audio;Music;\nTerminal=false\n')
   control=root/'DEBIAN/control';control.parent.mkdir();control.write_text(f'Package: band-pilot\nVersion: {VERSION}-1\nArchitecture: amd64\nMaintainer: Band Pilot\nSection: sound\nPriority: optional\nDepends: libasound2t64, libfreetype6, libx11-6, libxext6, libxinerama1, libxrandr2, libxcursor1, libxrender1, libfontconfig1, libgl1\nDescription: Band Pilot backing band for guitar, bass and drums\n Includes the standalone app, VST3 instrument and sound banks.\n Open Band Pilot from Applications or rescan VST3 in your DAW.\n Select a style and play a chord progression.\n')
   subprocess.run(['dpkg-deb','--build','--root-owner-group',str(root),str(a.out/f'band-pilot_{VERSION}_amd64.deb')],check=True)
 checks=[]
 for f in sorted(a.out.iterdir()):
  if f.is_file() and f.name!='SHA256SUMS.txt':checks.append(hashlib.sha256(f.read_bytes()).hexdigest()+'  '+f.name)
 (a.out/'SHA256SUMS.txt').write_text('\n'.join(checks)+'\n')
if __name__=='__main__':main()
