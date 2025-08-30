_BYTE *__fastcall sub_1345(__int64 a1, size_t a2, __int64 a3, unsigned __int64 a4)
{
  _BYTE *v8; // rdi
  size_t v9; // rsi

  if ( !a1 )
    return 0;
  if ( !a3 )
    return 0;
  if ( !a2 )
    return 0;
  if ( !a4 )
    return 0;
  v8 = malloc(a2);
  if ( !v8 )
    return 0;
  v9 = 0;
  do
  {
    v8[v9] = *(_BYTE *)(a1 + v9) ^ *(_BYTE *)(a3 + v9 % a4);
    ++v9;
  }
  while ( v9 < a2 );
  return v8;
}