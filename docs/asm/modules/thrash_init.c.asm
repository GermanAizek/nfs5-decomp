; Module: thrash_init.c
; Total Matched Functions: 5
; Target: Porsche.exe

; Function: sub_00464390
; Address:  0x00464390 - 0x004645D0 (576 bytes)
; Module:   thrash_init.c
; Target:   Porsche.exe (MSVC 6.0 / Win32 PE)
.intel_syntax noprefix
_sub_00464390:
  00464390:  83 ec 3c              sub     esp, 0x3c
  00464393:  8b 15 e4 52 65 00     mov     edx, dword ptr [0x6552e4]
  00464399:  33 c0                 xor     eax, eax
  0046439B:  83 fa 01              cmp     edx, 1
  0046439E:  53                    push    ebx
  0046439F:  0f 94 c0              sete    al
  004643A2:  33 db                 xor     ebx, ebx
  004643A4:  8d 4c 24 10           lea     ecx, [esp + 0x10]
  004643A8:  53                    push    ebx
  004643A9:  89 44 24 10           mov     dword ptr [esp + 0x10], eax
  004643AD:  e8 4e f0 00 00        call    0x473400
  004643B2:  8b 54 24 0c           mov     edx, dword ptr [esp + 0xc]
  004643B6:  89 5c 24 08           mov     dword ptr [esp + 8], ebx
  004643BA:  3b d3                 cmp     edx, ebx
  004643BC:  0f 8c 86 01 00 00     jl      0x464548
  004643C2:  55                    push    ebp
  004643C3:  56                    push    esi
  004643C4:  c0 e2 07              shl     dl, 7
  004643C7:  57                    push    edi
  004643C8:  88 54 24 13           mov     byte ptr [esp + 0x13], dl
  004643CC:  bd 74 5d 62 00        mov     ebp, 0x625d74
  004643D1:  eb 04                 jmp     0x4643d7
  004643D3:  8a 54 24 13           mov     dl, byte ptr [esp + 0x13]
  004643D7:  a1 fc 52 65 00        mov     eax, dword ptr [0x6552fc]
  004643DC:  8b cd                 mov     ecx, ebp
  004643DE:  8d 7d 68              lea     edi, [ebp + 0x68]
  004643E1:  80 ca 20              or      dl, 0x20
  004643E4:  8b 04 85 e0 6a 5e 00  mov     eax, dword ptr [eax*4 + 0x5e6ae0]
  004643EB:  89 45 ec              mov     dword ptr [ebp - 0x14], eax
  004643EE:  89 45 f0              mov     dword ptr [ebp - 0x10], eax
  004643F1:  8b 45 ec              mov     eax, dword ptr [ebp - 0x14]
  004643F4:  05 30 03 00 00        add     eax, 0x330
  004643F9:  8b 30                 mov     esi, dword ptr [eax]
  004643FB:  89 31                 mov     dword ptr [ecx], esi
  004643FD:  8b 70 04              mov     esi, dword ptr [eax + 4]
  00464400:  89 71 04              mov     dword ptr [ecx + 4], esi
  00464403:  8b 40 08              mov     eax, dword ptr [eax + 8]
  00464406:  89 41 08              mov     dword ptr [ecx + 8], eax
  00464409:  89 5d 0c              mov     dword ptr [ebp + 0xc], ebx
  0046440C:  8b 4d ec              mov     ecx, dword ptr [ebp - 0x14]
  0046440F:  8d 45 10              lea     eax, [ebp + 0x10]
  00464412:  81 c1 30 03 00 00     add     ecx, 0x330
  00464418:  8b 31                 mov     esi, dword ptr [ecx]
  0046441A:  89 30                 mov     dword ptr [eax], esi
  0046441C:  8b 71 04              mov     esi, dword ptr [ecx + 4]
  0046441F:  89 70 04              mov     dword ptr [eax + 4], esi
  00464422:  8b 49 08              mov     ecx, dword ptr [ecx + 8]
  00464425:  89 48 08              mov     dword ptr [eax + 8], ecx
  00464428:  89 5d 1c              mov     dword ptr [ebp + 0x1c], ebx
  0046442B:  b8 00 00 16 42        mov     eax, 0x42160000
  00464430:  89 5d 20              mov     dword ptr [ebp + 0x20], ebx
  00464433:  89 45 24              mov     dword ptr [ebp + 0x24], eax
  00464436:  89 45 64              mov     dword ptr [ebp + 0x64], eax
  00464439:  89 5d 28              mov     dword ptr [ebp + 0x28], ebx
  0046443C:  89 5d 2c              mov     dword ptr [ebp + 0x2c], ebx
  0046443F:  89 45 44              mov     dword ptr [ebp + 0x44], eax
  00464442:  c7 45 48 00 00 00 3f  mov     dword ptr [ebp + 0x48], 0x3f000000
  00464449:  8b 75 ec              mov     esi, dword ptr [ebp - 0x14]
  0046444C:  b9 09 00 00 00        mov     ecx, 9
  00464451:  81 c6 64 03 00 00     add     esi, 0x364
  00464457:  f3 a5                 rep movsd dword ptr es:[edi], dword ptr [esi]
  00464459:  89 9d 8c 00 00 00     mov     dword ptr [ebp + 0x8c], ebx
  0046445F:  8b 45 ec              mov     eax, dword ptr [ebp - 0x14]
  00464462:  05 30 03 00 00        add     eax, 0x330
  00464467:  8d 8d 90 00 00 00     lea     ecx, [ebp + 0x90]
  0046446D:  8b 30                 mov     esi, dword ptr [eax]
  0046446F:  89 31                 mov     dword ptr [ecx], esi
  00464471:  8b 70 04              mov     esi, dword ptr [eax + 4]
  00464474:  89 71 04              mov     dword ptr [ecx + 4], esi
  00464477:  8b 40 08              mov     eax, dword ptr [eax + 8]
  0046447A:  89 41 08              mov     dword ptr [ecx + 8], eax
  0046447D:  8b 4d ec              mov     ecx, dword ptr [ebp - 0x14]
  00464480:  81 c1 30 03 00 00     add     ecx, 0x330
  00464486:  8d 85 9c 00 00 00     lea     eax, [ebp + 0x9c]
  0046448C:  8b 31                 mov     esi, dword ptr [ecx]
  0046448E:  89 30                 mov     dword ptr [eax], esi
  00464490:  8b 71 04              mov     esi, dword ptr [ecx + 4]
  00464493:  89 70 04              mov     dword ptr [eax + 4], esi
  00464496:  8b 49 08              mov     ecx, dword ptr [ecx + 8]
  00464499:  89 48 08              mov     dword ptr [eax + 8], ecx
  0046449C:  66 c7 85 a8 00 00 00 0e 00  mov     word ptr [ebp + 0xa8], 0xe
  004644A5:  66 89 9d aa 00 00 00  mov     word ptr [ebp + 0xaa], bx
  004644AC:  88 95 ac 00 00 00     mov     byte ptr [ebp + 0xac], dl
  004644B2:  88 9d ad 00 00 00     mov     byte ptr [ebp + 0xad], bl
  004644B8:  88 9d ae 00 00 00     mov     byte ptr [ebp + 0xae], bl
  004644BE:  8a 95 af 00 00 00     mov     dl, byte ptr [ebp + 0xaf]
  004644C4:  8d 44 24 1c           lea     eax, [esp + 0x1c]
  004644C8:  80 e2 f0              and     dl, 0xf0
  004644CB:  50                    push    eax
  004644CC:  88 95 af 00 00 00     mov     byte ptr [ebp + 0xaf], dl
  004644D2:  8a 15 d8 d5 5c 00     mov     dl, byte ptr [0x5cd5d8]
  004644D8:  66 89 9d b0 00 00 00  mov     word ptr [ebp + 0xb0], bx
  004644DF:  66 89 9d b2 00 00 00  mov     word ptr [ebp + 0xb2], bx
  004644E6:  66 89 9d b4 00 00 00  mov     word ptr [ebp + 0xb4], bx
  004644ED:  88 95 b6 00 00 00     mov     byte ptr [ebp + 0xb6], dl
  004644F3:  c7 85 b8 00 00 00 66 66 66 3f  mov     dword ptr [ebp + 0xb8], 0x3f666666
  004644FD:  89 9d bc 00 00 00     mov     dword ptr [ebp + 0xbc], ebx
  00464503:  c6 85 c0 00 00 00 ff  mov     byte ptr [ebp + 0xc0], 0xff
  0046450A:  8d 8d c8 00 00 00     lea     ecx, [ebp + 0xc8]
  00464510:  c7 85 c4 00 00 00 40 00 00 00  mov     dword ptr [ebp + 0xc4], 0x40
  0046451A:  e8 71 ef 00 00        call    0x473490
  0046451F:  8b 4c 24 14           mov     ecx, dword ptr [esp + 0x14]
  00464523:  8d 71 01              lea     esi, [ecx + 1]
  00464526:  56                    push    esi
  00464527:  e8 a4 1a 00 00        call    0x465fd0
  0046452C:  8b 44 24 1c           mov     eax, dword ptr [esp + 0x1c]
  00464530:  83 c4 04              add     esp, 4
  00464533:  81 c5 0c 01 00 00     add     ebp, 0x10c
  00464539:  3b f0                 cmp     esi, eax
  0046453B:  89 74 24 14           mov     dword ptr [esp + 0x14], esi
  0046453F:  0f 8e 8e fe ff ff     jle     0x4643d3
  00464545:  5f                    pop     edi
  00464546:  5e                    pop     esi
  00464547:  5d                    pop     ebp
  00464548:  8b 15 fc 52 65 00     mov     edx, dword ptr [0x6552fc]
  0046454E:  68 60 d7 5c 00        push    0x5cd760
  00464553:  68 24 53 65 00        push    0x655324
  00464558:  8b 04 95 e0 6a 5e 00  mov     eax, dword ptr [edx*4 + 0x5e6ae0]
  0046455F:  8d 88 e8 10 00 00     lea     ecx, [eax + 0x10e8]
  00464565:  05 f4 10 00 00        add     eax, 0x10f4
  0046456A:  8b 11                 mov     edx, dword ptr [ecx]
  0046456C:  89 15 20 d6 5c 00     mov     dword ptr [0x5cd620], edx
  00464572:  8b 51 04              mov     edx, dword ptr [ecx + 4]
  00464575:  89 15 24 d6 5c 00     mov     dword ptr [0x5cd624], edx
  0046457B:  8b 49 08              mov     ecx, dword ptr [ecx + 8]
  0046457E:  89 0d 28 d6 5c 00     mov     dword ptr [0x5cd628], ecx
  00464584:  8b 10                 mov     edx, dword ptr [eax]
  00464586:  89 15 ac 5d 62 00     mov     dword ptr [0x625dac], edx
  0046458C:  8b 48 04              mov     ecx, dword ptr [eax + 4]
  0046458F:  89 0d b0 5d 62 00     mov     dword ptr [0x625db0], ecx
  00464595:  8b 50 08              mov     edx, dword ptr [eax + 8]
  00464598:  89 15 b4 5d 62 00     mov     dword ptr [0x625db4], edx
  0046459E:  e8 4d 81 14 00        call    0x5ac6f0
  004645A3:  83 c4 08              add     esp, 8
  004645A6:  f7 d8                 neg     eax
  004645A8:  1b c0                 sbb     eax, eax
  004645AA:  f7 d8                 neg     eax
  004645AC:  a3 84 d5 5c 00        mov     dword ptr [0x5cd584], eax
  004645B1:  e8 5a f9 ff ff        call    0x463f10
  004645B6:  8d 4c 24 10           lea     ecx, [esp + 0x10]
  004645BA:  e8 41 ca f9 ff        call    0x401000
  004645BF:  5b                    pop     ebx
  004645C0:  83 c4 3c              add     esp, 0x3c
  004645C3:  c3                    ret     
  004645C4:  90                    nop     
  004645C5:  90                    nop     
  004645C6:  90                    nop     
  004645C7:  90                    nop     
  004645C8:  90                    nop     
  004645C9:  90                    nop     
  004645CA:  90                    nop     
  004645CB:  90                    nop     
  004645CC:  90                    nop     
  004645CD:  90                    nop     
  004645CE:  90                    nop     
  004645CF:  90                    nop     

; Function: sub_004677D0
; Address:  0x004677D0 - 0x00467A60 (656 bytes)
; Module:   thrash_init.c
; Target:   Porsche.exe (MSVC 6.0 / Win32 PE)
.intel_syntax noprefix
_sub_004677D0:
  004677D0:  81 ec 30 01 00 00     sub     esp, 0x130
  004677D6:  68 18 01 00 00        push    0x118
  004677DB:  e8 b0 5c 13 00        call    0x59d490
  004677E0:  83 c4 04              add     esp, 4
  004677E3:  85 c0                 test    eax, eax
  004677E5:  74 17                 je      0x4677fe
  004677E7:  8b 0d c0 4e 5d 00     mov     ecx, dword ptr [0x5d4ec0]
  004677ED:  8b 15 bc 4e 5d 00     mov     edx, dword ptr [0x5d4ebc]
  004677F3:  51                    push    ecx
  004677F4:  52                    push    edx
  004677F5:  8b c8                 mov     ecx, eax
  004677F7:  e8 64 02 00 00        call    0x467a60
  004677FC:  eb 02                 jmp     0x467800
  004677FE:  33 c0                 xor     eax, eax
  00467800:  53                    push    ebx
  00467801:  55                    push    ebp
  00467802:  56                    push    esi
  00467803:  a3 7c 92 65 00        mov     dword ptr [0x65927c], eax
  00467808:  57                    push    edi
  00467809:  8b e8                 mov     ebp, eax
  0046780B:  bf 18 59 65 00        mov     edi, 0x655918
  00467810:  83 c9 ff              or      ecx, 0xffffffff
  00467813:  33 c0                 xor     eax, eax
  00467815:  8d 54 24 10           lea     edx, [esp + 0x10]
  00467819:  f2 ae                 repne scasb al, byte ptr es:[edi]
  0046781B:  f7 d1                 not     ecx
  0046781D:  2b f9                 sub     edi, ecx
  0046781F:  8b c1                 mov     eax, ecx
  00467821:  8b f7                 mov     esi, edi
  00467823:  8b fa                 mov     edi, edx
  00467825:  c1 e9 02              shr     ecx, 2
  00467828:  f3 a5                 rep movsd dword ptr es:[edi], dword ptr [esi]
  0046782A:  8b c8                 mov     ecx, eax
  0046782C:  83 e1 03              and     ecx, 3
  0046782F:  f3 a4                 rep movsb byte ptr es:[edi], byte ptr [esi]
  00467831:  8b 55 00              mov     edx, dword ptr [ebp]
  00467834:  8b cd                 mov     ecx, ebp
  00467836:  ff 12                 call    dword ptr [edx]
  00467838:  be bc d7 5c 00        mov     esi, 0x5cd7bc
  0046783D:  b8 18 59 65 00        mov     eax, 0x655918
  00467842:  8a 10                 mov     dl, byte ptr [eax]
  00467844:  8a 1e                 mov     bl, byte ptr [esi]
  00467846:  8a ca                 mov     cl, dl
  00467848:  3a d3                 cmp     dl, bl
  0046784A:  75 1e                 jne     0x46786a
  0046784C:  84 c9                 test    cl, cl
  0046784E:  74 16                 je      0x467866
  00467850:  8a 50 01              mov     dl, byte ptr [eax + 1]
  00467853:  8a 5e 01              mov     bl, byte ptr [esi + 1]
  00467856:  8a ca                 mov     cl, dl
  00467858:  3a d3                 cmp     dl, bl
  0046785A:  75 0e                 jne     0x46786a
  0046785C:  83 c0 02              add     eax, 2
  0046785F:  83 c6 02              add     esi, 2
  00467862:  84 c9                 test    cl, cl
  00467864:  75 dc                 jne     0x467842
  00467866:  33 c0                 xor     eax, eax
  00467868:  eb 05                 jmp     0x46786f
  0046786A:  1b c0                 sbb     eax, eax
  0046786C:  83 d8 ff              sbb     eax, -1
  0046786F:  85 c0                 test    eax, eax
  00467871:  0f 85 ef 00 00 00     jne     0x467966
  00467877:  8d 44 24 10           lea     eax, [esp + 0x10]
  0046787B:  8b cd                 mov     ecx, ebp
  0046787D:  50                    push    eax
  0046787E:  6a 00                 push    0
  00467880:  e8 3b ee 04 00        call    0x4b66c0
  00467885:  8d 7c 24 10           lea     edi, [esp + 0x10]
  00467889:  83 c9 ff              or      ecx, 0xffffffff
  0046788C:  33 c0                 xor     eax, eax
  0046788E:  f2 ae                 repne scasb al, byte ptr es:[edi]
  00467890:  f7 d1                 not     ecx
  00467892:  49                    dec     ecx
  00467893:  75 19                 jne     0x4678ae
  00467895:  50                    push    eax
  00467896:  68 b4 d7 5c 00        push    0x5cd7b4
  0046789B:  68 8c d7 5c 00        push    0x5cd78c
  004678A0:  50                    push    eax
  004678A1:  ff 15 88 02 5b 00     call    dword ptr [0x5b0288]
  004678A7:  6a 01                 push    1
  004678A9:  e8 d0 90 13 00        call    0x5a097e
  004678AE:  be 88 d7 5c 00        mov     esi, 0x5cd788
  004678B3:  8d 44 24 10           lea     eax, [esp + 0x10]
  004678B7:  8a 10                 mov     dl, byte ptr [eax]
  004678B9:  8a 1e                 mov     bl, byte ptr [esi]
  004678BB:  8a ca                 mov     cl, dl
  004678BD:  3a d3                 cmp     dl, bl
  004678BF:  75 1e                 jne     0x4678df
  004678C1:  84 c9                 test    cl, cl
  004678C3:  74 16                 je      0x4678db
  004678C5:  8a 50 01              mov     dl, byte ptr [eax + 1]
  004678C8:  8a 5e 01              mov     bl, byte ptr [esi + 1]
  004678CB:  8a ca                 mov     cl, dl
  004678CD:  3a d3                 cmp     dl, bl
  004678CF:  75 0e                 jne     0x4678df
  004678D1:  83 c0 02              add     eax, 2
  004678D4:  83 c6 02              add     esi, 2
  004678D7:  84 c9                 test    cl, cl
  004678D9:  75 dc                 jne     0x4678b7
  004678DB:  33 c0                 xor     eax, eax
  004678DD:  eb 05                 jmp     0x4678e4
  004678DF:  1b c0                 sbb     eax, eax
  004678E1:  83 d8 ff              sbb     eax, -1
  004678E4:  85 c0                 test    eax, eax
  004678E6:  75 3b                 jne     0x467923
  004678E8:  6a 01                 push    1
  004678EA:  8b cd                 mov     ecx, ebp
  004678EC:  e8 cf ee 04 00        call    0x4b67c0
  004678F1:  8b d8                 mov     ebx, eax
  004678F3:  bf 2c ac 5c 00        mov     edi, 0x5cac2c
  004678F8:  83 c9 ff              or      ecx, 0xffffffff
  004678FB:  33 c0                 xor     eax, eax
  004678FD:  f2 ae                 repne scasb al, byte ptr es:[edi]
  004678FF:  f7 d1                 not     ecx
  00467901:  2b f9                 sub     edi, ecx
  00467903:  8d 54 24 10           lea     edx, [esp + 0x10]
  00467907:  8b f7                 mov     esi, edi
  00467909:  8b fa                 mov     edi, edx
  0046790B:  8b d1                 mov     edx, ecx
  0046790D:  83 c9 ff              or      ecx, 0xffffffff
  00467910:  f2 ae                 repne scasb al, byte ptr es:[edi]
  00467912:  8b ca                 mov     ecx, edx
  00467914:  4f                    dec     edi
  00467915:  c1 e9 02              shr     ecx, 2
  00467918:  f3 a5                 rep movsd dword ptr es:[edi], dword ptr [esi]
  0046791A:  8b ca                 mov     ecx, edx
  0046791C:  83 e1 03              and     ecx, 3
  0046791F:  f3 a4                 rep movsb byte ptr es:[edi], byte ptr [esi]
  00467921:  eb 02                 jmp     0x467925
  00467923:  33 db                 xor     ebx, ebx
  00467925:  bf 84 d7 5c 00        mov     edi, 0x5cd784
  0046792A:  83 c9 ff              or      ecx, 0xffffffff
  0046792D:  33 c0                 xor     eax, eax
  0046792F:  8d 54 24 10           lea     edx, [esp + 0x10]
  00467933:  f2 ae                 repne scasb al, byte ptr es:[edi]
  00467935:  f7 d1                 not     ecx
  00467937:  2b f9                 sub     edi, ecx
  00467939:  8b f7                 mov     esi, edi
  0046793B:  8b fa                 mov     edi, edx
  0046793D:  8b d1                 mov     edx, ecx
  0046793F:  83 c9 ff              or      ecx, 0xffffffff
  00467942:  f2 ae                 repne scasb al, byte ptr es:[edi]
  00467944:  8b ca                 mov     ecx, edx
  00467946:  4f                    dec     edi
  00467947:  c1 e9 02              shr     ecx, 2
  0046794A:  f3 a5                 rep movsd dword ptr es:[edi], dword ptr [esi]
  0046794C:  8b ca                 mov     ecx, edx
  0046794E:  8d 84 24 80 00 00 00  lea     eax, [esp + 0x80]
  00467955:  83 e1 03              and     ecx, 3
  00467958:  50                    push    eax
  00467959:  f3 a4                 rep movsb byte ptr es:[edi], byte ptr [esi]
  0046795B:  6a 02                 push    2
  0046795D:  8b cd                 mov     ecx, ebp
  0046795F:  e8 5c ed 04 00        call    0x4b66c0
  00467964:  eb 29                 jmp     0x46798f
  00467966:  8b 0d 2c 59 65 00     mov     ecx, dword ptr [0x65592c]
  0046796C:  8b 15 28 59 65 00     mov     edx, dword ptr [0x655928]
  00467972:  8b 1d 38 59 65 00     mov     ebx, dword ptr [0x655938]
  00467978:  51                    push    ecx
  00467979:  52                    push    edx
  0046797A:  8d 84 24 88 00 00 00  lea     eax, [esp + 0x88]
  00467981:  68 7c d7 5c 00        push    0x5cd77c
  00467986:  50                    push    eax
  00467987:  e8 43 7b 13 00        call    0x59f4cf
  0046798C:  83 c4 10              add     esp, 0x10
  0046798F:  8b 3d e4 91 65 00     mov     edi, dword ptr [0x6591e4]
  00467995:  83 c9 ff              or      ecx, 0xffffffff
  00467998:  33 c0                 xor     eax, eax
  0046799A:  8d 94 24 d0 00 00 00  lea     edx, [esp + 0xd0]
  004679A1:  f2 ae                 repne scasb al, byte ptr es:[edi]
  004679A3:  f7 d1                 not     ecx
  004679A5:  2b f9                 sub     edi, ecx
  004679A7:  8b c1                 mov     eax, ecx
  004679A9:  8b f7                 mov     esi, edi
  004679AB:  8b fa                 mov     edi, edx
  004679AD:  8d 94 24 d0 00 00 00  lea     edx, [esp + 0xd0]
  004679B4:  c1 e9 02              shr     ecx, 2
  004679B7:  f3 a5                 rep movsd dword ptr es:[edi], dword ptr [esi]
  004679B9:  8b c8                 mov     ecx, eax
  004679BB:  33 c0                 xor     eax, eax
  004679BD:  83 e1 03              and     ecx, 3
  004679C0:  f3 a4                 rep movsb byte ptr es:[edi], byte ptr [esi]
  004679C2:  8d 7c 24 10           lea     edi, [esp + 0x10]
  004679C6:  83 c9 ff              or      ecx, 0xffffffff
  004679C9:  f2 ae                 repne scasb al, byte ptr es:[edi]
  004679CB:  f7 d1                 not     ecx
  004679CD:  2b f9                 sub     edi, ecx
  004679CF:  8b f7                 mov     esi, edi
  004679D1:  8b fa                 mov     edi, edx
  004679D3:  8b d1                 mov     edx, ecx
  004679D5:  83 c9 ff              or      ecx, 0xffffffff
  004679D8:  f2 ae                 repne scasb al, byte ptr es:[edi]
  004679DA:  8b ca                 mov     ecx, edx
  004679DC:  4f                    dec     edi
  004679DD:  c1 e9 02              shr     ecx, 2
  004679E0:  f3 a5                 rep movsd dword ptr es:[edi], dword ptr [esi]
  004679E2:  8b ca                 mov     ecx, edx
  004679E4:  83 e1 03              and     ecx, 3
  004679E7:  f3 a4                 rep movsb byte ptr es:[edi], byte ptr [esi]
  004679E9:  8b cd                 mov     ecx, ebp
  004679EB:  e8 b0 ec 04 00        call    0x4b66a0
  004679F0:  a1 10 60 62 00        mov     eax, dword ptr [0x626010]
  004679F5:  85 c0                 test    eax, eax
  004679F7:  75 34                 jne     0x467a2d
  004679F9:  68 80 00 00 00        push    0x80
  004679FE:  e8 8d 5a 13 00        call    0x59d490
  00467A03:  83 c4 04              add     esp, 4
  00467A06:  85 c0                 test    eax, eax
  00467A08:  74 1c                 je      0x467a26
  00467A0A:  8d 8c 24 80 00 00 00  lea     ecx, [esp + 0x80]
  00467A11:  8d 94 24 d0 00 00 00  lea     edx, [esp + 0xd0]
  00467A18:  51                    push    ecx
  00467A19:  6a 00                 push    0
  00467A1B:  53                    push    ebx
  00467A1C:  52                    push    edx
  00467A1D:  8b c8                 mov     ecx, eax
  00467A1F:  e8 1c 01 00 00        call    0x467b40
  00467A24:  eb 02                 jmp     0x467a28
  00467A26:  33 c0                 xor     eax, eax
  00467A28:  a3 10 60 62 00        mov     dword ptr [0x626010], eax
  00467A2D:  8b 48 74              mov     ecx, dword ptr [eax + 0x74]
  00467A30:  8b 50 7c              mov     edx, dword ptr [eax + 0x7c]
  00467A33:  51                    push    ecx
  00467A34:  52                    push    edx
  00467A35:  e8 16 eb 04 00        call    0x4b6550
  00467A3A:  83 c4 08              add     esp, 8
  00467A3D:  e8 8e e6 ff ff        call    0x4660d0
  00467A42:  e8 a9 24 fe ff        call    0x449ef0
  00467A47:  5f                    pop     edi
  00467A48:  5e                    pop     esi
  00467A49:  5d                    pop     ebp
  00467A4A:  5b                    pop     ebx
  00467A4B:  81 c4 30 01 00 00     add     esp, 0x130
  00467A51:  c3                    ret     
  00467A52:  90                    nop     
  00467A53:  90                    nop     
  00467A54:  90                    nop     
  00467A55:  90                    nop     
  00467A56:  90                    nop     
  00467A57:  90                    nop     
  00467A58:  90                    nop     
  00467A59:  90                    nop     
  00467A5A:  90                    nop     
  00467A5B:  90                    nop     
  00467A5C:  90                    nop     
  00467A5D:  90                    nop     
  00467A5E:  90                    nop     
  00467A5F:  90                    nop     

; Function: sub_00467AA0
; Address:  0x00467AA0 - 0x00467B30 (144 bytes)
; Module:   thrash_init.c
; Target:   Porsche.exe (MSVC 6.0 / Win32 PE)
.intel_syntax noprefix
_sub_00467AA0:
  00467AA0:  56                    push    esi
  00467AA1:  e8 1a eb 04 00        call    0x4b65c0
  00467AA6:  e8 55 e6 ff ff        call    0x466100
  00467AAB:  8b 35 10 60 62 00     mov     esi, dword ptr [0x626010]
  00467AB1:  85 f6                 test    esi, esi
  00467AB3:  74 56                 je      0x467b0b
  00467AB5:  57                    push    edi
  00467AB6:  8b 7e 7c              mov     edi, dword ptr [esi + 0x7c]
  00467AB9:  85 ff                 test    edi, edi
  00467ABB:  74 10                 je      0x467acd
  00467ABD:  8b cf                 mov     ecx, edi
  00467ABF:  e8 8c f8 0c 00        call    0x537350
  00467AC4:  57                    push    edi
  00467AC5:  e8 26 5a 13 00        call    0x59d4f0
  00467ACA:  83 c4 04              add     esp, 4
  00467ACD:  8b 4e 70              mov     ecx, dword ptr [esi + 0x70]
  00467AD0:  85 c9                 test    ecx, ecx
  00467AD2:  74 06                 je      0x467ada
  00467AD4:  8b 01                 mov     eax, dword ptr [ecx]
  00467AD6:  6a 01                 push    1
  00467AD8:  ff 10                 call    dword ptr [eax]
  00467ADA:  8b 7e 6c              mov     edi, dword ptr [esi + 0x6c]
  00467ADD:  85 ff                 test    edi, edi
  00467ADF:  74 10                 je      0x467af1
  00467AE1:  8b cf                 mov     ecx, edi
  00467AE3:  e8 18 6f 0d 00        call    0x53ea00
  00467AE8:  57                    push    edi
  00467AE9:  e8 02 5a 13 00        call    0x59d4f0
  00467AEE:  83 c4 04              add     esp, 4
  00467AF1:  8d 4e 34              lea     ecx, [esi + 0x34]
  00467AF4:  e8 e7 ec ff ff        call    0x4667e0
  00467AF9:  8d 4e 14              lea     ecx, [esi + 0x14]
  00467AFC:  e8 df ec ff ff        call    0x4667e0
  00467B01:  56                    push    esi
  00467B02:  e8 e9 59 13 00        call    0x59d4f0
  00467B07:  83 c4 04              add     esp, 4
  00467B0A:  5f                    pop     edi
  00467B0B:  c7 05 10 60 62 00 00 00 00 00  mov     dword ptr [0x626010], 0
  00467B15:  e8 c6 7a 01 00        call    0x47f5e0
  00467B1A:  8b 0d 7c 92 65 00     mov     ecx, dword ptr [0x65927c]
  00467B20:  5e                    pop     esi
  00467B21:  85 c9                 test    ecx, ecx
  00467B23:  74 07                 je      0x467b2c
  00467B25:  8b 11                 mov     edx, dword ptr [ecx]
  00467B27:  6a 01                 push    1
  00467B29:  ff 52 04              call    dword ptr [edx + 4]
  00467B2C:  c3                    ret     
  00467B2D:  90                    nop     
  00467B2E:  90                    nop     
  00467B2F:  90                    nop     

; Function: sub_00467B40
; Address:  0x00467B40 - 0x004680A7 (1383 bytes)
; Module:   thrash_init.c
; Target:   Porsche.exe (MSVC 6.0 / Win32 PE)
.intel_syntax noprefix
_sub_00467B40:
  00467B40:  81 ec a4 00 00 00     sub     esp, 0xa4
  00467B46:  53                    push    ebx
  00467B47:  55                    push    ebp
  00467B48:  56                    push    esi
  00467B49:  8b f1                 mov     esi, ecx
  00467B4B:  57                    push    edi
  00467B4C:  33 db                 xor     ebx, ebx
  00467B4E:  8d 7e 14              lea     edi, [esi + 0x14]
  00467B51:  89 1e                 mov     dword ptr [esi], ebx
  00467B53:  8b cf                 mov     ecx, edi
  00467B55:  c7 46 04 9a 99 19 3e  mov     dword ptr [esi + 4], 0x3e19999a
  00467B5C:  c7 46 08 00 00 2f 44  mov     dword ptr [esi + 8], 0x442f0000
  00467B63:  89 5e 10              mov     dword ptr [esi + 0x10], ebx
  00467B66:  e8 f5 ea ff ff        call    0x466660
  00467B6B:  8d 4e 34              lea     ecx, [esi + 0x34]
  00467B6E:  e8 ed ea ff ff        call    0x466660
  00467B73:  89 7e 54              mov     dword ptr [esi + 0x54], edi
  00467B76:  e8 25 c6 0e 00        call    0x5541a0
  00467B7B:  89 46 58              mov     dword ptr [esi + 0x58], eax
  00467B7E:  8a 84 24 c0 00 00 00  mov     al, byte ptr [esp + 0xc0]
  00467B85:  89 5e 5c              mov     dword ptr [esi + 0x5c], ebx
  00467B88:  88 46 60              mov     byte ptr [esi + 0x60], al
  00467B8B:  89 5e 64              mov     dword ptr [esi + 0x64], ebx
  00467B8E:  c7 46 68 01 00 00 00  mov     dword ptr [esi + 0x68], 1
  00467B95:  89 5e 6c              mov     dword ptr [esi + 0x6c], ebx
  00467B98:  89 5e 70              mov     dword ptr [esi + 0x70], ebx
  00467B9B:  89 5e 74              mov     dword ptr [esi + 0x74], ebx
  00467B9E:  89 35 10 60 62 00     mov     dword ptr [0x626010], esi
  00467BA4:  e8 f7 c5 0e 00        call    0x5541a0
  00467BA9:  89 1d 8c ca 5d 00     mov     dword ptr [0x5dca8c], ebx
  00467BAF:  ff 15 78 02 5b 00     call    dword ptr [0x5b0278]
  00467BB5:  8b f8                 mov     edi, eax
  00467BB7:  57                    push    edi
  00467BB8:  ff 15 6c 02 5b 00     call    dword ptr [0x5b026c]
  00467BBE:  8b e8                 mov     ebp, eax
  00467BC0:  6a 0c                 push    0xc
  00467BC2:  55                    push    ebp
  00467BC3:  ff 15 48 00 5b 00     call    dword ptr [0x5b0048]
  00467BC9:  55                    push    ebp
  00467BCA:  57                    push    edi
  00467BCB:  8b d8                 mov     ebx, eax
  00467BCD:  ff 15 8c 02 5b 00     call    dword ptr [0x5b028c]
  00467BD3:  8b 3d 88 02 5b 00     mov     edi, dword ptr [0x5b0288]
  00467BD9:  83 fb 08              cmp     ebx, 8
  00467BDC:  7d 2e                 jge     0x467c0c
  00467BDE:  53                    push    ebx
  00467BDF:  8d 4c 24 38           lea     ecx, [esp + 0x38]
  00467BE3:  68 bc d8 5c 00        push    0x5cd8bc
  00467BE8:  51                    push    ecx
  00467BE9:  e8 e1 78 13 00        call    0x59f4cf
  00467BEE:  83 c4 0c              add     esp, 0xc
  00467BF1:  8d 54 24 34           lea     edx, [esp + 0x34]
  00467BF5:  33 db                 xor     ebx, ebx
  00467BF7:  68 30 10 05 00        push    0x51030
  00467BFC:  68 a4 d8 5c 00        push    0x5cd8a4
  00467C01:  52                    push    edx
  00467C02:  53                    push    ebx
  00467C03:  ff d7                 call    edi
  00467C05:  e8 46 dd 0e 00        call    0x555950
  00467C0A:  eb 02                 jmp     0x467c0e
  00467C0C:  33 db                 xor     ebx, ebx
  00467C0E:  8b 84 24 b8 00 00 00  mov     eax, dword ptr [esp + 0xb8]
  00467C15:  8b 8c 24 bc 00 00 00  mov     ecx, dword ptr [esp + 0xbc]
  00467C1C:  6a 08                 push    8
  00467C1E:  a3 d8 cb 69 00        mov     dword ptr [0x69cbd8], eax
  00467C23:  c7 05 dc cb 69 00 20 76 46 00  mov     dword ptr [0x69cbdc], 0x467620
  00467C2D:  c7 05 e0 cb 69 00 40 76 46 00  mov     dword ptr [0x69cbe0], 0x467640
  00467C37:  89 0d e8 cb 69 00     mov     dword ptr [0x69cbe8], ecx
  00467C3D:  e8 4e 58 13 00        call    0x59d490
  00467C42:  83 c4 04              add     esp, 4
  00467C45:  3b c3                 cmp     eax, ebx
  00467C47:  74 0a                 je      0x467c53
  00467C49:  53                    push    ebx
  00467C4A:  8b c8                 mov     ecx, eax
  00467C4C:  e8 1f 6d 0d 00        call    0x53e970
  00467C51:  eb 02                 jmp     0x467c55
  00467C53:  33 c0                 xor     eax, eax
  00467C55:  89 46 6c              mov     dword ptr [esi + 0x6c], eax
  00467C58:  8a 46 60              mov     al, byte ptr [esi + 0x60]
  00467C5B:  84 c0                 test    al, al
  00467C5D:  6a 24                 push    0x24
  00467C5F:  74 19                 je      0x467c7a
  00467C61:  e8 2a 58 13 00        call    0x59d490
  00467C66:  83 c4 04              add     esp, 4
  00467C69:  3b c3                 cmp     eax, ebx
  00467C6B:  74 26                 je      0x467c93
  00467C6D:  8b 56 6c              mov     edx, dword ptr [esi + 0x6c]
  00467C70:  8b c8                 mov     ecx, eax
  00467C72:  52                    push    edx
  00467C73:  e8 f8 d3 0e 00        call    0x555070
  00467C78:  eb 1b                 jmp     0x467c95
  00467C7A:  e8 11 58 13 00        call    0x59d490
  00467C7F:  83 c4 04              add     esp, 4
  00467C82:  3b c3                 cmp     eax, ebx
  00467C84:  74 0d                 je      0x467c93
  00467C86:  8b 4e 6c              mov     ecx, dword ptr [esi + 0x6c]
  00467C89:  51                    push    ecx
  00467C8A:  8b c8                 mov     ecx, eax
  00467C8C:  e8 1f da 0e 00        call    0x5556b0
  00467C91:  eb 02                 jmp     0x467c95
  00467C93:  33 c0                 xor     eax, eax
  00467C95:  8b c8                 mov     ecx, eax
  00467C97:  89 46 70              mov     dword ptr [esi + 0x70], eax
  00467C9A:  8b 11                 mov     edx, dword ptr [ecx]
  00467C9C:  ff 52 04              call    dword ptr [edx + 4]
  00467C9F:  84 c0                 test    al, al
  00467CA1:  75 15                 jne     0x467cb8
  00467CA3:  53                    push    ebx
  00467CA4:  68 b4 d7 5c 00        push    0x5cd7b4
  00467CA9:  68 74 d8 5c 00        push    0x5cd874
  00467CAE:  53                    push    ebx
  00467CAF:  ff d7                 call    edi
  00467CB1:  6a 01                 push    1
  00467CB3:  e8 c6 8c 13 00        call    0x5a097e
  00467CB8:  e8 03 69 fe ff        call    0x44e5c0
  00467CBD:  a1 68 76 61 00        mov     eax, dword ptr [0x617668]
  00467CC2:  8b 0d 64 76 61 00     mov     ecx, dword ptr [0x617664]
  00467CC8:  53                    push    ebx
  00467CC9:  50                    push    eax
  00467CCA:  51                    push    ecx
  00467CCB:  53                    push    ebx
  00467CCC:  53                    push    ebx
  00467CCD:  53                    push    ebx
  00467CCE:  e8 ed de 0c 00        call    0x535bc0
  00467CD3:  a1 28 59 65 00        mov     eax, dword ptr [0x655928]
  00467CD8:  8b 3d 64 76 61 00     mov     edi, dword ptr [0x617664]
  00467CDE:  8b 15 30 59 65 00     mov     edx, dword ptr [0x655930]
  00467CE4:  8b 0d 2c 59 65 00     mov     ecx, dword ptr [0x65592c]
  00467CEA:  8b 2d 68 76 61 00     mov     ebp, dword ptr [0x617668]
  00467CF0:  83 c4 18              add     esp, 0x18
  00467CF3:  3b c7                 cmp     eax, edi
  00467CF5:  75 0c                 jne     0x467d03
  00467CF7:  3b cd                 cmp     ecx, ebp
  00467CF9:  75 08                 jne     0x467d03
  00467CFB:  3b 15 6c 76 61 00     cmp     edx, dword ptr [0x61766c]
  00467D01:  74 29                 je      0x467d2c
  00467D03:  3b c3                 cmp     eax, ebx
  00467D05:  75 04                 jne     0x467d0b
  00467D07:  8b c7                 mov     eax, edi
  00467D09:  8b cd                 mov     ecx, ebp
  00467D0B:  80 7e 60 00           cmp     byte ptr [esi + 0x60], 0
  00467D0F:  74 04                 je      0x467d15
  00467D11:  33 c0                 xor     eax, eax
  00467D13:  eb 0f                 jmp     0x467d24
  00467D15:  6a 01                 push    1
  00467D17:  6a 02                 push    2
  00467D19:  52                    push    edx
  00467D1A:  51                    push    ecx
  00467D1B:  50                    push    eax
  00467D1C:  e8 5f df 0c 00        call    0x535c80
  00467D21:  83 c4 14              add     esp, 0x14
  00467D24:  50                    push    eax
  00467D25:  8b ce                 mov     ecx, esi
  00467D27:  e8 64 06 00 00        call    0x468390
  00467D2C:  8b 56 6c              mov     edx, dword ptr [esi + 0x6c]
  00467D2F:  8b 42 04              mov     eax, dword ptr [edx + 4]
  00467D32:  89 46 74              mov     dword ptr [esi + 0x74], eax
  00467D35:  e8 66 2c 0d 00        call    0x53a9a0
  00467D3A:  68 00 00 80 01        push    0x1800000
  00467D3F:  e8 5c a8 0e 00        call    0x5525a0
  00467D44:  83 c4 04              add     esp, 4
  00467D47:  85 c0                 test    eax, eax
  00467D49:  68 00 00 80 01        push    0x1800000
  00467D4E:  74 07                 je      0x467d57
  00467D50:  68 48 d8 5c 00        push    0x5cd848
  00467D55:  eb 05                 jmp     0x467d5c
  00467D57:  68 1c d8 5c 00        push    0x5cd81c
  00467D5C:  e8 2a 7f 13 00        call    0x59fc8b
  00467D61:  8b 0d 64 76 61 00     mov     ecx, dword ptr [0x617664]
  00467D67:  8b 15 68 76 61 00     mov     edx, dword ptr [0x617668]
  00467D6D:  83 c4 08              add     esp, 8
  00467D70:  89 0d 38 ca 5d 00     mov     dword ptr [0x5dca38], ecx
  00467D76:  89 15 3c ca 5d 00     mov     dword ptr [0x5dca3c], edx
  00467D7C:  68 24 02 00 00        push    0x224
  00467D81:  e8 0a 57 13 00        call    0x59d490
  00467D86:  83 c4 04              add     esp, 4
  00467D89:  3b c3                 cmp     eax, ebx
  00467D8B:  74 0d                 je      0x467d9a
  00467D8D:  8b 4e 70              mov     ecx, dword ptr [esi + 0x70]
  00467D90:  51                    push    ecx
  00467D91:  8b c8                 mov     ecx, eax
  00467D93:  e8 48 f5 0c 00        call    0x5372e0
  00467D98:  eb 02                 jmp     0x467d9c
  00467D9A:  33 c0                 xor     eax, eax
  00467D9C:  68 00 00 80 47        push    0x47800000
  00467DA1:  68 00 00 80 3f        push    0x3f800000
  00467DA6:  89 46 7c              mov     dword ptr [esi + 0x7c], eax
  00467DA9:  53                    push    ebx
  00467DAA:  db 05 3c ca 5d 00     fild    dword ptr [0x5dca3c]
  00467DB0:  53                    push    ebx
  00467DB1:  51                    push    ecx
  00467DB2:  d9 1c 24              fstp    dword ptr [esp]
  00467DB5:  db 05 38 ca 5d 00     fild    dword ptr [0x5dca38]
  00467DBB:  51                    push    ecx
  00467DBC:  8b c8                 mov     ecx, eax
  00467DBE:  d9 1c 24              fstp    dword ptr [esp]
  00467DC1:  e8 aa f5 0c 00        call    0x537370
  00467DC6:  db 05 64 76 61 00     fild    dword ptr [0x617664]
  00467DCC:  8b 4e 7c              mov     ecx, dword ptr [esi + 0x7c]
  00467DCF:  68 00 00 20 41        push    0x41200000
  00467DD4:  53                    push    ebx
  00467DD5:  68 00 00 80 3f        push    0x3f800000
  00467DDA:  d9 5c 24 20           fstp    dword ptr [esp + 0x20]
  00467DDE:  db 05 68 76 61 00     fild    dword ptr [0x617668]
  00467DE4:  d9 5c 24 24           fstp    dword ptr [esp + 0x24]
  00467DE8:  e8 b3 fa 0c 00        call    0x5378a0
  00467DED:  8b 4e 7c              mov     ecx, dword ptr [esi + 0x7c]
  00467DF0:  68 cd cc cc bd        push    0xbdcccccd
  00467DF5:  68 00 00 80 3f        push    0x3f800000
  00467DFA:  68 00 00 80 bf        push    0xbf800000
  00467DFF:  e8 0c 07 0d 00        call    0x538510
  00467E04:  8b c8                 mov     ecx, eax
  00467E06:  e8 45 03 0d 00        call    0x538150
  00467E0B:  d9 05 18 06 5b 00     fld     dword ptr [0x5b0618]
  00467E11:  d8 74 24 18           fdiv    dword ptr [esp + 0x18]
  00467E15:  68 00 00 80 3f        push    0x3f800000
  00467E1A:  68 00 00 80 bf        push    0xbf800000
  00467E1F:  51                    push    ecx
  00467E20:  d9 1c 24              fstp    dword ptr [esp]
  00467E23:  d9 05 70 05 5b 00     fld     dword ptr [0x5b0570]
  00467E29:  d8 74 24 20           fdiv    dword ptr [esp + 0x20]
  00467E2D:  51                    push    ecx
  00467E2E:  8d 4c 24 44           lea     ecx, [esp + 0x44]
  00467E32:  d9 1c 24              fstp    dword ptr [esp]
  00467E35:  e8 c6 02 0d 00        call    0x538100
  00467E3A:  8b 4e 7c              mov     ecx, dword ptr [esi + 0x7c]
  00467E3D:  8d 54 24 34           lea     edx, [esp + 0x34]
  00467E41:  52                    push    edx
  00467E42:  e8 c9 06 0d 00        call    0x538510
  00467E47:  8b c8                 mov     ecx, eax
  00467E49:  e8 82 02 0d 00        call    0x5380d0
  00467E4E:  51                    push    ecx
  00467E4F:  8b c4                 mov     eax, esp
  00467E51:  89 18                 mov     dword ptr [eax], ebx
  00467E53:  8b 4e 7c              mov     ecx, dword ptr [esi + 0x7c]
  00467E56:  81 c1 b8 00 00 00     add     ecx, 0xb8
  00467E5C:  e8 7f f3 ff ff        call    0x4671e0
  00467E61:  83 c8 ff              or      eax, 0xffffffff
  00467E64:  c7 44 24 10 02 00 00 00  mov     dword ptr [esp + 0x10], 2
  00467E6C:  c7 44 24 34 00 00 00 00  mov     dword ptr [esp + 0x34], 0
  00467E74:  c7 44 24 38 00 00 00 00  mov     dword ptr [esp + 0x38], 0
  00467E7C:  c7 44 24 3c 00 ff 7f 3f  mov     dword ptr [esp + 0x3c], 0x3f7fff00
  00467E84:  c7 44 24 40 80 00 80 37  mov     dword ptr [esp + 0x40], 0x37800080
  00467E8C:  89 44 24 44           mov     dword ptr [esp + 0x44], eax
  00467E90:  89 5c 24 48           mov     dword ptr [esp + 0x48], ebx
  00467E94:  c7 44 24 4c 00 00 00 00  mov     dword ptr [esp + 0x4c], 0
  00467E9C:  c7 44 24 50 00 00 00 00  mov     dword ptr [esp + 0x50], 0
  00467EA4:  c7 44 24 54 00 00 00 43  mov     dword ptr [esp + 0x54], 0x43000000
  00467EAC:  c7 44 24 58 00 00 00 00  mov     dword ptr [esp + 0x58], 0
  00467EB4:  c7 44 24 5c 00 ff 7f 3f  mov     dword ptr [esp + 0x5c], 0x3f7fff00
  00467EBC:  c7 44 24 60 80 00 80 37  mov     dword ptr [esp + 0x60], 0x37800080
  00467EC4:  89 44 24 64           mov     dword ptr [esp + 0x64], eax
  00467EC8:  89 5c 24 68           mov     dword ptr [esp + 0x68], ebx
  00467ECC:  c7 44 24 6c 00 00 80 3f  mov     dword ptr [esp + 0x6c], 0x3f800000
  00467ED4:  c7 44 24 70 00 00 00 00  mov     dword ptr [esp + 0x70], 0
  00467EDC:  c7 44 24 74 00 00 00 43  mov     dword ptr [esp + 0x74], 0x43000000
  00467EE4:  c7 44 24 78 00 00 00 43  mov     dword ptr [esp + 0x78], 0x43000000
  00467EEC:  c7 44 24 7c 00 ff 7f 3f  mov     dword ptr [esp + 0x7c], 0x3f7fff00
  00467EF4:  c7 84 24 80 00 00 00 80 00 80 37  mov     dword ptr [esp + 0x80], 0x37800080
  00467EFF:  89 84 24 84 00 00 00  mov     dword ptr [esp + 0x84], eax
  00467F06:  89 9c 24 88 00 00 00  mov     dword ptr [esp + 0x88], ebx
  00467F0D:  c7 84 24 8c 00 00 00 00 00 80 3f  mov     dword ptr [esp + 0x8c], 0x3f800000
  00467F18:  c7 84 24 90 00 00 00 00 00 80 3f  mov     dword ptr [esp + 0x90], 0x3f800000
  00467F23:  c7 84 24 94 00 00 00 00 00 00 00  mov     dword ptr [esp + 0x94], 0
  00467F2E:  c7 84 24 98 00 00 00 00 00 00 43  mov     dword ptr [esp + 0x98], 0x43000000
  00467F39:  6a 02                 push    2
  00467F3B:  c7 84 24 a0 00 00 00 00 ff 7f 3f  mov     dword ptr [esp + 0xa0], 0x3f7fff00
  00467F46:  c7 84 24 a4 00 00 00 80 00 80 37  mov     dword ptr [esp + 0xa4], 0x37800080
  00467F51:  89 84 24 a8 00 00 00  mov     dword ptr [esp + 0xa8], eax
  00467F58:  89 9c 24 ac 00 00 00  mov     dword ptr [esp + 0xac], ebx
  00467F5F:  c7 84 24 b0 00 00 00 00 00 00 00  mov     dword ptr [esp + 0xb0], 0
  00467F6A:  c7 84 24 b4 00 00 00 00 00 80 3f  mov     dword ptr [esp + 0xb4], 0x3f800000
  00467F75:  89 5c 24 20           mov     dword ptr [esp + 0x20], ebx
  00467F79:  89 5c 24 24           mov     dword ptr [esp + 0x24], ebx
  00467F7D:  ff 15 a4 b7 6b 00     call    dword ptr [0x6bb7a4]
  00467F83:  6a 07                 push    7
  00467F85:  89 44 24 34           mov     dword ptr [esp + 0x34], eax
  00467F89:  ff 15 a4 b7 6b 00     call    dword ptr [0x6bb7a4]
  00467F8F:  6a 0a                 push    0xa
  00467F91:  89 44 24 28           mov     dword ptr [esp + 0x28], eax
  00467F95:  ff 15 a4 b7 6b 00     call    dword ptr [0x6bb7a4]
  00467F9B:  6a 03                 push    3
  00467F9D:  89 44 24 2c           mov     dword ptr [esp + 0x2c], eax
  00467FA1:  ff 15 a4 b7 6b 00     call    dword ptr [0x6bb7a4]
  00467FA7:  89 44 24 2c           mov     dword ptr [esp + 0x2c], eax
  00467FAB:  e8 c0 b9 0e 00        call    0x553970
  00467FB0:  53                    push    ebx
  00467FB1:  6a 02                 push    2
  00467FB3:  ff 15 9c b7 6b 00     call    dword ptr [0x6bb79c]
  00467FB9:  53                    push    ebx
  00467FBA:  6a 07                 push    7
  00467FBC:  ff 15 9c b7 6b 00     call    dword ptr [0x6bb79c]
  00467FC2:  6a 02                 push    2
  00467FC4:  6a 0a                 push    0xa
  00467FC6:  ff 15 9c b7 6b 00     call    dword ptr [0x6bb79c]
  00467FCC:  6a 1d                 push    0x1d
  00467FCE:  ff 15 a4 b7 6b 00     call    dword ptr [0x6bb7a4]
  00467FD4:  6a 02                 push    2
  00467FD6:  89 44 24 18           mov     dword ptr [esp + 0x18], eax
  00467FDA:  ff 15 d0 b7 6b 00     call    dword ptr [0x6bb7d0]
  00467FE0:  68 00 00 00 ff        push    0xff000000
  00467FE5:  6a 03                 push    3
  00467FE7:  ff 15 9c b7 6b 00     call    dword ptr [0x6bb79c]
  00467FED:  53                    push    ebx
  00467FEE:  ff 15 74 b7 6b 00     call    dword ptr [0x6bb774]
  00467FF4:  ff 15 3c b7 6b 00     call    dword ptr [0x6bb73c]
  00467FFA:  53                    push    ebx
  00467FFB:  6a 10                 push    0x10
  00467FFD:  6a 08                 push    8
  00467FFF:  6a 08                 push    8
  00468001:  e8 0a bf 0c 00        call    0x533f10
  00468006:  8b e8                 mov     ebp, eax
  00468008:  55                    push    ebp
  00468009:  e8 32 aa 0c 00        call    0x532a40
  0046800E:  68 00 00 00 ff        push    0xff000000
  00468013:  e8 a8 e3 0c 00        call    0x5363c0
  00468018:  83 c4 18              add     esp, 0x18
  0046801B:  33 ff                 xor     edi, edi
  0046801D:  6a 01                 push    1
  0046801F:  53                    push    ebx
  00468020:  57                    push    edi
  00468021:  e8 ca ce 0e 00        call    0x554ef0
  00468026:  83 c4 0c              add     esp, 0xc
  00468029:  47                    inc     edi
  0046802A:  83 ff 04              cmp     edi, 4
  0046802D:  7c ee                 jl      0x46801d
  0046802F:  68 14 d8 5c 00        push    0x5cd814
  00468034:  53                    push    ebx
  00468035:  53                    push    ebx
  00468036:  6a 04                 push    4
  00468038:  6a 08                 push    8
  0046803A:  6a 08                 push    8
  0046803C:  e8 ff ae 0e 00        call    0x552f40
  00468041:  8b f8                 mov     edi, eax
  00468043:  e8 78 b6 0e 00        call    0x5536c0
  00468048:  8b 45 28              mov     eax, dword ptr [ebp + 0x28]
  0046804B:  53                    push    ebx
  0046804C:  83 c0 10              add     eax, 0x10
  0046804F:  50                    push    eax
  00468050:  57                    push    edi
  00468051:  e8 fa b2 0e 00        call    0x553350
  00468056:  57                    push    edi
  00468057:  e8 c4 b9 0e 00        call    0x553a20
  0046805C:  83 c4 28              add     esp, 0x28
  0046805F:  8d 8c 24 94 00 00 00  lea     ecx, [esp + 0x94]
  00468066:  8d 54 24 74           lea     edx, [esp + 0x74]
  0046806A:  8d 44 24 54           lea     eax, [esp + 0x54]
  0046806E:  51                    push    ecx
  0046806F:  52                    push    edx
  00468070:  8d 4c 24 3c           lea     ecx, [esp + 0x3c]
  00468074:  50                    push    eax
  00468075:  51                    push    ecx
  00468076:  ff 15 c8 b7 6b 00     call    dword ptr [0x6bb7c8]
  0046807C:  ff 15 90 b7 6b 00     call    dword ptr [0x6bb790]
  00468082:  53                    push    ebx
  00468083:  ff 15 98 b7 6b 00     call    dword ptr [0x6bb798]
  00468089:  6a 02                 push    2
  0046808B:  ff 15 d0 b7 6b 00     call    dword ptr [0x6bb7d0]
  00468091:  8b 54 24 14           mov     edx, dword ptr [esp + 0x14]
  00468095:  8b 42 08              mov     eax, dword ptr [edx + 8]
  00468098:  83 c0 fd              add     eax, -3
  0046809B:  83 f8 04              cmp     eax, 4
  0046809E:  77 23                 ja      0x4680c3
  004680A0:  ff 24 85 24 82 46 00  jmp     dword ptr [eax*4 + 0x468224]

; Function: sub_00468320
; Address:  0x00468320 - 0x00468341 (33 bytes)
; Module:   thrash_init.c
; Target:   Porsche.exe (MSVC 6.0 / Win32 PE)
.intel_syntax noprefix
_sub_00468320:
  00468320:  8b 44 24 04           mov     eax, dword ptr [esp + 4]
  00468324:  8b 15 64 76 61 00     mov     edx, dword ptr [0x617664]
  0046832A:  53                    push    ebx
  0046832B:  8b 5c 24 10           mov     ebx, dword ptr [esp + 0x10]
  0046832F:  56                    push    esi
  00468330:  8b 35 68 76 61 00     mov     esi, dword ptr [0x617668]
  00468336:  57                    push    edi
  00468337:  8b f9                 mov     edi, ecx
  00468339:  8b 4c 24 14           mov     ecx, dword ptr [esp + 0x14]
  0046833D:  3b c2                 cmp     eax, edx
  0046833F:  75 10                 jne     0x468351