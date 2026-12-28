import unittest as UNITTEST
from c_tokens import C_TOKEN_RE


class TokenTests(UNITTEST.TestCase):
  def test_hexadecimal_variable_collision(SELF):
    SOURCE='s32 x = 0x03000000u; x += 0xABCDEF;'
    MATCHES=list(C_TOKEN_RE.finditer(SOURCE))
    SELF.assertEqual([M[0] for M in MATCHES],['s32','x','=','0x03000000u',';','x','+=','0xABCDEF',';'])
    EDITED=SOURCE
    for MATCH in reversed(MATCHES):
      if MATCH[0]=='x': EDITED=EDITED[:MATCH.start()]+'VALUE'+EDITED[MATCH.end():]
    SELF.assertEqual(EDITED,'s32 VALUE = 0x03000000u; VALUE += 0xABCDEF;')

  def test_suffixes_and_exponents(SELF):
    SOURCE='1.25e-3f .5F 2E+7 0x1.fp+2 17UL 0XABCDuLL 077u'
    SELF.assertEqual([M[0] for M in C_TOKEN_RE.finditer(SOURCE)],SOURCE.split())

  def test_literals_and_comments(SELF):
    SOURCE='L"x" L\'E\' u8"A" "x\\\"y" \'\\n\' /* 0xF x */ // E\nx'
    SELF.assertEqual([M[0] for M in C_TOKEN_RE.finditer(SOURCE)],['L"x"',"L'E'",'u8"A"','"x\\\"y"',"'\\n'",'/* 0xF x */','// E','x'])

  def test_operators_and_access(SELF):
    SOURCE='X->FIELD += A<<2; Y::VALUE >>= 1; X++ != 0;'
    SELF.assertEqual([M[0] for M in C_TOKEN_RE.finditer(SOURCE)],['X','->','FIELD','+=','A','<<','2',';','Y','::','VALUE','>>=','1',';','X','++','!=','0',';'])


if __name__=='__main__':
  UNITTEST.main()
