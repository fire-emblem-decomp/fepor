# load a dtk-template configure.py with generate_build stubbed, dump libs as json
import sys, os, json
ROOT = sys.argv[1]; VERSION = sys.argv[2]; OUT = sys.argv[3]
os.chdir(ROOT); sys.path.insert(0, ROOT)
import tools.project as TP
CAPTURED = {}
def FAKE(CONFIG):
  CAPTURED['config'] = CONFIG
TP.generate_build = FAKE
sys.argv = ['configure.py', '--version', VERSION]
SRC = open('configure.py').read()
exec(compile(SRC, 'configure.py', 'exec'), {'__name__': '__main__'})
CFG = CAPTURED['config']
LIBS = []
for LIB in CFG.libs:
  for OBJ in LIB['objects']:
    O = OBJ.options
    LIBS.append({
      'lib': LIB['lib'], 'name': OBJ.name, 'completed': OBJ.completed,
      'src_dir': O.get('src_dir') or LIB.get('src_dir') or 'src',
      'mw_version': O.get('mw_version') or LIB.get('mw_version'),
      'cflags': (O.get('cflags') or LIB.get('cflags')) + (O.get('extra_cflags') or []),
    })
json.dump(LIBS, open(OUT, 'w'), indent=1)
print(len(LIBS), 'objects')
