import re


KNOWN = {'void', 'char', 'int', 'short', 'long', 'float', 'double', 'signed', 'unsigned', 'const', 'volatile',
         's8', 'u8', 's16', 'u16', 's32', 'u32', 's64', 'u64', 'f32', 'f64',
         'M2C_UNK', 'M2C_UNK8', 'M2C_UNK16', 'M2C_UNK32', 'M2C_UNK64'}


def supported_signature(SIG, NAME):
  if SIG.count('(') != 1 or SIG.count(')') != 1 or '&' in SIG: return False
  RETURN, PARAMETERS = SIG.split('(', 1)
  RETURN = re.sub(r'\b%s\b' % re.escape(NAME), '', RETURN)
  if any(WORD not in KNOWN for WORD in re.findall(r'[A-Za-z_]\w*', RETURN)): return False
  PARAMETERS = PARAMETERS.rsplit(')', 1)[0]
  for PARAMETER in PARAMETERS.split(','):
    WORDS = re.findall(r'[A-Za-z_]\w*', PARAMETER)
    if WORDS and WORDS[-1] not in KNOWN:
      # a bare unknown word is a type, not a parameter name
      if len(WORDS) < 2 or not re.search(r'\b%s\s*(?:\[\s*\d*\s*\]\s*)*$' % re.escape(WORDS[-1]), PARAMETER): return False
      WORDS.pop()
      if all(WORD in ('const', 'volatile') for WORD in WORDS): return False
    if any(WORD not in KNOWN for WORD in WORDS): return False
  return True


def opaque_pointer(TYPE):
  MATCH = re.fullmatch(r'(?P<QUAL>(?:(?:const|volatile)\s+)*)'
                       r'(?:(?:struct|union)\s+)?(?P<BASE>[A-Za-z_]\w*)\s*'
                       r'(?P<PTR>(?:\*\s*(?:(?:const|volatile)\s*)*)+)'
                       r'(?P<NAME>[A-Za-z_]\w*)?\s*', TYPE.strip())
  if not MATCH or MATCH['BASE'] in KNOWN: return None
  return MATCH['QUAL'] + 'void ' + MATCH['PTR'] + (MATCH['NAME'] or '')


def normalize_signature(SIG, NAME):
  MATCH = re.fullmatch(r'([^()]+)\(([^()]*)\)', SIG)
  if not MATCH or '&' in SIG: return None
  if supported_signature(SIG, NAME): return SIG
  HEAD, PARAMETERS = MATCH.groups()
  if not HEAD.rstrip().endswith(NAME): return None
  RETURN = HEAD.rstrip()[:-len(NAME)].strip()
  NORMAL_RETURN = RETURN
  if not supported_signature(RETURN + ' ' + NAME + '(void)', NAME):
    NORMAL_RETURN = opaque_pointer(RETURN)
    if NORMAL_RETURN is None: return None
  NORMAL_PARAMETERS = []
  for PARAMETER in PARAMETERS.split(','):
    PARAMETER = PARAMETER.strip()
    if not supported_signature('void ' + NAME + '(' + PARAMETER + ')', NAME):
      PARAMETER = opaque_pointer(PARAMETER)
      if PARAMETER is None: return None
    NORMAL_PARAMETERS.append(PARAMETER)
  # unknown by-value types can have a different calling convention
  RESULT = NORMAL_RETURN + ' ' + NAME + '(' + ', '.join(NORMAL_PARAMETERS) + ')'
  return RESULT if supported_signature(RESULT, NAME) else None
