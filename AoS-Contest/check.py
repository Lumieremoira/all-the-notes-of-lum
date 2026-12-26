"""Run from an existing matching Mathlib project:
  lake env python /path/to/check.py
  lake env python /path/to/check.py answer
For the standard local layout, python check.py --project PATH selects installed dependencies directly.
"""
import argparse,os,subprocess,shutil
from pathlib import Path

here=Path(__file__).resolve().parent
version='4.37.1'
p=argparse.ArgumentParser()
p.add_argument('mode',choices=['all','targets','answer'],nargs='?',default='all')
p.add_argument('--project',type=Path,help='Existing local project with mathlib4-4.37.1/ and .lake/packages/')
a=p.parse_args()
env=dict(os.environ)
exe=shutil.which('lean') or 'lean'
if a.project:
    proj=a.project.resolve()
    lib=proj/('mathlib4-'+version)/'.lake/build/lib/lean'
    if not (lib/'Mathlib').is_dir():p.error('Missing prebuilt Mathlib at '+str(lib))
    deps=[d/'.lake/build/lib/lean' for d in (proj/'.lake/packages').iterdir() if d.is_dir()]
    paths=[lib,*deps]
    local=Path.home()/'.elan/toolchains'/('leanprover--lean4---v'+version)/'bin'/('lean.exe' if os.name=='nt' else 'lean')
    if local.is_file():exe=str(local)
else:
    paths=[Path(d).resolve() for d in env.get('LEAN_PATH','').split(os.pathsep) if d]
env['LEAN_PATH']=os.pathsep.join(str(d) for d in [here,*paths])
banner=subprocess.check_output([exe,'--version'],env=env,cwd=here,text=True)
print(banner.strip(),flush=True)
if 'version '+version+',' not in banner:raise SystemExit('Expected Lean '+version)
def run(name,build):
    print('Checking',name,flush=True)
    args=[exe]
    if build:args+=['-o',name+'.olean']
    r=subprocess.run([*args,name+'.lean'],env=env,cwd=here)
    if r.returncode:raise SystemExit(r.returncode)
if a.mode in ('all','targets'):run('Stellae',True)
if a.mode in ('all','answer'):run('StellaeAnswer',False)

print("Compilation succeeded. This alone is not a score.")
