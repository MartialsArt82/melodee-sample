#!/usr/bin/env python3
"""Manual SD package for the Verbal integration fork. No upstream signing key is used.
Reuse the public 0.11.0 runtime/model files, replacing only our rebuilt app and adding the instrument.
"""
from pathlib import Path,PurePosixPath
import hashlib,json,struct,subprocess,zipfile
r=Path(__file__).resolve().parents[1]
version='v0.11.0-verbal.4'
up=r/'build/upstream/Melodee-MPC-Sample-v0.11.0.zip'
expected=(up.with_name(up.name+'.sha256')).read_text().split()[0]
assert hashlib.sha256(up.read_bytes()).hexdigest()==expected,'upstream archive checksum mismatch'
binary=(r/'build/melodee.release').read_bytes();instrument=(r/'build/verbal/VerbalInstrument.so').read_bytes()
for b in (binary,instrument):assert b[:4]==b'\x7fELF' and b[4]==2 and struct.unpack_from('<H',b,18)[0]==183,'only AArch64 release binaries may ship'
with zipfile.ZipFile(up) as z:
    assert z.testzip() is None
    files={i.filename:z.read(i) for i in z.infolist() if not i.is_dir()}
for name in files:assert not PurePosixPath(name).is_absolute() and '..' not in PurePosixPath(name).parts
prefix='autorun/melodee/'
files[prefix+'sample-base']=binary
files[prefix+'VERSION']=(version+' '+subprocess.check_output(['git','rev-parse','--short=12','HEAD'],cwd=r,text=True).strip()+'\n').encode()
# This fork is a manual install, not an update bearing the original author's signature.
files.pop(prefix+'RELEASE.sha256.sig',None)
files.pop(prefix+'RELEASE.sha256',None)
old_sums=files[prefix+'SHA256SUMS'].decode().splitlines();names=[line.split(None,1)[1].lstrip('*') for line in old_sums if line.strip()]
files[prefix+'SHA256SUMS']=''.join(hashlib.sha256(files[prefix+name]).hexdigest()+'  '+name+'\n' for name in names).encode()
files[prefix+'README.txt']=(r/'docs/VERBAL-USER-GUIDE.md').read_bytes()
files[prefix+'SOURCE.txt']=b'Verbal integration fork of Melodee by Kerem Kilic (Ellic Studio).\nSource: https://github.com/MartialsArt82/melodee-sample/tree/verbal-integration\nAGPL-3.0 with retained upstream notices; Verbal plugin/analysis components MIT.\n'
files[prefix+'licenses/Verbal-LICENSE.txt']=(r/'vendor/verbal/LICENSE').read_bytes()
files[prefix+'licenses/Sample-SDK-LICENSE.txt']=(r/'vendor/verbal/vendor/sample-sdk/LICENSE').read_bytes()
plugin='Melodee/Plugins/Verbal Instrument/'
files[plugin+'VerbalInstrument.so']=instrument
files[plugin+'LICENSE']=(r/'vendor/verbal/LICENSE').read_bytes()
files[plugin+'Sample-SDK-LICENSE']=(r/'vendor/verbal/vendor/sample-sdk/LICENSE').read_bytes()
files[plugin+'SOURCE.txt']=(r/'vendor/verbal/README.txt').read_bytes()
files[plugin+'VerbalInstrument.sample-pages.json']=json.dumps({'sample-pages':1,'plugin':{'vst2':'VbSi'},'pages':[{'name':name,'params':[{'id':str(i)} for i in ids]} for name,ids in [('OSCILLATOR 1',[20,12,15]),('OSCILLATOR 2',[27,28,30]),('TONE AND TUNE',[8,29,9]),('ENVELOPE',[10,11,15])]]},indent=2).encode()
files[prefix+'RELEASE.sha256']=''.join(hashlib.sha256(b).hexdigest()+'  '+name+'\n' for name,b in sorted(files.items()) if name.startswith('autorun/') and name!=prefix+'RELEASE.sha256').encode()
files['VERBAL-READ-ME-FIRST.md']=b'Verbal / Melodee v0.11.0-verbal.4\n\nRead Verbal-Guide/English.md or the illustrated German PDF/HTML in Verbal-Guide/.\nBack up your working card before manual SD installation. Not for the original automatic updater.\nMelodee by Kerem Kilic (Ellic Studio); Verbal by Paul Weigl.\n'
files['Verbal-Guide/English.md']=(r/'docs/VERBAL-USER-GUIDE.md').read_text().replace('https://github.com/MartialsArt82/melodee-sample/releases/download/v0.11.0-verbal.4/Stop-Menu.png','images/verbal/stop-menu.png').replace('](STOP-MENU.md)','](Stop-Menu.md)').encode()
files['Verbal-Guide/images/verbal/stop-menu.png']=(r/'dist/Stop-Menu.png').read_bytes()
files['Verbal-Guide/Stop-Menu.md']=(r/'docs/STOP-MENU.md').read_text().replace('https://github.com/MartialsArt82/melodee-sample/releases/download/v0.11.0-verbal.4/Stop-Menu.png','images/verbal/stop-menu.png').encode()
for picture in (r/'docs/images/verbal').glob('*.png'):
    files['Verbal-Guide/images/verbal/'+picture.name]=picture.read_bytes()
for name in ['Verbal-Guide-DE.pdf','Verbal-Guide-DE.html']:
    files['Verbal-Guide/'+name]=(r/'dist'/name).read_bytes()
out=r/'dist';out.mkdir(exist_ok=True)
archive=out/('Melodee-Verbal-'+version+'-MPC-Sample.zip')
with zipfile.ZipFile(archive,'w',zipfile.ZIP_DEFLATED,compresslevel=9) as z:
    for name,b in sorted(files.items()):
        info=zipfile.ZipInfo(name,(2026,12,2,0,0,0));info.compress_type=zipfile.ZIP_DEFLATED;info.external_attr=(0o100755 if name.endswith('.sh') or name.endswith('/sample-base') or name.endswith('/melodee-stems') else 0o100644)<<16;z.writestr(info,b)
with zipfile.ZipFile(archive) as z:
    assert z.testzip() is None
    for line in z.read(prefix+'SHA256SUMS').decode().splitlines():
        digest,name=line.split(None,1);assert hashlib.sha256(z.read(prefix+name)).hexdigest()==digest
    assert z.read(plugin+'VerbalInstrument.so')==instrument
guide=(r/'docs/VERBAL-USER-GUIDE.md').read_text().replace('](STOP-MENU.md)','](https://github.com/MartialsArt82/melodee-sample/blob/'+version+'/docs/STOP-MENU.md)').replace('](images/verbal/','](https://raw.githubusercontent.com/MartialsArt82/melodee-sample/'+version+'/docs/images/verbal/')
(out/'VERBAL-USER-GUIDE.md').write_text(guide)
(out/'VERBAL-TEST-REPORT.md').write_bytes((r/'docs/VERBAL-TEST-REPORT.md').read_bytes())
(out/'SHA256SUMS.txt').write_text(''.join(hashlib.sha256(p.read_bytes()).hexdigest()+'  '+p.name+'\n' for p in sorted(out.iterdir()) if p.is_file() and p.name!='SHA256SUMS.txt'))
print(archive)
