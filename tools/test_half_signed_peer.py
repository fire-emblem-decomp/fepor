from pathlib import Path as PATH
import struct as STRUCT
import unittest as UNITTEST
from unittest.mock import patch as PATCH
import mwcc_aliases as ALIASES
from test_half_signed_import import HalfSignedImportTests as BASE


class PeerHalfSignedTests(UNITTEST.TestCase):
  setUp=BASE.setUp
  invoke=BASE.invoke
  reject=BASE.reject
  rewrite=BASE.rewrite
  symbol=BASE.symbol
  record=BASE.record

  def test_replace_failure_preserves_inplace_input_provider_and_no_temp(SELF):
    SELF.OUTPUT=SELF.INPUT
    BEFORE={F:F.read_bytes() for F in SELF.ROOT.iterdir()}
    with PATCH.object(ALIASES.os,'replace',side_effect=OSError('peer simulated replace failure')):
      with SELF.assertRaisesRegex(OSError,'peer simulated replace failure'):SELF.invoke()
    SELF.assertEqual({F:F.read_bytes() for F in SELF.ROOT.iterdir()},BEFORE)

  def test_replace_failure_preserves_distinct_existing_output(SELF):
    SELF.OUTPUT.write_bytes(b'peer existing output')
    BEFORE={F:F.read_bytes() for F in SELF.ROOT.iterdir()}
    with PATCH.object(ALIASES.os,'replace',side_effect=OSError('peer simulated replace failure')):
      with SELF.assertRaisesRegex(OSError,'peer simulated replace failure'):SELF.invoke()
    SELF.assertEqual({F:F.read_bytes() for F in SELF.ROOT.iterdir()},BEFORE)

  def test_float_update_loads_stores_and_address_forms_reject_atomically(SELF):
    for WORD in [0xc4200000,0xcc200000,0xd0200000,0xd8200000,0x38200000,0x80200000]:
      with SELF.subTest(word=hex(WORD)):
        SELF.INPUT.write_bytes(SELF.ORIGINAL_INPUT)
        def CHANGE(E,H,ST,CI):
          T,=E.sec_index('.text');DATA=bytearray(E.sec_bytes(T));STRUCT.pack_into('>I',DATA,0,WORD);return {T:DATA}
        SELF.rewrite(SELF.INPUT,CHANGE);SELF.reject()

  def test_constant_section_symbol_cannot_be_weak_global_or_file(SELF):
    for INFO in [0x13,0x23,0x04]:
      with SELF.subTest(info=INFO):
        SELF.INPUT.write_bytes(SELF.ORIGINAL_INPUT);SELF.symbol(SELF.INPUT,2,'info',INFO);SELF.reject()

  def test_existing_bias_name_also_rejects_atomically(SELF):
    def CHANGE(E,H,ST,CI):
      STR=E.secs[ST]['link'];DATA=bytearray(E.sec_bytes(ST));STRUCT.pack_into('>I',DATA,8*16,len(E.sec_bytes(STR)))
      return {ST:DATA,STR:E.sec_bytes(STR)+SELF.BIAS.encode()+b'\0'}
    SELF.rewrite(SELF.INPUT,CHANGE);SELF.reject()

  def test_provider_symlink_is_rejected_without_replacing_link_or_target(SELF):
    LINK=SELF.ROOT/'provider_link.o';LINK.symlink_to(SELF.PROVIDER)
    with SELF.assertRaisesRegex(ValueError,'cannot replace its provider'):
      ALIASES.import_half_signed(SELF.INPUT,LINK,SELF.HALF,SELF.BIAS,SELF.PROVIDER)
    SELF.assertTrue(LINK.is_symlink());SELF.assertEqual(SELF.PROVIDER.read_bytes(),SELF.ORIGINAL_PROVIDER)


del BASE
if __name__=='__main__':UNITTEST.main()
