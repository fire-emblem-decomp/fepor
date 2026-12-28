import hashlib
from pathlib import Path
import shutil
import subprocess
import sys
import tempfile


def sync_data(SOURCE, DESTINATION):
  with tempfile.TemporaryDirectory() as TEMP:
    STAGE = Path(TEMP)
    shutil.copyfile(SOURCE / 'stamp', STAGE / 'stamp')
    for FILE in SOURCE.glob('data_*.c'):
      CONTENT = FILE.read_bytes()
      DIGEST = hashlib.sha256(CONTENT).hexdigest()
      (STAGE / f'{FILE.stem}_{DIGEST}.c').write_bytes(CONTENT)
    subprocess.run([
      'rsync', '-rc', '--delete', '--no-perms', '--omit-dir-times',
      '--include', 'stamp', '--include', 'data_*.c', '--exclude', '*',
      str(STAGE) + '/', str(DESTINATION) + '/',
    ], check=True)


if __name__ == '__main__':
  sync_data(Path(sys.argv[1]), Path(sys.argv[2]))
