# helper: compile a c file with the game flags and report whether the object holds only code
import os, shlex, subprocess, tempfile, sys
sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), 'libsync'))
from elfdol import Elf
CFLAGS = ('-nodefaults -proc gekko -align powerpc -enum int -fp hardware -Cpp_exceptions off -RTTI off '
          '-str reuse -maxerrors 1 -nosyspath -i include -fp_contract on -O4,p -inline auto')
NONDATA = ('', '.text', '.symtab', '.strtab', '.shstrtab', '.comment', '.mwcats.text')
def code_only(PATH, NAME=None):
  D = tempfile.mkdtemp(prefix='codeonly_')
  O = os.path.join(D, 'f.o')
  P = subprocess.run(['build/tools/wibo', 'build/compilers/GC/2.7/mwcceppc.exe'] + shlex.split(CFLAGS) + ['-c', PATH, '-o', O], capture_output=True, text=True)
  try:
    if P.returncode: return False
    E = Elf(O)
    if not all(S['name'] in NONDATA or S['name'].startswith('.rela') or not S['size'] for S in E.secs): return False
    # exactly one defined function: inline c++ helpers emitted alongside would add code
    FUNCS = [S['name'] for S in E.syms if S['type'] == 2 and S['size'] and S['shndx'] not in (0, 0xfff1)]
    return NAME is None or FUNCS == [NAME]
  finally:
    subprocess.run(['rm', '-rf', D])
if __name__ == '__main__':
  for P in sys.argv[1:]: print(P, code_only(P))
