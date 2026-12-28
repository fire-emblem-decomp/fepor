import json
from pathlib import Path
import re

from context_signatures import KNOWN, supported_signature


MSL = 'PowerPC_EABI_Support/MSL/MSL_C/'
# runtime assembly helpers need calling conventions that ordinary c prototypes cannot describe.
SCALAR_SOURCES = {
  MSL + 'MSL_Common/Src/arith.c': ('abs', 'labs'),
  MSL + 'MSL_Common/Src/string.c': ('strlen', 'strcpy', 'strcat', 'strcmp', 'strncmp'),
  MSL + 'MSL_Common_Embedded/Math/Double_precision/s_cos.c': ('cos',),
  MSL + 'MSL_Common_Embedded/Math/Double_precision/s_sin.c': ('sin',),
}


SDK_PUBLIC = {
  ('os','dolphin/os/OSTime.c','os/OSTime.c'): ('OSGetTime','os.h',('s64',('void',)),True),
  ('card','dolphin/card/CARDMount.c','card/CARDMount.c'): ('CARDProbeEx','card.h',('s32',('s32','s32*','s32*')),False),
}


def public_sdk_prototypes(UNITS, LINKED):
  FOUND = {}
  for UNIT in UNITS:
    KEY = (UNIT.get('lib'),UNIT.get('name'),UNIT.get('source',UNIT.get('name')))
    if UNIT.get('matching') is not True or KEY not in SDK_PUBLIC or UNIT.get('src_dir') != 'libs/dolphin/src':
      continue
    NAME,HEADER,EXPECTED,ASSEMBLY = SDK_PUBLIC[KEY]
    if NAME not in LINKED:
      continue
    ROOT = Path(UNIT['src_dir'])
    PUBLIC = (ROOT.parent/'include/dolphin'/HEADER).read_text()
    SOURCE = (ROOT/KEY[2]).read_text()
    if NAME == 'OSGetTime':
      ALIASES = set(re.findall(r'^typedef[ \t]+([^;\n]+?)[ \t]+OSTime;',PUBLIC,re.M))
      if ALIASES != {'s64'}:
        raise ValueError('expected verified s64 OSTime alias for '+NAME)
      PUBLIC = re.sub(r'\bOSTime\b','s64',PUBLIC)
      SOURCE = re.sub(r'\bOSTime\b','s64',SOURCE)
    DECLS = re.findall(r'^([A-Za-z_][\w \t*]*?\b'+re.escape(NAME)+r'\([^()]*\))[ \t]*;',PUBLIC,re.M)
    DEFS = re.findall(r'^(asm[ \t]+)?([A-Za-z_][\w \t*]*?\b'+re.escape(NAME)+r'\([^()]*\))[ \t]*\{',SOURCE,re.M)
    def shape(SIG):
      if not supported_signature(SIG,NAME):
        return None
      HEAD,PARAMS = SIG.split('(',1)
      RETURN = HEAD.strip()[:-len(NAME)].strip()
      TYPES = []
      for PARAM in PARAMS[:-1].split(','):
        WORDS = re.findall(r'[A-Za-z_]\w*',PARAM)
        if WORDS and WORDS[-1] not in KNOWN:
          PARAM = re.sub(r'\b'+re.escape(WORDS[-1])+r'\s*$','',PARAM)
        TYPES.append(re.sub(r'\s*\*\s*','*',PARAM.strip()))
      return RETURN,tuple(TYPES)
    if len(DECLS) != 1 or len(DEFS) != 1 or bool(DEFS[0][0]) != ASSEMBLY or shape(DECLS[0]) != EXPECTED or shape(DEFS[0][1]) != EXPECTED:
      raise ValueError('expected one matching verified public/source signature for '+NAME)
    SIGNATURE = DECLS[0].strip()
    if NAME in FOUND and FOUND[NAME] != SIGNATURE:
      raise ValueError('conflicting public SDK signatures for '+NAME)
    FOUND[NAME] = SIGNATURE
  return sorted(FOUND.items())


def library_prototypes():
  CONFIG = Path('config/GFEP01/libs.json')
  SYMBOLS = Path('config/GFEP01/symbols.txt')
  if not CONFIG.exists() or not SYMBOLS.exists(): return []
  LINKED = set(re.findall(r'^(\S+) = \.text:', SYMBOLS.read_text(), re.M))
  FOUND = {}
  for UNIT in json.loads(CONFIG.read_text()):
    SOURCE = UNIT.get('source', UNIT['name'])
    if UNIT.get('lib') != 'MSL_C' or UNIT.get('matching') is not True or SOURCE not in SCALAR_SOURCES:
      continue
    ROOT = Path(UNIT.get('src_dir', 'src'))
    TEXT = (ROOT / SOURCE).read_text()
    HEADER = ROOT / MSL / 'MSL_Common/Include/cstddef'
    SIZE_TYPE = None
    if HEADER.exists():
      TYPES = set(re.findall(r'^typedef[ \t]+([^;\n]+?)[ \t]+size_t;', HEADER.read_text(), re.M))
      if len(TYPES) == 1:
        TYPE, = TYPES
        if supported_signature(TYPE + ' size_type(void)', 'size_type'): SIZE_TYPE = TYPE
    for NAME in SCALAR_SOURCES[SOURCE]:
      if NAME not in LINKED: continue
      SIGNATURES = set()
      PATTERN = r'^(?!static\b)([A-Za-z_][\w \t*]*?\b' + re.escape(NAME) + r'\([^()]*\))[ \t]*(?:\{|$)'
      for MATCH in re.finditer(PATTERN, TEXT, re.M):
        SIGNATURE = MATCH.group(1).strip()
        if SIZE_TYPE is not None: SIGNATURE = re.sub(r'\bsize_t\b', SIZE_TYPE, SIGNATURE)
        if supported_signature(SIGNATURE, NAME): SIGNATURES.add(SIGNATURE)
      if len(SIGNATURES) != 1:
        raise ValueError('expected one supported library signature for ' + NAME + ' in ' + SOURCE)
      SIGNATURE, = SIGNATURES
      if NAME in FOUND and FOUND[NAME] != SIGNATURE:
        raise ValueError('conflicting library signatures for ' + NAME)
      FOUND[NAME] = SIGNATURE
  for NAME,SIGNATURE in public_sdk_prototypes(json.loads(CONFIG.read_text()),LINKED):
    if NAME in FOUND and FOUND[NAME] != SIGNATURE:
      raise ValueError('conflicting library signatures for '+NAME)
    FOUND[NAME] = SIGNATURE
  return sorted(FOUND.items())
