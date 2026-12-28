"""token boundaries for mechanical c and c++ source edits."""
import re as RE

C_TOKEN_RE=RE.compile(
  r'//[^\n]*|/\*.*?\*/|'
  r'(?:u8|[uUL])?"(?:\\.|[^"\\])*"|'
  r"(?:[uUL])?'(?:\\.|[^'\\])*'|"
  r'(?:[0-9]|\.[0-9])(?:[eEpP][+-]|[A-Za-z0-9_.])*|'
  r'[A-Za-z_]\w*|->|::|\+\+|--|<<=|>>=|\+=|-=|\*=|/=|%=|'
  r'&=|\|=|\^=|==|!=|<=|>=|&&|\|\||<<|>>|\S',
  RE.S,
)
