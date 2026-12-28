EXTERN __ImageBase:BYTE
EXTERN FEPOR_COVERAGE_ACTIVE:BYTE
EXTERN FEPOR_COVERAGE_BITS:BYTE
PUBLIC _penter

.code

_penter PROC
  pushfq
  cmp BYTE PTR [FEPOR_COVERAGE_ACTIVE], 0
  je inactive
  push rax
  push rcx
  mov rax, QWORD PTR [rsp + 24]
  lea rcx, __ImageBase
  sub rax, rcx
  cmp rax, 01000000h
  jae out_of_bounds
  lea rcx, FEPOR_COVERAGE_BITS
  mov BYTE PTR [rcx + rax], 1
out_of_bounds:
  pop rcx
  pop rax
inactive:
  popfq
  ret
_penter ENDP

END
