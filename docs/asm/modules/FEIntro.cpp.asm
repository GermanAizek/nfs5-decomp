; Module: FEIntro.cpp
; Total Matched Functions: 11
; Target: Porsche.exe

; Function: FEINTRO_sub_004DB9E0
; Address:  0x004DB9E0 - 0x004DBAFD (285 bytes)
; Module:   FEIntro.cpp
; Target:   Porsche.exe (MSVC 6.0 / Win32 PE)
.intel_syntax noprefix
_FEINTRO_sub_004DB9E0:
  004DB9E0:  81 ec 8c 00 00 00     sub     esp, 0x8c
  004DB9E6:  a1 d0 ca 5d 00        mov     eax, dword ptr [0x5dcad0]
  004DB9EB:  53                    push    ebx
  004DB9EC:  56                    push    esi
  004DB9ED:  57                    push    edi
  004DB9EE:  50                    push    eax
  004DB9EF:  68 00 00 10 00        push    0x100000
  004DB9F4:  68 f4 78 5d 00        push    0x5d78f4
  004DB9F9:  c7 44 24 28 00 00 00 00  mov     dword ptr [esp + 0x28], 0
  004DBA01:  e8 5a 48 05 00        call    0x530260
  004DBA06:  68 00 00 10 00        push    0x100000
  004DBA0B:  50                    push    eax
  004DBA0C:  6a 02                 push    2
  004DBA0E:  6a 02                 push    2
  004DBA10:  6a 02                 push    2
  004DBA12:  89 44 24 50           mov     dword ptr [esp + 0x50], eax
  004DBA16:  e8 05 dc 08 00        call    0x569620
  004DBA1B:  8b f0                 mov     esi, eax
  004DBA1D:  6a 02                 push    2
  004DBA1F:  56                    push    esi
  004DBA20:  89 74 24 40           mov     dword ptr [esp + 0x40], esi
  004DBA24:  e8 b7 e1 08 00        call    0x569be0
  004DBA29:  6a 02                 push    2
  004DBA2B:  68 53 43 00 00        push    0x4353
  004DBA30:  68 ff ff 00 00        push    0xffff
  004DBA35:  6a 01                 push    1
  004DBA37:  56                    push    esi
  004DBA38:  89 44 24 68           mov     dword ptr [esp + 0x68], eax
  004DBA3C:  e8 1f de 08 00        call    0x569860
  004DBA41:  8b 8c 24 d8 00 00 00  mov     ecx, dword ptr [esp + 0xd8]
  004DBA48:  6a 00                 push    0
  004DBA4A:  6a 00                 push    0
  004DBA4C:  51                    push    ecx
  004DBA4D:  56                    push    esi
  004DBA4E:  e8 6d e2 08 00        call    0x569cc0
  004DBA53:  83 c4 4c              add     esp, 0x4c
  004DBA56:  89 44 24 24           mov     dword ptr [esp + 0x24], eax
  004DBA5A:  56                    push    esi
  004DBA5B:  e8 10 f1 08 00        call    0x56ab70
  004DBA60:  83 c4 04              add     esp, 4
  004DBA63:  85 c0                 test    eax, eax
  004DBA65:  74 24                 je      0x4dba8b
  004DBA67:  8b 08                 mov     ecx, dword ptr [eax]
  004DBA69:  81 f9 4d 41 44 6d     cmp     ecx, 0x6d44414d
  004DBA6F:  74 2d                 je      0x4dba9e
  004DBA71:  81 f9 4d 41 44 65     cmp     ecx, 0x6544414d
  004DBA77:  74 25                 je      0x4dba9e
  004DBA79:  81 f9 4d 41 44 6b     cmp     ecx, 0x6b44414d
  004DBA7F:  74 1d                 je      0x4dba9e
  004DBA81:  50                    push    eax
  004DBA82:  56                    push    esi
  004DBA83:  e8 c8 f1 08 00        call    0x56ac50
  004DBA88:  83 c4 08              add     esp, 8
  004DBA8B:  56                    push    esi
  004DBA8C:  e8 7f f3 08 00        call    0x56ae10
  004DBA91:  83 c4 04              add     esp, 4
  004DBA94:  85 c0                 test    eax, eax
  004DBA96:  0f 85 96 00 00 00     jne     0x4dbb32
  004DBA9C:  eb bc                 jmp     0x4dba5a
  004DBA9E:  8b 0d 6c c1 65 00     mov     ecx, dword ptr [0x65c16c]
  004DBAA4:  8b d8                 mov     ebx, eax
  004DBAA6:  41                    inc     ecx
  004DBAA7:  89 5c 24 10           mov     dword ptr [esp + 0x10], ebx
  004DBAAB:  85 c0                 test    eax, eax
  004DBAAD:  89 0d 6c c1 65 00     mov     dword ptr [0x65c16c], ecx
  004DBAB3:  75 22                 jne     0x4dbad7
  004DBAB5:  68 d4 78 5d 00        push    0x5d78d4
  004DBABA:  c7 05 e4 ca 5d 00 68 78 5d 00  mov     dword ptr [0x5dcae4], 0x5d7868
  004DBAC4:  c7 05 e8 ca 5d 00 3c 02 00 00  mov     dword ptr [0x5dcae8], 0x23c
  004DBACE:  ff 15 60 cb 5d 00     call    dword ptr [0x5dcb60]
  004DBAD4:  83 c4 04              add     esp, 4
  004DBAD7:  8b 53 0c              mov     edx, dword ptr [ebx + 0xc]
  004DBADA:  55                    push    ebp
  004DBADB:  8b ac 24 ac 00 00 00  mov     ebp, dword ptr [esp + 0xac]
  004DBAE2:  89 15 48 c1 65 00     mov     dword ptr [0x65c148], edx
  004DBAE8:  0f bf 73 10           movsx   esi, word ptr [ebx + 0x10]
  004DBAEC:  89 35 60 c1 65 00     mov     dword ptr [0x65c160], esi
  004DBAF2:  33 c0                 xor     eax, eax
  004DBAF4:  0f bf 7b 12           movsx   edi, word ptr [ebx + 0x12]
  004DBAF8:  a3 c4 c2 65 00        mov     dword ptr [0x65c2c4], eax

; Function: FEINTRO_sub_004DC630
; Address:  0x004DC630 - 0x004DC790 (352 bytes)
; Module:   FEIntro.cpp
; Target:   Porsche.exe (MSVC 6.0 / Win32 PE)
.intel_syntax noprefix
_FEINTRO_sub_004DC630:
  004DC630:  81 ec d8 00 00 00     sub     esp, 0xd8
  004DC636:  53                    push    ebx
  004DC637:  55                    push    ebp
  004DC638:  56                    push    esi
  004DC639:  57                    push    edi
  004DC63A:  e8 21 20 08 00        call    0x55e660
  004DC63F:  a1 14 92 65 00        mov     eax, dword ptr [0x659214]
  004DC644:  8d 8c 24 84 00 00 00  lea     ecx, [esp + 0x84]
  004DC64B:  50                    push    eax
  004DC64C:  68 14 79 5d 00        push    0x5d7914
  004DC651:  51                    push    ecx
  004DC652:  e8 78 2e 0c 00        call    0x59f4cf
  004DC657:  33 db                 xor     ebx, ebx
  004DC659:  8d 94 24 90 00 00 00  lea     edx, [esp + 0x90]
  004DC660:  53                    push    ebx
  004DC661:  52                    push    edx
  004DC662:  e8 39 f8 0b 00        call    0x59bea0
  004DC667:  8b 0d 0c 92 65 00     mov     ecx, dword ptr [0x65920c]
  004DC66D:  8d 44 24 34           lea     eax, [esp + 0x34]
  004DC671:  50                    push    eax
  004DC672:  51                    push    ecx
  004DC673:  8d 54 24 3c           lea     edx, [esp + 0x3c]
  004DC677:  68 04 79 5d 00        push    0x5d7904
  004DC67C:  52                    push    edx
  004DC67D:  e8 4d 2e 0c 00        call    0x59f4cf
  004DC682:  a1 ec cb 69 00        mov     eax, dword ptr [0x69cbec]
  004DC687:  83 c4 24              add     esp, 0x24
  004DC68A:  8b 48 04              mov     ecx, dword ptr [eax + 4]
  004DC68D:  e8 ae 7f 05 00        call    0x534640
  004DC692:  8d 4c 24 20           lea     ecx, [esp + 0x20]
  004DC696:  51                    push    ecx
  004DC697:  e8 84 fa 0b 00        call    0x59c120
  004DC69C:  83 c4 04              add     esp, 4
  004DC69F:  85 c0                 test    eax, eax
  004DC6A1:  0f 84 c6 00 00 00     je      0x4dc76d
  004DC6A7:  6a 08                 push    8
  004DC6A9:  8d 4c 24 14           lea     ecx, [esp + 0x14]
  004DC6AD:  89 5c 24 14           mov     dword ptr [esp + 0x14], ebx
  004DC6B1:  89 5c 24 18           mov     dword ptr [esp + 0x18], ebx
  004DC6B5:  89 5c 24 1c           mov     dword ptr [esp + 0x1c], ebx
  004DC6B9:  e8 72 6e f2 ff        call    0x403530
  004DC6BE:  8b 54 24 14           mov     edx, dword ptr [esp + 0x14]
  004DC6C2:  8d 44 24 10           lea     eax, [esp + 0x10]
  004DC6C6:  8d 4c 24 20           lea     ecx, [esp + 0x20]
  004DC6CA:  50                    push    eax
  004DC6CB:  51                    push    ecx
  004DC6CC:  88 1a                 mov     byte ptr [edx], bl
  004DC6CE:  e8 5d 02 0c 00        call    0x59c930
  004DC6D3:  83 c4 08              add     esp, 8
  004DC6D6:  be 03 00 00 00        mov     esi, 3
  004DC6DB:  6a 02                 push    2
  004DC6DD:  ff 15 d0 b7 6b 00     call    dword ptr [0x6bb7d0]
  004DC6E3:  ff 15 3c b7 6b 00     call    dword ptr [0x6bb73c]
  004DC6E9:  ff 15 90 b7 6b 00     call    dword ptr [0x6bb790]
  004DC6EF:  ff 15 68 b7 6b 00     call    dword ptr [0x6bb768]
  004DC6F5:  53                    push    ebx
  004DC6F6:  ff 15 98 b7 6b 00     call    dword ptr [0x6bb798]
  004DC6FC:  4e                    dec     esi
  004DC6FD:  75 dc                 jne     0x4dc6db
  004DC6FF:  8b 44 24 10           mov     eax, dword ptr [esp + 0x10]
  004DC703:  53                    push    ebx
  004DC704:  6a 03                 push    3
  004DC706:  8d 54 24 24           lea     edx, [esp + 0x24]
  004DC70A:  53                    push    ebx
  004DC70B:  52                    push    edx
  004DC70C:  50                    push    eax
  004DC70D:  89 5c 24 30           mov     dword ptr [esp + 0x30], ebx
  004DC711:  e8 ca f2 ff ff        call    0x4db9e0
  004DC716:  8b 74 24 2c           mov     esi, dword ptr [esp + 0x2c]
  004DC71A:  8b 44 24 24           mov     eax, dword ptr [esp + 0x24]
  004DC71E:  83 c4 14              add     esp, 0x14
  004DC721:  2b f0                 sub     esi, eax
  004DC723:  3b c3                 cmp     eax, ebx
  004DC725:  8b e8                 mov     ebp, eax
  004DC727:  74 44                 je      0x4dc76d
  004DC729:  3b f3                 cmp     esi, ebx
  004DC72B:  74 40                 je      0x4dc76d
  004DC72D:  8b 0d d0 2e 5e 00     mov     ecx, dword ptr [0x5e2ed0]
  004DC733:  81 fe 00 01 00 00     cmp     esi, 0x100
  004DC739:  8d 79 28              lea     edi, [ecx + 0x28]
  004DC73C:  76 0b                 jbe     0x4dc749
  004DC73E:  50                    push    eax
  004DC73F:  e8 8c 0a 0c 00        call    0x59d1d0
  004DC744:  83 c4 04              add     esp, 4
  004DC747:  eb 24                 jmp     0x4dc76d
  004DC749:  8b 17                 mov     edx, dword ptr [edi]
  004DC74B:  52                    push    edx
  004DC74C:  e8 1f 41 05 00        call    0x530870
  004DC751:  8d 46 ff              lea     eax, [esi - 1]
  004DC754:  c1 e8 03              shr     eax, 3
  004DC757:  8b 4c 87 0c           mov     ecx, dword ptr [edi + eax*4 + 0xc]
  004DC75B:  89 4d 04              mov     dword ptr [ebp + 4], ecx
  004DC75E:  89 6c 87 0c           mov     dword ptr [edi + eax*4 + 0xc], ebp
  004DC762:  8b 17                 mov     edx, dword ptr [edi]
  004DC764:  52                    push    edx
  004DC765:  e8 16 41 05 00        call    0x530880
  004DC76A:  83 c4 08              add     esp, 8
  004DC76D:  a1 ec cb 69 00        mov     eax, dword ptr [0x69cbec]
  004DC772:  8b 48 04              mov     ecx, dword ptr [eax + 4]
  004DC775:  e8 96 7e 05 00        call    0x534610
  004DC77A:  5f                    pop     edi
  004DC77B:  5e                    pop     esi
  004DC77C:  5d                    pop     ebp
  004DC77D:  5b                    pop     ebx
  004DC77E:  81 c4 d8 00 00 00     add     esp, 0xd8
  004DC784:  c3                    ret     
  004DC785:  90                    nop     
  004DC786:  90                    nop     
  004DC787:  90                    nop     
  004DC788:  90                    nop     
  004DC789:  90                    nop     
  004DC78A:  90                    nop     
  004DC78B:  90                    nop     
  004DC78C:  90                    nop     
  004DC78D:  90                    nop     
  004DC78E:  90                    nop     
  004DC78F:  90                    nop     

; Function: FEINTRO_sub_004DC790
; Address:  0x004DC790 - 0x004DC98B (507 bytes)
; Module:   FEIntro.cpp
; Target:   Porsche.exe (MSVC 6.0 / Win32 PE)
.intel_syntax noprefix
_FEINTRO_sub_004DC790:
  004DC790:  55                    push    ebp
  004DC791:  8b ec                 mov     ebp, esp
  004DC793:  81 ec 08 01 00 00     sub     esp, 0x108
  004DC799:  8b 0d 10 60 62 00     mov     ecx, dword ptr [0x626010]
  004DC79F:  53                    push    ebx
  004DC7A0:  56                    push    esi
  004DC7A1:  57                    push    edi
  004DC7A2:  6a 02                 push    2
  004DC7A4:  6a 10                 push    0x10
  004DC7A6:  68 e0 01 00 00        push    0x1e0
  004DC7AB:  68 80 02 00 00        push    0x280
  004DC7B0:  e8 6b bb f8 ff        call    0x468320
  004DC7B5:  e8 a6 1e 08 00        call    0x55e660
  004DC7BA:  8b 0d 0c 92 65 00     mov     ecx, dword ptr [0x65920c]
  004DC7C0:  8d 85 70 ff ff ff     lea     eax, [ebp - 0x90]
  004DC7C6:  50                    push    eax
  004DC7C7:  51                    push    ecx
  004DC7C8:  8d 95 70 ff ff ff     lea     edx, [ebp - 0x90]
  004DC7CE:  68 40 79 5d 00        push    0x5d7940
  004DC7D3:  52                    push    edx
  004DC7D4:  e8 f6 2c 0c 00        call    0x59f4cf
  004DC7D9:  a1 ec cb 69 00        mov     eax, dword ptr [0x69cbec]
  004DC7DE:  83 c4 10              add     esp, 0x10
  004DC7E1:  8b 48 04              mov     ecx, dword ptr [eax + 4]
  004DC7E4:  e8 57 7e 05 00        call    0x534640
  004DC7E9:  8d 8d 70 ff ff ff     lea     ecx, [ebp - 0x90]
  004DC7EF:  51                    push    ecx
  004DC7F0:  e8 2b f9 0b 00        call    0x59c120
  004DC7F5:  83 c4 04              add     esp, 4
  004DC7F8:  85 c0                 test    eax, eax
  004DC7FA:  0f 84 89 00 00 00     je      0x4dc889
  004DC800:  33 ff                 xor     edi, edi
  004DC802:  6a 08                 push    8
  004DC804:  8d 4d d4              lea     ecx, [ebp - 0x2c]
  004DC807:  89 7d d4              mov     dword ptr [ebp - 0x2c], edi
  004DC80A:  89 7d d8              mov     dword ptr [ebp - 0x28], edi
  004DC80D:  89 7d dc              mov     dword ptr [ebp - 0x24], edi
  004DC810:  e8 1b 6d f2 ff        call    0x403530
  004DC815:  8b 55 d8              mov     edx, dword ptr [ebp - 0x28]
  004DC818:  8d 45 d4              lea     eax, [ebp - 0x2c]
  004DC81B:  8d 8d 70 ff ff ff     lea     ecx, [ebp - 0x90]
  004DC821:  50                    push    eax
  004DC822:  51                    push    ecx
  004DC823:  c6 02 00              mov     byte ptr [edx], 0
  004DC826:  e8 05 01 0c 00        call    0x59c930
  004DC82B:  83 c4 08              add     esp, 8
  004DC82E:  be 03 00 00 00        mov     esi, 3
  004DC833:  6a 02                 push    2
  004DC835:  ff 15 d0 b7 6b 00     call    dword ptr [0x6bb7d0]
  004DC83B:  ff 15 3c b7 6b 00     call    dword ptr [0x6bb73c]
  004DC841:  ff 15 90 b7 6b 00     call    dword ptr [0x6bb790]
  004DC847:  ff 15 68 b7 6b 00     call    dword ptr [0x6bb768]
  004DC84D:  57                    push    edi
  004DC84E:  ff 15 98 b7 6b 00     call    dword ptr [0x6bb798]
  004DC854:  4e                    dec     esi
  004DC855:  75 dc                 jne     0x4dc833
  004DC857:  8b 45 d4              mov     eax, dword ptr [ebp - 0x2c]
  004DC85A:  57                    push    edi
  004DC85B:  6a 03                 push    3
  004DC85D:  8d 55 f4              lea     edx, [ebp - 0xc]
  004DC860:  57                    push    edi
  004DC861:  52                    push    edx
  004DC862:  50                    push    eax
  004DC863:  89 7d f4              mov     dword ptr [ebp - 0xc], edi
  004DC866:  e8 75 f1 ff ff        call    0x4db9e0
  004DC86B:  8b 45 dc              mov     eax, dword ptr [ebp - 0x24]
  004DC86E:  8b 4d d4              mov     ecx, dword ptr [ebp - 0x2c]
  004DC871:  83 c4 14              add     esp, 0x14
  004DC874:  2b c1                 sub     eax, ecx
  004DC876:  3b cf                 cmp     ecx, edi
  004DC878:  74 0f                 je      0x4dc889
  004DC87A:  3b c7                 cmp     eax, edi
  004DC87C:  74 0b                 je      0x4dc889
  004DC87E:  57                    push    edi
  004DC87F:  50                    push    eax
  004DC880:  51                    push    ecx
  004DC881:  e8 4a 6f f4 ff        call    0x4237d0
  004DC886:  83 c4 0c              add     esp, 0xc
  004DC889:  8b 0d ec cb 69 00     mov     ecx, dword ptr [0x69cbec]
  004DC88F:  8b 49 04              mov     ecx, dword ptr [ecx + 4]
  004DC892:  e8 79 7d 05 00        call    0x534610
  004DC897:  e8 94 fd ff ff        call    0x4dc630
  004DC89C:  8b 0d 10 60 62 00     mov     ecx, dword ptr [0x626010]
  004DC8A2:  6a 02                 push    2
  004DC8A4:  6a 10                 push    0x10
  004DC8A6:  68 e0 01 00 00        push    0x1e0
  004DC8AB:  68 80 02 00 00        push    0x280
  004DC8B0:  e8 6b ba f8 ff        call    0x468320
  004DC8B5:  8b 15 14 92 65 00     mov     edx, dword ptr [0x659214]
  004DC8BB:  8d 85 70 ff ff ff     lea     eax, [ebp - 0x90]
  004DC8C1:  52                    push    edx
  004DC8C2:  68 34 79 5d 00        push    0x5d7934
  004DC8C7:  50                    push    eax
  004DC8C8:  e8 02 2c 0c 00        call    0x59f4cf
  004DC8CD:  8d 8d 70 ff ff ff     lea     ecx, [ebp - 0x90]
  004DC8D3:  51                    push    ecx
  004DC8D4:  e8 47 f8 0b 00        call    0x59c120
  004DC8D9:  83 c4 10              add     esp, 0x10
  004DC8DC:  85 c0                 test    eax, eax
  004DC8DE:  0f 84 88 00 00 00     je      0x4dc96c
  004DC8E4:  8d 95 70 ff ff ff     lea     edx, [ebp - 0x90]
  004DC8EA:  6a 00                 push    0
  004DC8EC:  52                    push    edx
  004DC8ED:  e8 de f4 0b 00        call    0x59bdd0
  004DC8F2:  83 c4 08              add     esp, 8
  004DC8F5:  8b f0                 mov     esi, eax
  004DC8F7:  c7 45 f4 00 00 f0 43  mov     dword ptr [ebp - 0xc], 0x43f00000
  004DC8FE:  c7 45 fc 00 00 20 44  mov     dword ptr [ebp - 4], 0x44200000
  004DC905:  c7 45 e4 00 00 00 00  mov     dword ptr [ebp - 0x1c], 0
  004DC90C:  c7 45 e0 00 00 00 00  mov     dword ptr [ebp - 0x20], 0
  004DC913:  bf 06 00 00 00        mov     edi, 6
  004DC918:  e8 e3 61 05 00        call    0x532b00
  004DC91D:  8b 5e 14              mov     ebx, dword ptr [esi + 0x14]
  004DC920:  8b c6                 mov     eax, esi
  004DC922:  03 c3                 add     eax, ebx
  004DC924:  d9 45 f4              fld     dword ptr [ebp - 0xc]
  004DC927:  db 5d f8              fistp   dword ptr [ebp - 8]
  004DC92A:  d9 45 fc              fld     dword ptr [ebp - 4]
  004DC92D:  db 5d f0              fistp   dword ptr [ebp - 0x10]
  004DC930:  d9 45 e4              fld     dword ptr [ebp - 0x1c]
  004DC933:  db 5d ec              fistp   dword ptr [ebp - 0x14]
  004DC936:  d9 45 e0              fld     dword ptr [ebp - 0x20]
  004DC939:  db 5d e8              fistp   dword ptr [ebp - 0x18]
  004DC93C:  8b 4d f8              mov     ecx, dword ptr [ebp - 8]
  004DC93F:  8b 55 f0              mov     edx, dword ptr [ebp - 0x10]
  004DC942:  51                    push    ecx
  004DC943:  8b 4d ec              mov     ecx, dword ptr [ebp - 0x14]
  004DC946:  52                    push    edx
  004DC947:  8b 55 e8              mov     edx, dword ptr [ebp - 0x18]
  004DC94A:  51                    push    ecx
  004DC94B:  52                    push    edx
  004DC94C:  50                    push    eax
  004DC94D:  e8 ee 47 08 00        call    0x561140
  004DC952:  83 c4 14              add     esp, 0x14
  004DC955:  e8 b6 61 05 00        call    0x532b10
  004DC95A:  ff 15 68 b7 6b 00     call    dword ptr [0x6bb768]
  004DC960:  4f                    dec     edi
  004DC961:  75 b5                 jne     0x4dc918
  004DC963:  56                    push    esi
  004DC964:  e8 e7 3b 05 00        call    0x530550
  004DC969:  83 c4 04              add     esp, 4
  004DC96C:  e8 3f df 05 00        call    0x53a8b0
  004DC971:  8b f0                 mov     esi, eax
  004DC973:  e8 38 df 05 00        call    0x53a8b0
  004DC978:  8b 0d b8 ca 5d 00     mov     ecx, dword ptr [0x5dcab8]
  004DC97E:  2b c6                 sub     eax, esi
  004DC980:  8d 14 8d 00 00 00 00  lea     edx, [ecx*4]
  004DC987:  3b c2                 cmp     eax, edx
  004DC989:  7d 18                 jge     0x4dc9a3

; Function: FEINTRO_sub_4dd010
; Address:  0x004DD010 - 0x004DD030 (32 bytes)
; Module:   FEIntro.cpp
; Target:   Porsche.exe (MSVC 6.0 / Win32 PE)
.intel_syntax noprefix
_FEINTRO_sub_4dd010:
  004DD010:  51                    push    ecx
  004DD011:  c7 44 24 00 00 00 80 00  mov     dword ptr [esp], 0x800000
  004DD019:  8b 44 24 00           mov     eax, dword ptr [esp]
  004DD01D:  a3 58 c1 65 00        mov     dword ptr [0x65c158], eax
  004DD022:  59                    pop     ecx
  004DD023:  c3                    ret     
  004DD024:  90                    nop     
  004DD025:  90                    nop     
  004DD026:  90                    nop     
  004DD027:  90                    nop     
  004DD028:  90                    nop     
  004DD029:  90                    nop     
  004DD02A:  90                    nop     
  004DD02B:  90                    nop     
  004DD02C:  90                    nop     
  004DD02D:  90                    nop     
  004DD02E:  90                    nop     
  004DD02F:  90                    nop     

; Function: FEINTRO_sub_4dd030
; Address:  0x004DD030 - 0x004DD050 (32 bytes)
; Module:   FEIntro.cpp
; Target:   Porsche.exe (MSVC 6.0 / Win32 PE)
.intel_syntax noprefix
_FEINTRO_sub_4dd030:
  004DD030:  d9 05 98 04 5b 00     fld     dword ptr [0x5b0498]
  004DD036:  d8 35 58 c1 65 00     fdiv    dword ptr [0x65c158]
  004DD03C:  d9 1d 40 99 65 00     fstp    dword ptr [0x659940]
  004DD042:  c3                    ret     
  004DD043:  90                    nop     
  004DD044:  90                    nop     
  004DD045:  90                    nop     
  004DD046:  90                    nop     
  004DD047:  90                    nop     
  004DD048:  90                    nop     
  004DD049:  90                    nop     
  004DD04A:  90                    nop     
  004DD04B:  90                    nop     
  004DD04C:  90                    nop     
  004DD04D:  90                    nop     
  004DD04E:  90                    nop     
  004DD04F:  90                    nop     

; Function: FEINTRO_sub_4dd230
; Address:  0x004DD230 - 0x004DD240 (16 bytes)
; Module:   FEIntro.cpp
; Target:   Porsche.exe (MSVC 6.0 / Win32 PE)
.intel_syntax noprefix
_FEINTRO_sub_4dd230:
  004DD230:  33 c0                 xor     eax, eax
  004DD232:  a3 8c e3 68 00        mov     dword ptr [0x68e38c], eax
  004DD237:  a3 88 e3 68 00        mov     dword ptr [0x68e388], eax
  004DD23C:  c3                    ret     
  004DD23D:  90                    nop     
  004DD23E:  90                    nop     
  004DD23F:  90                    nop     

; Function: FEINTRO_sub_4dd240
; Address:  0x004DD240 - 0x004DD250 (16 bytes)
; Module:   FEIntro.cpp
; Target:   Porsche.exe (MSVC 6.0 / Win32 PE)
.intel_syntax noprefix
_FEINTRO_sub_4dd240:
  004DD240:  a0 f0 e2 68 00        mov     al, byte ptr [0x68e2f0]
  004DD245:  c3                    ret     
  004DD246:  90                    nop     
  004DD247:  90                    nop     
  004DD248:  90                    nop     
  004DD249:  90                    nop     
  004DD24A:  90                    nop     
  004DD24B:  90                    nop     
  004DD24C:  90                    nop     
  004DD24D:  90                    nop     
  004DD24E:  90                    nop     
  004DD24F:  90                    nop     

; Function: FEINTRO_sub_4dd250
; Address:  0x004DD250 - 0x004DD260 (16 bytes)
; Module:   FEIntro.cpp
; Target:   Porsche.exe (MSVC 6.0 / Win32 PE)
.intel_syntax noprefix
_FEINTRO_sub_4dd250:
  004DD250:  a1 f4 e2 68 00        mov     eax, dword ptr [0x68e2f4]
  004DD255:  c3                    ret     
  004DD256:  90                    nop     
  004DD257:  90                    nop     
  004DD258:  90                    nop     
  004DD259:  90                    nop     
  004DD25A:  90                    nop     
  004DD25B:  90                    nop     
  004DD25C:  90                    nop     
  004DD25D:  90                    nop     
  004DD25E:  90                    nop     
  004DD25F:  90                    nop     

; Function: FEINTRO_sub_4dd260
; Address:  0x004DD260 - 0x004DD270 (16 bytes)
; Module:   FEIntro.cpp
; Target:   Porsche.exe (MSVC 6.0 / Win32 PE)
.intel_syntax noprefix
_FEINTRO_sub_4dd260:
  004DD260:  a1 f8 e2 68 00        mov     eax, dword ptr [0x68e2f8]
  004DD265:  c3                    ret     
  004DD266:  90                    nop     
  004DD267:  90                    nop     
  004DD268:  90                    nop     
  004DD269:  90                    nop     
  004DD26A:  90                    nop     
  004DD26B:  90                    nop     
  004DD26C:  90                    nop     
  004DD26D:  90                    nop     
  004DD26E:  90                    nop     
  004DD26F:  90                    nop     

; Function: FEINTRO_sub_4dd380
; Address:  0x004DD380 - 0x004DD3A0 (32 bytes)
; Module:   FEIntro.cpp
; Target:   Porsche.exe (MSVC 6.0 / Win32 PE)
.intel_syntax noprefix
_FEINTRO_sub_4dd380:
  004DD380:  a0 f0 e2 68 00        mov     al, byte ptr [0x68e2f0]
  004DD385:  84 c0                 test    al, al
  004DD387:  74 07                 je      0x4dd390
  004DD389:  c6 05 f0 e2 68 00 00  mov     byte ptr [0x68e2f0], 0
  004DD390:  c3                    ret     
  004DD391:  90                    nop     
  004DD392:  90                    nop     
  004DD393:  90                    nop     
  004DD394:  90                    nop     
  004DD395:  90                    nop     
  004DD396:  90                    nop     
  004DD397:  90                    nop     
  004DD398:  90                    nop     
  004DD399:  90                    nop     
  004DD39A:  90                    nop     
  004DD39B:  90                    nop     
  004DD39C:  90                    nop     
  004DD39D:  90                    nop     
  004DD39E:  90                    nop     
  004DD39F:  90                    nop     

; Function: FEINTRO_sub_4de770
; Address:  0x004DE770 - 0x004DE790 (32 bytes)
; Module:   FEIntro.cpp
; Target:   Porsche.exe (MSVC 6.0 / Win32 PE)
.intel_syntax noprefix
_FEINTRO_sub_4de770:
  004DE770:  8b 01                 mov     eax, dword ptr [ecx]
  004DE772:  c6 00 00              mov     byte ptr [eax], 0
  004DE775:  8b 11                 mov     edx, dword ptr [ecx]
  004DE777:  c7 42 04 00 00 00 00  mov     dword ptr [edx + 4], 0
  004DE77E:  8b 01                 mov     eax, dword ptr [ecx]
  004DE780:  89 40 08              mov     dword ptr [eax + 8], eax
  004DE783:  8b 09                 mov     ecx, dword ptr [ecx]
  004DE785:  89 49 0c              mov     dword ptr [ecx + 0xc], ecx
  004DE788:  c3                    ret     
  004DE789:  90                    nop     
  004DE78A:  90                    nop     
  004DE78B:  90                    nop     
  004DE78C:  90                    nop     
  004DE78D:  90                    nop     
  004DE78E:  90                    nop     
  004DE78F:  90                    nop     