__int64 __fastcall main(int a1, char **a2, char **a3)
{
  const char *v3; // rdi
  ssize_t v4; // rax
  bool v5; // zf
  unsigned __int8 *v6; // rbx
  __int64 i; // rbp
  int v8; // edi
  int pipedes[2]; // [rsp+Ch] [rbp-8Ch] BYREF
  char buf[100]; // [rsp+14h] [rbp-84h] BYREF
  unsigned __int64 v12; // [rsp+78h] [rbp-20h]

  v12 = __readfsqword(0x28u);
  v3 = "pipe";
  if ( pipe(pipedes) == -1 )
    goto LABEL_4;
  if ( dup2(pipedes[0], 69) == -1 )
  {
    v3 = "dup2";
    goto LABEL_4;
  }
  close(pipedes[0]);
  while ( 1 )
  {
    v4 = read(69, buf, 0x63u);
    if ( v4 <= 0 )
      break;
    v5 = *((_BYTE *)&pipedes[1] + v4 + 3) == 10;
    buf[v4] = 0;
    if ( v5 )
      *((_BYTE *)&pipedes[1] + v4 + 3) = 0;
    if ( !strcmp(buf, "/flag") )
    {
      v6 = (unsigned __int8 *)sub_1345(&unk_2030, 26, "YnJ1aA==", 8);
      if ( v6 )
      {
        for ( i = 0; i != 26; ++i )
        {
          v8 = v6[i];
          putchar(v8);
        }
        free(v6);
      }
    }
  }
  v3 = "read";
  if ( v4 == -1 )
  {
LABEL_4:
    perror(v3);
    exit(1);
  }
  close(pipedes[1]);
  return 0;
}