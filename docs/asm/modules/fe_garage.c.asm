; Module: fe_garage.c
; Total Matched Functions: 20
; Target: Porsche.exe

; Function: GARAGE_sub_0050D420
; Address:  0x0050D420 - 0x0050D500 (224 bytes)
; Module:   fe_garage.c
; Target:   Porsche.exe (MSVC 6.0 / Win32 PE)
.intel_syntax noprefix
_GARAGE_sub_0050D420:
  0050D420:  56                    push    esi
  0050D421:  57                    push    edi
  0050D422:  e8 d9 e4 ff ff        call    0x50b900
  0050D427:  e8 b4 39 fc ff        call    0x4d0de0
  0050D42C:  85 c0                 test    eax, eax
  0050D42E:  0f 84 bc 00 00 00     je      0x50d4f0
  0050D434:  68 00 a5 5d 00        push    0x5da500
  0050D439:  33 f6                 xor     esi, esi
  0050D43B:  33 ff                 xor     edi, edi
  0050D43D:  e8 9e 39 fc ff        call    0x4d0de0
  0050D442:  8b c8                 mov     ecx, eax
  0050D444:  e8 37 99 01 00        call    0x526d80
  0050D449:  83 f8 ff              cmp     eax, -1
  0050D44C:  74 24                 je      0x50d472
  0050D44E:  57                    push    edi
  0050D44F:  68 b0 55 5d 00        push    0x5d55b0
  0050D454:  68 90 55 5d 00        push    0x5d5590
  0050D459:  57                    push    edi
  0050D45A:  50                    push    eax
  0050D45B:  e8 80 39 fc ff        call    0x4d0de0
  0050D460:  8b c8                 mov     ecx, eax
  0050D462:  e8 79 9d 01 00        call    0x5271e0
  0050D467:  50                    push    eax
  0050D468:  e8 0a 24 09 00        call    0x59f877
  0050D46D:  83 c4 14              add     esp, 0x14
  0050D470:  8b f0                 mov     esi, eax
  0050D472:  68 f4 a4 5d 00        push    0x5da4f4
  0050D477:  e8 64 39 fc ff        call    0x4d0de0
  0050D47C:  8b c8                 mov     ecx, eax
  0050D47E:  e8 fd 98 01 00        call    0x526d80
  0050D483:  83 f8 ff              cmp     eax, -1
  0050D486:  74 26                 je      0x50d4ae
  0050D488:  6a 00                 push    0
  0050D48A:  68 b0 55 5d 00        push    0x5d55b0
  0050D48F:  68 90 55 5d 00        push    0x5d5590
  0050D494:  6a 00                 push    0
  0050D496:  50                    push    eax
  0050D497:  e8 44 39 fc ff        call    0x4d0de0
  0050D49C:  8b c8                 mov     ecx, eax
  0050D49E:  e8 3d 9d 01 00        call    0x5271e0
  0050D4A3:  50                    push    eax
  0050D4A4:  e8 ce 23 09 00        call    0x59f877
  0050D4A9:  83 c4 14              add     esp, 0x14
  0050D4AC:  8b f8                 mov     edi, eax
  0050D4AE:  85 f6                 test    esi, esi
  0050D4B0:  74 18                 je      0x50d4ca
  0050D4B2:  8b ce                 mov     ecx, esi
  0050D4B4:  e8 77 9c fb ff        call    0x4c7130
  0050D4B9:  84 c0                 test    al, al
  0050D4BB:  74 0d                 je      0x50d4ca
  0050D4BD:  6a fd                 push    -3
  0050D4BF:  e8 7c ff fb ff        call    0x4cd440
  0050D4C4:  83 c4 04              add     esp, 4
  0050D4C7:  5f                    pop     edi
  0050D4C8:  5e                    pop     esi
  0050D4C9:  c3                    ret     
  0050D4CA:  85 ff                 test    edi, edi
  0050D4CC:  74 18                 je      0x50d4e6
  0050D4CE:  8b cf                 mov     ecx, edi
  0050D4D0:  e8 5b 9c fb ff        call    0x4c7130
  0050D4D5:  84 c0                 test    al, al
  0050D4D7:  74 0d                 je      0x50d4e6
  0050D4D9:  6a 03                 push    3
  0050D4DB:  e8 60 ff fb ff        call    0x4cd440
  0050D4E0:  83 c4 04              add     esp, 4
  0050D4E3:  5f                    pop     edi
  0050D4E4:  5e                    pop     esi
  0050D4E5:  c3                    ret     
  0050D4E6:  6a 01                 push    1
  0050D4E8:  e8 53 ff fb ff        call    0x4cd440
  0050D4ED:  83 c4 04              add     esp, 4
  0050D4F0:  5f                    pop     edi
  0050D4F1:  5e                    pop     esi
  0050D4F2:  c3                    ret     
  0050D4F3:  90                    nop     
  0050D4F4:  90                    nop     
  0050D4F5:  90                    nop     
  0050D4F6:  90                    nop     
  0050D4F7:  90                    nop     
  0050D4F8:  90                    nop     
  0050D4F9:  90                    nop     
  0050D4FA:  90                    nop     
  0050D4FB:  90                    nop     
  0050D4FC:  90                    nop     
  0050D4FD:  90                    nop     
  0050D4FE:  90                    nop     
  0050D4FF:  90                    nop     

; Function: GARAGE_sub_0050D5C0
; Address:  0x0050D5C0 - 0x0050D690 (208 bytes)
; Module:   fe_garage.c
; Target:   Porsche.exe (MSVC 6.0 / Win32 PE)
.intel_syntax noprefix
_GARAGE_sub_0050D5C0:
  0050D5C0:  8b 44 24 04           mov     eax, dword ptr [esp + 4]
  0050D5C4:  53                    push    ebx
  0050D5C5:  56                    push    esi
  0050D5C6:  57                    push    edi
  0050D5C7:  8b f1                 mov     esi, ecx
  0050D5C9:  50                    push    eax
  0050D5CA:  e8 41 d8 ff ff        call    0x50ae10
  0050D5CF:  68 00 6a 4f 00        push    0x4f6a00
  0050D5D4:  68 e0 8e 5d 00        push    0x5d8ee0
  0050D5D9:  8b ce                 mov     ecx, esi
  0050D5DB:  c7 06 ac 79 5b 00     mov     dword ptr [esi], 0x5b79ac
  0050D5E1:  e8 8a ee ff ff        call    0x50c470
  0050D5E6:  68 10 6a 4f 00        push    0x4f6a10
  0050D5EB:  68 d4 8e 5d 00        push    0x5d8ed4
  0050D5F0:  8b ce                 mov     ecx, esi
  0050D5F2:  e8 79 ee ff ff        call    0x50c470
  0050D5F7:  68 20 6a 4f 00        push    0x4f6a20
  0050D5FC:  68 60 a5 5d 00        push    0x5da560
  0050D601:  8b ce                 mov     ecx, esi
  0050D603:  e8 68 ee ff ff        call    0x50c470
  0050D608:  68 30 6a 4f 00        push    0x4f6a30
  0050D60D:  68 50 a5 5d 00        push    0x5da550
  0050D612:  8b ce                 mov     ecx, esi
  0050D614:  e8 57 ee ff ff        call    0x50c470
  0050D619:  6a 00                 push    0
  0050D61B:  68 88 50 5d 00        push    0x5d5088
  0050D620:  68 a8 b6 5c 00        push    0x5cb6a8
  0050D625:  6a 00                 push    0
  0050D627:  68 f0 8a 5d 00        push    0x5d8af0
  0050D62C:  e8 0f 99 fa ff        call    0x4b6f40
  0050D631:  83 c4 04              add     esp, 4
  0050D634:  50                    push    eax
  0050D635:  e8 3d 22 09 00        call    0x59f877
  0050D63A:  8b f8                 mov     edi, eax
  0050D63C:  83 c4 14              add     esp, 0x14
  0050D63F:  8b cf                 mov     ecx, edi
  0050D641:  8b 1f                 mov     ebx, dword ptr [edi]
  0050D643:  ff 53 28              call    dword ptr [ebx + 0x28]
  0050D646:  50                    push    eax
  0050D647:  8b cf                 mov     ecx, edi
  0050D649:  ff 53 2c              call    dword ptr [ebx + 0x2c]
  0050D64C:  6a 00                 push    0
  0050D64E:  68 88 50 5d 00        push    0x5d5088
  0050D653:  68 a8 b6 5c 00        push    0x5cb6a8
  0050D658:  6a 00                 push    0
  0050D65A:  68 04 8b 5d 00        push    0x5d8b04
  0050D65F:  e8 dc 98 fa ff        call    0x4b6f40
  0050D664:  83 c4 04              add     esp, 4
  0050D667:  50                    push    eax
  0050D668:  e8 0a 22 09 00        call    0x59f877
  0050D66D:  8b f8                 mov     edi, eax
  0050D66F:  83 c4 14              add     esp, 0x14
  0050D672:  8b cf                 mov     ecx, edi
  0050D674:  8b 1f                 mov     ebx, dword ptr [edi]
  0050D676:  ff 53 28              call    dword ptr [ebx + 0x28]
  0050D679:  50                    push    eax
  0050D67A:  8b cf                 mov     ecx, edi
  0050D67C:  ff 53 2c              call    dword ptr [ebx + 0x2c]
  0050D67F:  8b c6                 mov     eax, esi
  0050D681:  5f                    pop     edi
  0050D682:  5e                    pop     esi
  0050D683:  5b                    pop     ebx
  0050D684:  c2 04 00              ret     4
  0050D687:  90                    nop     
  0050D688:  90                    nop     
  0050D689:  90                    nop     
  0050D68A:  90                    nop     
  0050D68B:  90                    nop     
  0050D68C:  90                    nop     
  0050D68D:  90                    nop     
  0050D68E:  90                    nop     
  0050D68F:  90                    nop     

; Function: GARAGE_sub_0050D6D0
; Address:  0x0050D6D0 - 0x0050D700 (48 bytes)
; Module:   fe_garage.c
; Target:   Porsche.exe (MSVC 6.0 / Win32 PE)
.intel_syntax noprefix
_GARAGE_sub_0050D6D0:
  0050D6D0:  6a 00                 push    0
  0050D6D2:  68 90 84 5d 00        push    0x5d8490
  0050D6D7:  68 a8 b6 5c 00        push    0x5cb6a8
  0050D6DC:  6a 00                 push    0
  0050D6DE:  68 80 84 5d 00        push    0x5d8480
  0050D6E3:  e8 58 98 fa ff        call    0x4b6f40
  0050D6E8:  83 c4 04              add     esp, 4
  0050D6EB:  50                    push    eax
  0050D6EC:  e8 86 21 09 00        call    0x59f877
  0050D6F1:  8b 10                 mov     edx, dword ptr [eax]
  0050D6F3:  83 c4 14              add     esp, 0x14
  0050D6F6:  8b c8                 mov     ecx, eax
  0050D6F8:  ff 62 50              jmp     dword ptr [edx + 0x50]
  0050D6FB:  90                    nop     
  0050D6FC:  90                    nop     
  0050D6FD:  90                    nop     
  0050D6FE:  90                    nop     
  0050D6FF:  90                    nop     

; Function: GARAGE_sub_0050D700
; Address:  0x0050D700 - 0x0050D730 (48 bytes)
; Module:   fe_garage.c
; Target:   Porsche.exe (MSVC 6.0 / Win32 PE)
.intel_syntax noprefix
_GARAGE_sub_0050D700:
  0050D700:  6a 00                 push    0
  0050D702:  68 90 84 5d 00        push    0x5d8490
  0050D707:  68 a8 b6 5c 00        push    0x5cb6a8
  0050D70C:  6a 00                 push    0
  0050D70E:  68 80 84 5d 00        push    0x5d8480
  0050D713:  e8 28 98 fa ff        call    0x4b6f40
  0050D718:  83 c4 04              add     esp, 4
  0050D71B:  50                    push    eax
  0050D71C:  e8 56 21 09 00        call    0x59f877
  0050D721:  8b 10                 mov     edx, dword ptr [eax]
  0050D723:  83 c4 14              add     esp, 0x14
  0050D726:  8b c8                 mov     ecx, eax
  0050D728:  ff 62 54              jmp     dword ptr [edx + 0x54]
  0050D72B:  90                    nop     
  0050D72C:  90                    nop     
  0050D72D:  90                    nop     
  0050D72E:  90                    nop     
  0050D72F:  90                    nop     

; Function: GARAGE_sub_0050D7F0
; Address:  0x0050D7F0 - 0x0050DA00 (528 bytes)
; Module:   fe_garage.c
; Target:   Porsche.exe (MSVC 6.0 / Win32 PE)
.intel_syntax noprefix
_GARAGE_sub_0050D7F0:
  0050D7F0:  8b 44 24 04           mov     eax, dword ptr [esp + 4]
  0050D7F4:  56                    push    esi
  0050D7F5:  57                    push    edi
  0050D7F6:  8b f1                 mov     esi, ecx
  0050D7F8:  50                    push    eax
  0050D7F9:  e8 12 d6 ff ff        call    0x50ae10
  0050D7FE:  33 ff                 xor     edi, edi
  0050D800:  68 00 6a 4f 00        push    0x4f6a00
  0050D805:  68 94 a5 5d 00        push    0x5da594
  0050D80A:  8b ce                 mov     ecx, esi
  0050D80C:  89 be ac 02 00 00     mov     dword ptr [esi + 0x2ac], edi
  0050D812:  89 be b0 02 00 00     mov     dword ptr [esi + 0x2b0], edi
  0050D818:  89 be b4 02 00 00     mov     dword ptr [esi + 0x2b4], edi
  0050D81E:  89 be b8 02 00 00     mov     dword ptr [esi + 0x2b8], edi
  0050D824:  89 be bc 02 00 00     mov     dword ptr [esi + 0x2bc], edi
  0050D82A:  89 be c0 02 00 00     mov     dword ptr [esi + 0x2c0], edi
  0050D830:  89 be c4 02 00 00     mov     dword ptr [esi + 0x2c4], edi
  0050D836:  89 be c8 02 00 00     mov     dword ptr [esi + 0x2c8], edi
  0050D83C:  89 be cc 02 00 00     mov     dword ptr [esi + 0x2cc], edi
  0050D842:  89 be d0 02 00 00     mov     dword ptr [esi + 0x2d0], edi
  0050D848:  c7 06 9c 7a 5b 00     mov     dword ptr [esi], 0x5b7a9c
  0050D84E:  e8 1d ec ff ff        call    0x50c470
  0050D853:  68 10 6a 4f 00        push    0x4f6a10
  0050D858:  68 88 a5 5d 00        push    0x5da588
  0050D85D:  8b ce                 mov     ecx, esi
  0050D85F:  e8 0c ec ff ff        call    0x50c470
  0050D864:  57                    push    edi
  0050D865:  68 e0 50 5d 00        push    0x5d50e0
  0050D86A:  68 a8 b6 5c 00        push    0x5cb6a8
  0050D86F:  57                    push    edi
  0050D870:  68 50 8a 5d 00        push    0x5d8a50
  0050D875:  e8 c6 96 fa ff        call    0x4b6f40
  0050D87A:  83 c4 04              add     esp, 4
  0050D87D:  50                    push    eax
  0050D87E:  e8 f4 1f 09 00        call    0x59f877
  0050D883:  83 c4 14              add     esp, 0x14
  0050D886:  89 86 84 02 00 00     mov     dword ptr [esi + 0x284], eax
  0050D88C:  57                    push    edi
  0050D88D:  68 e0 50 5d 00        push    0x5d50e0
  0050D892:  68 a8 b6 5c 00        push    0x5cb6a8
  0050D897:  57                    push    edi
  0050D898:  68 40 8a 5d 00        push    0x5d8a40
  0050D89D:  e8 9e 96 fa ff        call    0x4b6f40
  0050D8A2:  83 c4 04              add     esp, 4
  0050D8A5:  50                    push    eax
  0050D8A6:  e8 cc 1f 09 00        call    0x59f877
  0050D8AB:  83 c4 14              add     esp, 0x14
  0050D8AE:  89 86 88 02 00 00     mov     dword ptr [esi + 0x288], eax
  0050D8B4:  57                    push    edi
  0050D8B5:  68 e0 50 5d 00        push    0x5d50e0
  0050D8BA:  68 a8 b6 5c 00        push    0x5cb6a8
  0050D8BF:  57                    push    edi
  0050D8C0:  68 28 8a 5d 00        push    0x5d8a28
  0050D8C5:  e8 76 96 fa ff        call    0x4b6f40
  0050D8CA:  83 c4 04              add     esp, 4
  0050D8CD:  50                    push    eax
  0050D8CE:  e8 a4 1f 09 00        call    0x59f877
  0050D8D3:  83 c4 14              add     esp, 0x14
  0050D8D6:  89 86 8c 02 00 00     mov     dword ptr [esi + 0x28c], eax
  0050D8DC:  57                    push    edi
  0050D8DD:  68 e0 50 5d 00        push    0x5d50e0
  0050D8E2:  68 a8 b6 5c 00        push    0x5cb6a8
  0050D8E7:  57                    push    edi
  0050D8E8:  68 14 8a 5d 00        push    0x5d8a14
  0050D8ED:  e8 4e 96 fa ff        call    0x4b6f40
  0050D8F2:  83 c4 04              add     esp, 4
  0050D8F5:  50                    push    eax
  0050D8F6:  e8 7c 1f 09 00        call    0x59f877
  0050D8FB:  83 c4 14              add     esp, 0x14
  0050D8FE:  89 86 90 02 00 00     mov     dword ptr [esi + 0x290], eax
  0050D904:  57                    push    edi
  0050D905:  68 e0 50 5d 00        push    0x5d50e0
  0050D90A:  68 a8 b6 5c 00        push    0x5cb6a8
  0050D90F:  57                    push    edi
  0050D910:  68 04 8a 5d 00        push    0x5d8a04
  0050D915:  e8 26 96 fa ff        call    0x4b6f40
  0050D91A:  83 c4 04              add     esp, 4
  0050D91D:  50                    push    eax
  0050D91E:  e8 54 1f 09 00        call    0x59f877
  0050D923:  83 c4 14              add     esp, 0x14
  0050D926:  89 86 94 02 00 00     mov     dword ptr [esi + 0x294], eax
  0050D92C:  57                    push    edi
  0050D92D:  68 e0 50 5d 00        push    0x5d50e0
  0050D932:  68 a8 b6 5c 00        push    0x5cb6a8
  0050D937:  57                    push    edi
  0050D938:  68 f0 89 5d 00        push    0x5d89f0
  0050D93D:  e8 fe 95 fa ff        call    0x4b6f40
  0050D942:  83 c4 04              add     esp, 4
  0050D945:  50                    push    eax
  0050D946:  e8 2c 1f 09 00        call    0x59f877
  0050D94B:  83 c4 14              add     esp, 0x14
  0050D94E:  89 86 98 02 00 00     mov     dword ptr [esi + 0x298], eax
  0050D954:  57                    push    edi
  0050D955:  68 e0 50 5d 00        push    0x5d50e0
  0050D95A:  68 a8 b6 5c 00        push    0x5cb6a8
  0050D95F:  57                    push    edi
  0050D960:  68 dc 89 5d 00        push    0x5d89dc
  0050D965:  e8 d6 95 fa ff        call    0x4b6f40
  0050D96A:  83 c4 04              add     esp, 4
  0050D96D:  50                    push    eax
  0050D96E:  e8 04 1f 09 00        call    0x59f877
  0050D973:  83 c4 14              add     esp, 0x14
  0050D976:  89 86 9c 02 00 00     mov     dword ptr [esi + 0x29c], eax
  0050D97C:  57                    push    edi
  0050D97D:  68 e0 50 5d 00        push    0x5d50e0
  0050D982:  68 a8 b6 5c 00        push    0x5cb6a8
  0050D987:  57                    push    edi
  0050D988:  68 cc 89 5d 00        push    0x5d89cc
  0050D98D:  e8 ae 95 fa ff        call    0x4b6f40
  0050D992:  83 c4 04              add     esp, 4
  0050D995:  50                    push    eax
  0050D996:  e8 dc 1e 09 00        call    0x59f877
  0050D99B:  83 c4 14              add     esp, 0x14
  0050D99E:  89 86 a0 02 00 00     mov     dword ptr [esi + 0x2a0], eax
  0050D9A4:  57                    push    edi
  0050D9A5:  68 e0 50 5d 00        push    0x5d50e0
  0050D9AA:  68 a8 b6 5c 00        push    0x5cb6a8
  0050D9AF:  57                    push    edi
  0050D9B0:  68 b8 89 5d 00        push    0x5d89b8
  0050D9B5:  e8 86 95 fa ff        call    0x4b6f40
  0050D9BA:  83 c4 04              add     esp, 4
  0050D9BD:  50                    push    eax
  0050D9BE:  e8 b4 1e 09 00        call    0x59f877
  0050D9C3:  83 c4 14              add     esp, 0x14
  0050D9C6:  89 86 a4 02 00 00     mov     dword ptr [esi + 0x2a4], eax
  0050D9CC:  57                    push    edi
  0050D9CD:  68 e0 50 5d 00        push    0x5d50e0
  0050D9D2:  68 a8 b6 5c 00        push    0x5cb6a8
  0050D9D7:  57                    push    edi
  0050D9D8:  68 a4 89 5d 00        push    0x5d89a4
  0050D9DD:  e8 5e 95 fa ff        call    0x4b6f40
  0050D9E2:  83 c4 04              add     esp, 4
  0050D9E5:  50                    push    eax
  0050D9E6:  e8 8c 1e 09 00        call    0x59f877
  0050D9EB:  83 c4 14              add     esp, 0x14
  0050D9EE:  89 86 a8 02 00 00     mov     dword ptr [esi + 0x2a8], eax
  0050D9F4:  8b c6                 mov     eax, esi
  0050D9F6:  5f                    pop     edi
  0050D9F7:  5e                    pop     esi
  0050D9F8:  c2 04 00              ret     4
  0050D9FB:  90                    nop     
  0050D9FC:  90                    nop     
  0050D9FD:  90                    nop     
  0050D9FE:  90                    nop     
  0050D9FF:  90                    nop     

; Function: GARAGE_sub_0050DAC0
; Address:  0x0050DAC0 - 0x0050DD90 (720 bytes)
; Module:   fe_garage.c
; Target:   Porsche.exe (MSVC 6.0 / Win32 PE)
.intel_syntax noprefix
_GARAGE_sub_0050DAC0:
  0050DAC0:  53                    push    ebx
  0050DAC1:  56                    push    esi
  0050DAC2:  57                    push    edi
  0050DAC3:  33 ff                 xor     edi, edi
  0050DAC5:  57                    push    edi
  0050DAC6:  68 b8 5c 5d 00        push    0x5d5cb8
  0050DACB:  68 a8 b6 5c 00        push    0x5cb6a8
  0050DAD0:  57                    push    edi
  0050DAD1:  8b f1                 mov     esi, ecx
  0050DAD3:  68 74 51 5d 00        push    0x5d5174
  0050DAD8:  e8 63 94 fa ff        call    0x4b6f40
  0050DADD:  83 c4 04              add     esp, 4
  0050DAE0:  50                    push    eax
  0050DAE1:  e8 91 1d 09 00        call    0x59f877
  0050DAE6:  83 c4 14              add     esp, 0x14
  0050DAE9:  8b c8                 mov     ecx, eax
  0050DAEB:  e8 e0 72 fe ff        call    0x4f4dd0
  0050DAF0:  8b 8e 84 02 00 00     mov     ecx, dword ptr [esi + 0x284]
  0050DAF6:  8b d8                 mov     ebx, eax
  0050DAF8:  8b 01                 mov     eax, dword ptr [ecx]
  0050DAFA:  ff 50 6c              call    dword ptr [eax + 0x6c]
  0050DAFD:  84 c0                 test    al, al
  0050DAFF:  74 09                 je      0x50db0a
  0050DB01:  8b cb                 mov     ecx, ebx
  0050DB03:  e8 d8 13 fe ff        call    0x4eeee0
  0050DB08:  8b f8                 mov     edi, eax
  0050DB0A:  8b 8e 88 02 00 00     mov     ecx, dword ptr [esi + 0x288]
  0050DB10:  8b 11                 mov     edx, dword ptr [ecx]
  0050DB12:  ff 52 6c              call    dword ptr [edx + 0x6c]
  0050DB15:  84 c0                 test    al, al
  0050DB17:  74 09                 je      0x50db22
  0050DB19:  8b cb                 mov     ecx, ebx
  0050DB1B:  e8 20 14 fe ff        call    0x4eef40
  0050DB20:  03 f8                 add     edi, eax
  0050DB22:  8b 8e 8c 02 00 00     mov     ecx, dword ptr [esi + 0x28c]
  0050DB28:  8b 01                 mov     eax, dword ptr [ecx]
  0050DB2A:  ff 50 6c              call    dword ptr [eax + 0x6c]
  0050DB2D:  84 c0                 test    al, al
  0050DB2F:  74 09                 je      0x50db3a
  0050DB31:  8b cb                 mov     ecx, ebx
  0050DB33:  e8 68 14 fe ff        call    0x4eefa0
  0050DB38:  03 f8                 add     edi, eax
  0050DB3A:  8b 8e 90 02 00 00     mov     ecx, dword ptr [esi + 0x290]
  0050DB40:  8b 11                 mov     edx, dword ptr [ecx]
  0050DB42:  ff 52 6c              call    dword ptr [edx + 0x6c]
  0050DB45:  84 c0                 test    al, al
  0050DB47:  74 09                 je      0x50db52
  0050DB49:  8b cb                 mov     ecx, ebx
  0050DB4B:  e8 b0 14 fe ff        call    0x4ef000
  0050DB50:  03 f8                 add     edi, eax
  0050DB52:  8b 8e 94 02 00 00     mov     ecx, dword ptr [esi + 0x294]
  0050DB58:  8b 01                 mov     eax, dword ptr [ecx]
  0050DB5A:  ff 50 6c              call    dword ptr [eax + 0x6c]
  0050DB5D:  84 c0                 test    al, al
  0050DB5F:  74 09                 je      0x50db6a
  0050DB61:  8b cb                 mov     ecx, ebx
  0050DB63:  e8 f8 14 fe ff        call    0x4ef060
  0050DB68:  03 f8                 add     edi, eax
  0050DB6A:  8b 8e 98 02 00 00     mov     ecx, dword ptr [esi + 0x298]
  0050DB70:  8b 11                 mov     edx, dword ptr [ecx]
  0050DB72:  ff 52 6c              call    dword ptr [edx + 0x6c]
  0050DB75:  84 c0                 test    al, al
  0050DB77:  74 09                 je      0x50db82
  0050DB79:  8b cb                 mov     ecx, ebx
  0050DB7B:  e8 40 15 fe ff        call    0x4ef0c0
  0050DB80:  03 f8                 add     edi, eax
  0050DB82:  8b 8e 9c 02 00 00     mov     ecx, dword ptr [esi + 0x29c]
  0050DB88:  8b 01                 mov     eax, dword ptr [ecx]
  0050DB8A:  ff 50 6c              call    dword ptr [eax + 0x6c]
  0050DB8D:  84 c0                 test    al, al
  0050DB8F:  74 09                 je      0x50db9a
  0050DB91:  8b cb                 mov     ecx, ebx
  0050DB93:  e8 e8 15 fe ff        call    0x4ef180
  0050DB98:  03 f8                 add     edi, eax
  0050DB9A:  8b 8e a0 02 00 00     mov     ecx, dword ptr [esi + 0x2a0]
  0050DBA0:  8b 11                 mov     edx, dword ptr [ecx]
  0050DBA2:  ff 52 6c              call    dword ptr [edx + 0x6c]
  0050DBA5:  84 c0                 test    al, al
  0050DBA7:  74 09                 je      0x50dbb2
  0050DBA9:  8b cb                 mov     ecx, ebx
  0050DBAB:  e8 30 16 fe ff        call    0x4ef1e0
  0050DBB0:  03 f8                 add     edi, eax
  0050DBB2:  8b 8e a4 02 00 00     mov     ecx, dword ptr [esi + 0x2a4]
  0050DBB8:  8b 01                 mov     eax, dword ptr [ecx]
  0050DBBA:  ff 50 6c              call    dword ptr [eax + 0x6c]
  0050DBBD:  84 c0                 test    al, al
  0050DBBF:  74 09                 je      0x50dbca
  0050DBC1:  8b cb                 mov     ecx, ebx
  0050DBC3:  e8 78 16 fe ff        call    0x4ef240
  0050DBC8:  03 f8                 add     edi, eax
  0050DBCA:  8b 8e a8 02 00 00     mov     ecx, dword ptr [esi + 0x2a8]
  0050DBD0:  8b 11                 mov     edx, dword ptr [ecx]
  0050DBD2:  ff 52 6c              call    dword ptr [edx + 0x6c]
  0050DBD5:  84 c0                 test    al, al
  0050DBD7:  74 09                 je      0x50dbe2
  0050DBD9:  8b cb                 mov     ecx, ebx
  0050DBDB:  e8 c0 16 fe ff        call    0x4ef2a0
  0050DBE0:  03 f8                 add     edi, eax
  0050DBE2:  e8 59 2a ff ff        call    0x500640
  0050DBE7:  3b c7                 cmp     eax, edi
  0050DBE9:  7d 42                 jge     0x50dc2d
  0050DBEB:  68 00 01 00 00        push    0x100
  0050DBF0:  e8 9b f8 08 00        call    0x59d490
  0050DBF5:  8b f0                 mov     esi, eax
  0050DBF7:  83 c4 04              add     esp, 4
  0050DBFA:  85 f6                 test    esi, esi
  0050DBFC:  74 22                 je      0x50dc20
  0050DBFE:  6a 00                 push    0
  0050DC00:  68 29 03 00 00        push    0x329
  0050DC05:  e8 f6 1e fd ff        call    0x4dfb00
  0050DC0A:  83 c4 04              add     esp, 4
  0050DC0D:  8b ce                 mov     ecx, esi
  0050DC0F:  50                    push    eax
  0050DC10:  e8 0b 41 00 00        call    0x511d20
  0050DC15:  8b 10                 mov     edx, dword ptr [eax]
  0050DC17:  8b c8                 mov     ecx, eax
  0050DC19:  ff 52 34              call    dword ptr [edx + 0x34]
  0050DC1C:  5f                    pop     edi
  0050DC1D:  5e                    pop     esi
  0050DC1E:  5b                    pop     ebx
  0050DC1F:  c3                    ret     
  0050DC20:  33 c0                 xor     eax, eax
  0050DC22:  8b c8                 mov     ecx, eax
  0050DC24:  8b 10                 mov     edx, dword ptr [eax]
  0050DC26:  ff 52 34              call    dword ptr [edx + 0x34]
  0050DC29:  5f                    pop     edi
  0050DC2A:  5e                    pop     esi
  0050DC2B:  5b                    pop     ebx
  0050DC2C:  c3                    ret     
  0050DC2D:  8b 8e 84 02 00 00     mov     ecx, dword ptr [esi + 0x284]
  0050DC33:  8b 01                 mov     eax, dword ptr [ecx]
  0050DC35:  ff 50 6c              call    dword ptr [eax + 0x6c]
  0050DC38:  84 c0                 test    al, al
  0050DC3A:  74 07                 je      0x50dc43
  0050DC3C:  8b cb                 mov     ecx, ebx
  0050DC3E:  e8 6d 1b fe ff        call    0x4ef7b0
  0050DC43:  8b 8e 88 02 00 00     mov     ecx, dword ptr [esi + 0x288]
  0050DC49:  8b 11                 mov     edx, dword ptr [ecx]
  0050DC4B:  ff 52 6c              call    dword ptr [edx + 0x6c]
  0050DC4E:  84 c0                 test    al, al
  0050DC50:  74 07                 je      0x50dc59
  0050DC52:  8b cb                 mov     ecx, ebx
  0050DC54:  e8 a7 1b fe ff        call    0x4ef800
  0050DC59:  8b 8e 8c 02 00 00     mov     ecx, dword ptr [esi + 0x28c]
  0050DC5F:  8b 01                 mov     eax, dword ptr [ecx]
  0050DC61:  ff 50 6c              call    dword ptr [eax + 0x6c]
  0050DC64:  84 c0                 test    al, al
  0050DC66:  74 07                 je      0x50dc6f
  0050DC68:  8b cb                 mov     ecx, ebx
  0050DC6A:  e8 e1 1b fe ff        call    0x4ef850
  0050DC6F:  8b 8e 90 02 00 00     mov     ecx, dword ptr [esi + 0x290]
  0050DC75:  8b 11                 mov     edx, dword ptr [ecx]
  0050DC77:  ff 52 6c              call    dword ptr [edx + 0x6c]
  0050DC7A:  84 c0                 test    al, al
  0050DC7C:  74 07                 je      0x50dc85
  0050DC7E:  8b cb                 mov     ecx, ebx
  0050DC80:  e8 1b 1c fe ff        call    0x4ef8a0
  0050DC85:  8b 8e 94 02 00 00     mov     ecx, dword ptr [esi + 0x294]
  0050DC8B:  8b 01                 mov     eax, dword ptr [ecx]
  0050DC8D:  ff 50 6c              call    dword ptr [eax + 0x6c]
  0050DC90:  84 c0                 test    al, al
  0050DC92:  74 07                 je      0x50dc9b
  0050DC94:  8b cb                 mov     ecx, ebx
  0050DC96:  e8 55 1c fe ff        call    0x4ef8f0
  0050DC9B:  8b 8e 98 02 00 00     mov     ecx, dword ptr [esi + 0x298]
  0050DCA1:  8b 11                 mov     edx, dword ptr [ecx]
  0050DCA3:  ff 52 6c              call    dword ptr [edx + 0x6c]
  0050DCA6:  84 c0                 test    al, al
  0050DCA8:  74 07                 je      0x50dcb1
  0050DCAA:  8b cb                 mov     ecx, ebx
  0050DCAC:  e8 8f 1c fe ff        call    0x4ef940
  0050DCB1:  8b 8e 9c 02 00 00     mov     ecx, dword ptr [esi + 0x29c]
  0050DCB7:  8b 01                 mov     eax, dword ptr [ecx]
  0050DCB9:  ff 50 6c              call    dword ptr [eax + 0x6c]
  0050DCBC:  84 c0                 test    al, al
  0050DCBE:  74 07                 je      0x50dcc7
  0050DCC0:  8b cb                 mov     ecx, ebx
  0050DCC2:  e8 09 1d fe ff        call    0x4ef9d0
  0050DCC7:  8b 8e a0 02 00 00     mov     ecx, dword ptr [esi + 0x2a0]
  0050DCCD:  8b 11                 mov     edx, dword ptr [ecx]
  0050DCCF:  ff 52 6c              call    dword ptr [edx + 0x6c]
  0050DCD2:  84 c0                 test    al, al
  0050DCD4:  74 07                 je      0x50dcdd
  0050DCD6:  8b cb                 mov     ecx, ebx
  0050DCD8:  e8 43 1d fe ff        call    0x4efa20
  0050DCDD:  8b 8e a4 02 00 00     mov     ecx, dword ptr [esi + 0x2a4]
  0050DCE3:  8b 01                 mov     eax, dword ptr [ecx]
  0050DCE5:  ff 50 6c              call    dword ptr [eax + 0x6c]
  0050DCE8:  84 c0                 test    al, al
  0050DCEA:  74 07                 je      0x50dcf3
  0050DCEC:  8b cb                 mov     ecx, ebx
  0050DCEE:  e8 7d 1d fe ff        call    0x4efa70
  0050DCF3:  8b 8e a8 02 00 00     mov     ecx, dword ptr [esi + 0x2a8]
  0050DCF9:  8b 11                 mov     edx, dword ptr [ecx]
  0050DCFB:  ff 52 6c              call    dword ptr [edx + 0x6c]
  0050DCFE:  84 c0                 test    al, al
  0050DD00:  74 07                 je      0x50dd09
  0050DD02:  8b cb                 mov     ecx, ebx
  0050DD04:  e8 47 1e fe ff        call    0x4efb50
  0050DD09:  8b 8e 84 02 00 00     mov     ecx, dword ptr [esi + 0x284]
  0050DD0F:  6a 00                 push    0
  0050DD11:  8b 01                 mov     eax, dword ptr [ecx]
  0050DD13:  ff 50 2c              call    dword ptr [eax + 0x2c]
  0050DD16:  8b 8e 88 02 00 00     mov     ecx, dword ptr [esi + 0x288]
  0050DD1C:  6a 00                 push    0
  0050DD1E:  8b 11                 mov     edx, dword ptr [ecx]
  0050DD20:  ff 52 2c              call    dword ptr [edx + 0x2c]
  0050DD23:  8b 8e 8c 02 00 00     mov     ecx, dword ptr [esi + 0x28c]
  0050DD29:  6a 00                 push    0
  0050DD2B:  8b 01                 mov     eax, dword ptr [ecx]
  0050DD2D:  ff 50 2c              call    dword ptr [eax + 0x2c]
  0050DD30:  8b 8e 90 02 00 00     mov     ecx, dword ptr [esi + 0x290]
  0050DD36:  6a 00                 push    0
  0050DD38:  8b 11                 mov     edx, dword ptr [ecx]
  0050DD3A:  ff 52 2c              call    dword ptr [edx + 0x2c]
  0050DD3D:  8b 8e 94 02 00 00     mov     ecx, dword ptr [esi + 0x294]
  0050DD43:  6a 00                 push    0
  0050DD45:  8b 01                 mov     eax, dword ptr [ecx]
  0050DD47:  ff 50 2c              call    dword ptr [eax + 0x2c]
  0050DD4A:  8b 8e 98 02 00 00     mov     ecx, dword ptr [esi + 0x298]
  0050DD50:  6a 00                 push    0
  0050DD52:  8b 11                 mov     edx, dword ptr [ecx]
  0050DD54:  ff 52 2c              call    dword ptr [edx + 0x2c]
  0050DD57:  8b 8e 9c 02 00 00     mov     ecx, dword ptr [esi + 0x29c]
  0050DD5D:  6a 00                 push    0
  0050DD5F:  8b 01                 mov     eax, dword ptr [ecx]
  0050DD61:  ff 50 2c              call    dword ptr [eax + 0x2c]
  0050DD64:  8b 8e a0 02 00 00     mov     ecx, dword ptr [esi + 0x2a0]
  0050DD6A:  6a 00                 push    0
  0050DD6C:  8b 11                 mov     edx, dword ptr [ecx]
  0050DD6E:  ff 52 2c              call    dword ptr [edx + 0x2c]
  0050DD71:  8b 8e a4 02 00 00     mov     ecx, dword ptr [esi + 0x2a4]
  0050DD77:  6a 00                 push    0
  0050DD79:  8b 01                 mov     eax, dword ptr [ecx]
  0050DD7B:  ff 50 2c              call    dword ptr [eax + 0x2c]
  0050DD7E:  8b 8e a8 02 00 00     mov     ecx, dword ptr [esi + 0x2a8]
  0050DD84:  6a 00                 push    0
  0050DD86:  8b 11                 mov     edx, dword ptr [ecx]
  0050DD88:  ff 52 2c              call    dword ptr [edx + 0x2c]
  0050DD8B:  5f                    pop     edi
  0050DD8C:  5e                    pop     esi
  0050DD8D:  5b                    pop     ebx
  0050DD8E:  c3                    ret     
  0050DD8F:  90                    nop     

; Function: GARAGE_sub_0050DDA0
; Address:  0x0050DDA0 - 0x0050E1C0 (1056 bytes)
; Module:   fe_garage.c
; Target:   Porsche.exe (MSVC 6.0 / Win32 PE)
.intel_syntax noprefix
_GARAGE_sub_0050DDA0:
  0050DDA0:  56                    push    esi
  0050DDA1:  57                    push    edi
  0050DDA2:  8b f1                 mov     esi, ecx
  0050DDA4:  e8 57 db ff ff        call    0x50b900
  0050DDA9:  6a 00                 push    0
  0050DDAB:  68 b8 5c 5d 00        push    0x5d5cb8
  0050DDB0:  68 a8 b6 5c 00        push    0x5cb6a8
  0050DDB5:  6a 00                 push    0
  0050DDB7:  68 74 51 5d 00        push    0x5d5174
  0050DDBC:  e8 7f 91 fa ff        call    0x4b6f40
  0050DDC1:  83 c4 04              add     esp, 4
  0050DDC4:  50                    push    eax
  0050DDC5:  e8 ad 1a 09 00        call    0x59f877
  0050DDCA:  8b 10                 mov     edx, dword ptr [eax]
  0050DDCC:  83 c4 14              add     esp, 0x14
  0050DDCF:  8b c8                 mov     ecx, eax
  0050DDD1:  ff 92 8c 00 00 00     call    dword ptr [edx + 0x8c]
  0050DDD7:  8b 8e a8 02 00 00     mov     ecx, dword ptr [esi + 0x2a8]
  0050DDDD:  8b f8                 mov     edi, eax
  0050DDDF:  8b 01                 mov     eax, dword ptr [ecx]
  0050DDE1:  ff 50 6c              call    dword ptr [eax + 0x6c]
  0050DDE4:  84 c0                 test    al, al
  0050DDE6:  74 75                 je      0x50de5d
  0050DDE8:  8b 8e 84 02 00 00     mov     ecx, dword ptr [esi + 0x284]
  0050DDEE:  6a 00                 push    0
  0050DDF0:  8b 11                 mov     edx, dword ptr [ecx]
  0050DDF2:  ff 52 2c              call    dword ptr [edx + 0x2c]
  0050DDF5:  8b 8e 88 02 00 00     mov     ecx, dword ptr [esi + 0x288]
  0050DDFB:  6a 00                 push    0
  0050DDFD:  8b 01                 mov     eax, dword ptr [ecx]
  0050DDFF:  ff 50 2c              call    dword ptr [eax + 0x2c]
  0050DE02:  8b 8e 8c 02 00 00     mov     ecx, dword ptr [esi + 0x28c]
  0050DE08:  6a 00                 push    0
  0050DE0A:  8b 11                 mov     edx, dword ptr [ecx]
  0050DE0C:  ff 52 2c              call    dword ptr [edx + 0x2c]
  0050DE0F:  8b 8e 90 02 00 00     mov     ecx, dword ptr [esi + 0x290]
  0050DE15:  6a 00                 push    0
  0050DE17:  8b 01                 mov     eax, dword ptr [ecx]
  0050DE19:  ff 50 2c              call    dword ptr [eax + 0x2c]
  0050DE1C:  8b 8e 94 02 00 00     mov     ecx, dword ptr [esi + 0x294]
  0050DE22:  6a 00                 push    0
  0050DE24:  8b 11                 mov     edx, dword ptr [ecx]
  0050DE26:  ff 52 2c              call    dword ptr [edx + 0x2c]
  0050DE29:  8b 8e 98 02 00 00     mov     ecx, dword ptr [esi + 0x298]
  0050DE2F:  6a 00                 push    0
  0050DE31:  8b 01                 mov     eax, dword ptr [ecx]
  0050DE33:  ff 50 2c              call    dword ptr [eax + 0x2c]
  0050DE36:  8b 8e 9c 02 00 00     mov     ecx, dword ptr [esi + 0x29c]
  0050DE3C:  6a 00                 push    0
  0050DE3E:  8b 11                 mov     edx, dword ptr [ecx]
  0050DE40:  ff 52 2c              call    dword ptr [edx + 0x2c]
  0050DE43:  8b 8e a0 02 00 00     mov     ecx, dword ptr [esi + 0x2a0]
  0050DE49:  6a 00                 push    0
  0050DE4B:  8b 01                 mov     eax, dword ptr [ecx]
  0050DE4D:  ff 50 2c              call    dword ptr [eax + 0x2c]
  0050DE50:  8b 8e a4 02 00 00     mov     ecx, dword ptr [esi + 0x2a4]
  0050DE56:  6a 00                 push    0
  0050DE58:  8b 11                 mov     edx, dword ptr [ecx]
  0050DE5A:  ff 52 2c              call    dword ptr [edx + 0x2c]
  0050DE5D:  8b 8e 84 02 00 00     mov     ecx, dword ptr [esi + 0x284]
  0050DE63:  8d 86 ac 02 00 00     lea     eax, [esi + 0x2ac]
  0050DE69:  50                    push    eax
  0050DE6A:  8b 11                 mov     edx, dword ptr [ecx]
  0050DE6C:  ff 52 6c              call    dword ptr [edx + 0x6c]
  0050DE6F:  84 c0                 test    al, al
  0050DE71:  0f 94 c0              sete    al
  0050DE74:  50                    push    eax
  0050DE75:  68 4c a6 5d 00        push    0x5da64c
  0050DE7A:  8b ce                 mov     ecx, esi
  0050DE7C:  e8 9f e7 ff ff        call    0x50c620
  0050DE81:  8b 8e 88 02 00 00     mov     ecx, dword ptr [esi + 0x288]
  0050DE87:  8d 96 b0 02 00 00     lea     edx, [esi + 0x2b0]
  0050DE8D:  52                    push    edx
  0050DE8E:  8b 01                 mov     eax, dword ptr [ecx]
  0050DE90:  ff 50 6c              call    dword ptr [eax + 0x6c]
  0050DE93:  84 c0                 test    al, al
  0050DE95:  0f 94 c1              sete    cl
  0050DE98:  51                    push    ecx
  0050DE99:  68 3c a6 5d 00        push    0x5da63c
  0050DE9E:  8b ce                 mov     ecx, esi
  0050DEA0:  e8 7b e7 ff ff        call    0x50c620
  0050DEA5:  8b 8e 8c 02 00 00     mov     ecx, dword ptr [esi + 0x28c]
  0050DEAB:  8d 96 b4 02 00 00     lea     edx, [esi + 0x2b4]
  0050DEB1:  52                    push    edx
  0050DEB2:  8b 01                 mov     eax, dword ptr [ecx]
  0050DEB4:  ff 50 6c              call    dword ptr [eax + 0x6c]
  0050DEB7:  84 c0                 test    al, al
  0050DEB9:  0f 94 c1              sete    cl
  0050DEBC:  51                    push    ecx
  0050DEBD:  68 28 a6 5d 00        push    0x5da628
  0050DEC2:  8b ce                 mov     ecx, esi
  0050DEC4:  e8 57 e7 ff ff        call    0x50c620
  0050DEC9:  8b 8e 90 02 00 00     mov     ecx, dword ptr [esi + 0x290]
  0050DECF:  8d 96 b8 02 00 00     lea     edx, [esi + 0x2b8]
  0050DED5:  52                    push    edx
  0050DED6:  8b 01                 mov     eax, dword ptr [ecx]
  0050DED8:  ff 50 6c              call    dword ptr [eax + 0x6c]
  0050DEDB:  84 c0                 test    al, al
  0050DEDD:  0f 94 c1              sete    cl
  0050DEE0:  51                    push    ecx
  0050DEE1:  68 14 a6 5d 00        push    0x5da614
  0050DEE6:  8b ce                 mov     ecx, esi
  0050DEE8:  e8 33 e7 ff ff        call    0x50c620
  0050DEED:  8b 8e 94 02 00 00     mov     ecx, dword ptr [esi + 0x294]
  0050DEF3:  8d 96 bc 02 00 00     lea     edx, [esi + 0x2bc]
  0050DEF9:  52                    push    edx
  0050DEFA:  8b 01                 mov     eax, dword ptr [ecx]
  0050DEFC:  ff 50 6c              call    dword ptr [eax + 0x6c]
  0050DEFF:  84 c0                 test    al, al
  0050DF01:  0f 94 c1              sete    cl
  0050DF04:  51                    push    ecx
  0050DF05:  68 04 a6 5d 00        push    0x5da604
  0050DF0A:  8b ce                 mov     ecx, esi
  0050DF0C:  e8 0f e7 ff ff        call    0x50c620
  0050DF11:  8b 8e 98 02 00 00     mov     ecx, dword ptr [esi + 0x298]
  0050DF17:  8d 96 c0 02 00 00     lea     edx, [esi + 0x2c0]
  0050DF1D:  52                    push    edx
  0050DF1E:  8b 01                 mov     eax, dword ptr [ecx]
  0050DF20:  ff 50 6c              call    dword ptr [eax + 0x6c]
  0050DF23:  84 c0                 test    al, al
  0050DF25:  0f 94 c1              sete    cl
  0050DF28:  51                    push    ecx
  0050DF29:  68 f4 a5 5d 00        push    0x5da5f4
  0050DF2E:  8b ce                 mov     ecx, esi
  0050DF30:  e8 eb e6 ff ff        call    0x50c620
  0050DF35:  8b 8e 9c 02 00 00     mov     ecx, dword ptr [esi + 0x29c]
  0050DF3B:  8d 96 c4 02 00 00     lea     edx, [esi + 0x2c4]
  0050DF41:  52                    push    edx
  0050DF42:  8b 01                 mov     eax, dword ptr [ecx]
  0050DF44:  ff 50 6c              call    dword ptr [eax + 0x6c]
  0050DF47:  84 c0                 test    al, al
  0050DF49:  0f 94 c1              sete    cl
  0050DF4C:  51                    push    ecx
  0050DF4D:  68 e4 a5 5d 00        push    0x5da5e4
  0050DF52:  8b ce                 mov     ecx, esi
  0050DF54:  e8 c7 e6 ff ff        call    0x50c620
  0050DF59:  8b 8e a0 02 00 00     mov     ecx, dword ptr [esi + 0x2a0]
  0050DF5F:  8d 96 c8 02 00 00     lea     edx, [esi + 0x2c8]
  0050DF65:  52                    push    edx
  0050DF66:  8b 01                 mov     eax, dword ptr [ecx]
  0050DF68:  ff 50 6c              call    dword ptr [eax + 0x6c]
  0050DF6B:  84 c0                 test    al, al
  0050DF6D:  0f 94 c1              sete    cl
  0050DF70:  51                    push    ecx
  0050DF71:  68 d8 a5 5d 00        push    0x5da5d8
  0050DF76:  8b ce                 mov     ecx, esi
  0050DF78:  e8 a3 e6 ff ff        call    0x50c620
  0050DF7D:  8b 8e a4 02 00 00     mov     ecx, dword ptr [esi + 0x2a4]
  0050DF83:  8d 96 cc 02 00 00     lea     edx, [esi + 0x2cc]
  0050DF89:  52                    push    edx
  0050DF8A:  8b 01                 mov     eax, dword ptr [ecx]
  0050DF8C:  ff 50 6c              call    dword ptr [eax + 0x6c]
  0050DF8F:  84 c0                 test    al, al
  0050DF91:  0f 94 c1              sete    cl
  0050DF94:  51                    push    ecx
  0050DF95:  68 c8 a5 5d 00        push    0x5da5c8
  0050DF9A:  8b ce                 mov     ecx, esi
  0050DF9C:  e8 7f e6 ff ff        call    0x50c620
  0050DFA1:  8b 8e a8 02 00 00     mov     ecx, dword ptr [esi + 0x2a8]
  0050DFA7:  8d 96 d0 02 00 00     lea     edx, [esi + 0x2d0]
  0050DFAD:  52                    push    edx
  0050DFAE:  8b 01                 mov     eax, dword ptr [ecx]
  0050DFB0:  ff 50 6c              call    dword ptr [eax + 0x6c]
  0050DFB3:  84 c0                 test    al, al
  0050DFB5:  0f 94 c1              sete    cl
  0050DFB8:  51                    push    ecx
  0050DFB9:  68 b8 a5 5d 00        push    0x5da5b8
  0050DFBE:  8b ce                 mov     ecx, esi
  0050DFC0:  e8 5b e6 ff ff        call    0x50c620
  0050DFC5:  85 ff                 test    edi, edi
  0050DFC7:  0f 84 22 01 00 00     je      0x50e0ef
  0050DFCD:  8b cf                 mov     ecx, edi
  0050DFCF:  e8 0c 0f fe ff        call    0x4eeee0
  0050DFD4:  8b 8e 84 02 00 00     mov     ecx, dword ptr [esi + 0x284]
  0050DFDA:  85 c0                 test    eax, eax
  0050DFDC:  75 07                 jne     0x50dfe5
  0050DFDE:  e8 3d 9c fa ff        call    0x4b7c20
  0050DFE3:  eb 05                 jmp     0x50dfea
  0050DFE5:  e8 46 9c fa ff        call    0x4b7c30
  0050DFEA:  8b cf                 mov     ecx, edi
  0050DFEC:  e8 4f 0f fe ff        call    0x4eef40
  0050DFF1:  8b 8e 88 02 00 00     mov     ecx, dword ptr [esi + 0x288]
  0050DFF7:  85 c0                 test    eax, eax
  0050DFF9:  75 07                 jne     0x50e002
  0050DFFB:  e8 20 9c fa ff        call    0x4b7c20
  0050E000:  eb 05                 jmp     0x50e007
  0050E002:  e8 29 9c fa ff        call    0x4b7c30
  0050E007:  8b cf                 mov     ecx, edi
  0050E009:  e8 92 0f fe ff        call    0x4eefa0
  0050E00E:  8b 8e 8c 02 00 00     mov     ecx, dword ptr [esi + 0x28c]
  0050E014:  85 c0                 test    eax, eax
  0050E016:  75 07                 jne     0x50e01f
  0050E018:  e8 03 9c fa ff        call    0x4b7c20
  0050E01D:  eb 05                 jmp     0x50e024
  0050E01F:  e8 0c 9c fa ff        call    0x4b7c30
  0050E024:  8b cf                 mov     ecx, edi
  0050E026:  e8 d5 0f fe ff        call    0x4ef000
  0050E02B:  8b 8e 90 02 00 00     mov     ecx, dword ptr [esi + 0x290]
  0050E031:  85 c0                 test    eax, eax
  0050E033:  75 07                 jne     0x50e03c
  0050E035:  e8 e6 9b fa ff        call    0x4b7c20
  0050E03A:  eb 05                 jmp     0x50e041
  0050E03C:  e8 ef 9b fa ff        call    0x4b7c30
  0050E041:  8b cf                 mov     ecx, edi
  0050E043:  e8 18 10 fe ff        call    0x4ef060
  0050E048:  8b 8e 94 02 00 00     mov     ecx, dword ptr [esi + 0x294]
  0050E04E:  85 c0                 test    eax, eax
  0050E050:  75 07                 jne     0x50e059
  0050E052:  e8 c9 9b fa ff        call    0x4b7c20
  0050E057:  eb 05                 jmp     0x50e05e
  0050E059:  e8 d2 9b fa ff        call    0x4b7c30
  0050E05E:  8b cf                 mov     ecx, edi
  0050E060:  e8 5b 10 fe ff        call    0x4ef0c0
  0050E065:  8b 8e 98 02 00 00     mov     ecx, dword ptr [esi + 0x298]
  0050E06B:  85 c0                 test    eax, eax
  0050E06D:  75 07                 jne     0x50e076
  0050E06F:  e8 ac 9b fa ff        call    0x4b7c20
  0050E074:  eb 05                 jmp     0x50e07b
  0050E076:  e8 b5 9b fa ff        call    0x4b7c30
  0050E07B:  8b cf                 mov     ecx, edi
  0050E07D:  e8 fe 10 fe ff        call    0x4ef180
  0050E082:  8b 8e 9c 02 00 00     mov     ecx, dword ptr [esi + 0x29c]
  0050E088:  85 c0                 test    eax, eax
  0050E08A:  75 07                 jne     0x50e093
  0050E08C:  e8 8f 9b fa ff        call    0x4b7c20
  0050E091:  eb 05                 jmp     0x50e098
  0050E093:  e8 98 9b fa ff        call    0x4b7c30
  0050E098:  8b cf                 mov     ecx, edi
  0050E09A:  e8 41 11 fe ff        call    0x4ef1e0
  0050E09F:  8b 8e a0 02 00 00     mov     ecx, dword ptr [esi + 0x2a0]
  0050E0A5:  85 c0                 test    eax, eax
  0050E0A7:  75 07                 jne     0x50e0b0
  0050E0A9:  e8 72 9b fa ff        call    0x4b7c20
  0050E0AE:  eb 05                 jmp     0x50e0b5
  0050E0B0:  e8 7b 9b fa ff        call    0x4b7c30
  0050E0B5:  8b cf                 mov     ecx, edi
  0050E0B7:  e8 84 11 fe ff        call    0x4ef240
  0050E0BC:  8b 8e a4 02 00 00     mov     ecx, dword ptr [esi + 0x2a4]
  0050E0C2:  85 c0                 test    eax, eax
  0050E0C4:  75 07                 jne     0x50e0cd
  0050E0C6:  e8 55 9b fa ff        call    0x4b7c20
  0050E0CB:  eb 05                 jmp     0x50e0d2
  0050E0CD:  e8 5e 9b fa ff        call    0x4b7c30
  0050E0D2:  8b cf                 mov     ecx, edi
  0050E0D4:  e8 c7 11 fe ff        call    0x4ef2a0
  0050E0D9:  8b 8e a8 02 00 00     mov     ecx, dword ptr [esi + 0x2a8]
  0050E0DF:  85 c0                 test    eax, eax
  0050E0E1:  75 07                 jne     0x50e0ea
  0050E0E3:  e8 38 9b fa ff        call    0x4b7c20
  0050E0E8:  eb 05                 jmp     0x50e0ef
  0050E0EA:  e8 41 9b fa ff        call    0x4b7c30
  0050E0EF:  8b 8e 84 02 00 00     mov     ecx, dword ptr [esi + 0x284]
  0050E0F5:  8b 11                 mov     edx, dword ptr [ecx]
  0050E0F7:  ff 52 6c              call    dword ptr [edx + 0x6c]
  0050E0FA:  84 c0                 test    al, al
  0050E0FC:  0f 85 9e 00 00 00     jne     0x50e1a0
  0050E102:  8b 8e 88 02 00 00     mov     ecx, dword ptr [esi + 0x288]
  0050E108:  8b 01                 mov     eax, dword ptr [ecx]
  0050E10A:  ff 50 6c              call    dword ptr [eax + 0x6c]
  0050E10D:  84 c0                 test    al, al
  0050E10F:  0f 85 8b 00 00 00     jne     0x50e1a0
  0050E115:  8b 8e 8c 02 00 00     mov     ecx, dword ptr [esi + 0x28c]
  0050E11B:  8b 11                 mov     edx, dword ptr [ecx]
  0050E11D:  ff 52 6c              call    dword ptr [edx + 0x6c]
  0050E120:  84 c0                 test    al, al
  0050E122:  75 7c                 jne     0x50e1a0
  0050E124:  8b 8e 90 02 00 00     mov     ecx, dword ptr [esi + 0x290]
  0050E12A:  8b 01                 mov     eax, dword ptr [ecx]
  0050E12C:  ff 50 6c              call    dword ptr [eax + 0x6c]
  0050E12F:  84 c0                 test    al, al
  0050E131:  75 6d                 jne     0x50e1a0
  0050E133:  8b 8e 94 02 00 00     mov     ecx, dword ptr [esi + 0x294]
  0050E139:  8b 11                 mov     edx, dword ptr [ecx]
  0050E13B:  ff 52 6c              call    dword ptr [edx + 0x6c]
  0050E13E:  84 c0                 test    al, al
  0050E140:  75 5e                 jne     0x50e1a0
  0050E142:  8b 8e 98 02 00 00     mov     ecx, dword ptr [esi + 0x298]
  0050E148:  8b 01                 mov     eax, dword ptr [ecx]
  0050E14A:  ff 50 6c              call    dword ptr [eax + 0x6c]
  0050E14D:  84 c0                 test    al, al
  0050E14F:  75 4f                 jne     0x50e1a0
  0050E151:  8b 8e 9c 02 00 00     mov     ecx, dword ptr [esi + 0x29c]
  0050E157:  8b 11                 mov     edx, dword ptr [ecx]
  0050E159:  ff 52 6c              call    dword ptr [edx + 0x6c]
  0050E15C:  84 c0                 test    al, al
  0050E15E:  75 40                 jne     0x50e1a0
  0050E160:  8b 8e a0 02 00 00     mov     ecx, dword ptr [esi + 0x2a0]
  0050E166:  8b 01                 mov     eax, dword ptr [ecx]
  0050E168:  ff 50 6c              call    dword ptr [eax + 0x6c]
  0050E16B:  84 c0                 test    al, al
  0050E16D:  75 31                 jne     0x50e1a0
  0050E16F:  8b 8e a4 02 00 00     mov     ecx, dword ptr [esi + 0x2a4]
  0050E175:  8b 11                 mov     edx, dword ptr [ecx]
  0050E177:  ff 52 6c              call    dword ptr [edx + 0x6c]
  0050E17A:  84 c0                 test    al, al
  0050E17C:  75 22                 jne     0x50e1a0
  0050E17E:  8b 8e a8 02 00 00     mov     ecx, dword ptr [esi + 0x2a8]
  0050E184:  8b 01                 mov     eax, dword ptr [ecx]
  0050E186:  ff 50 6c              call    dword ptr [eax + 0x6c]
  0050E189:  84 c0                 test    al, al
  0050E18B:  75 13                 jne     0x50e1a0
  0050E18D:  6a 00                 push    0
  0050E18F:  6a 00                 push    0
  0050E191:  68 a4 a5 5d 00        push    0x5da5a4
  0050E196:  8b ce                 mov     ecx, esi
  0050E198:  e8 f3 e3 ff ff        call    0x50c590
  0050E19D:  5f                    pop     edi
  0050E19E:  5e                    pop     esi
  0050E19F:  c3                    ret     
  0050E1A0:  6a 00                 push    0
  0050E1A2:  6a 01                 push    1
  0050E1A4:  68 a4 a5 5d 00        push    0x5da5a4
  0050E1A9:  8b ce                 mov     ecx, esi
  0050E1AB:  e8 e0 e3 ff ff        call    0x50c590
  0050E1B0:  5f                    pop     edi
  0050E1B1:  5e                    pop     esi
  0050E1B2:  c3                    ret     
  0050E1B3:  90                    nop     
  0050E1B4:  90                    nop     
  0050E1B5:  90                    nop     
  0050E1B6:  90                    nop     
  0050E1B7:  90                    nop     
  0050E1B8:  90                    nop     
  0050E1B9:  90                    nop     
  0050E1BA:  90                    nop     
  0050E1BB:  90                    nop     
  0050E1BC:  90                    nop     
  0050E1BD:  90                    nop     
  0050E1BE:  90                    nop     
  0050E1BF:  90                    nop     

; Function: GARAGE_sub_0050E1C0
; Address:  0x0050E1C0 - 0x0050E2C4 (260 bytes)
; Module:   fe_garage.c
; Target:   Porsche.exe (MSVC 6.0 / Win32 PE)
.intel_syntax noprefix
_GARAGE_sub_0050E1C0:
  0050E1C0:  8b 44 24 04           mov     eax, dword ptr [esp + 4]
  0050E1C4:  56                    push    esi
  0050E1C5:  57                    push    edi
  0050E1C6:  8b f1                 mov     esi, ecx
  0050E1C8:  50                    push    eax
  0050E1C9:  e8 22 f6 ff ff        call    0x50d7f0
  0050E1CE:  33 ff                 xor     edi, edi
  0050E1D0:  c7 06 84 7b 5b 00     mov     dword ptr [esi], 0x5b7b84
  0050E1D6:  57                    push    edi
  0050E1D7:  68 b8 5c 5d 00        push    0x5d5cb8
  0050E1DC:  68 a8 b6 5c 00        push    0x5cb6a8
  0050E1E1:  57                    push    edi
  0050E1E2:  68 74 51 5d 00        push    0x5d5174
  0050E1E7:  89 be dc 02 00 00     mov     dword ptr [esi + 0x2dc], edi
  0050E1ED:  89 be e0 02 00 00     mov     dword ptr [esi + 0x2e0], edi
  0050E1F3:  89 be e4 02 00 00     mov     dword ptr [esi + 0x2e4], edi
  0050E1F9:  89 be e8 02 00 00     mov     dword ptr [esi + 0x2e8], edi
  0050E1FF:  89 be ec 02 00 00     mov     dword ptr [esi + 0x2ec], edi
  0050E205:  89 be f0 02 00 00     mov     dword ptr [esi + 0x2f0], edi
  0050E20B:  89 be f4 02 00 00     mov     dword ptr [esi + 0x2f4], edi
  0050E211:  e8 2a 8d fa ff        call    0x4b6f40
  0050E216:  83 c4 04              add     esp, 4
  0050E219:  50                    push    eax
  0050E21A:  e8 58 16 09 00        call    0x59f877
  0050E21F:  83 c4 14              add     esp, 0x14
  0050E222:  8b ce                 mov     ecx, esi
  0050E224:  89 86 d4 02 00 00     mov     dword ptr [esi + 0x2d4], eax
  0050E22A:  68 20 6a 4f 00        push    0x4f6a20
  0050E22F:  68 d0 a6 5d 00        push    0x5da6d0
  0050E234:  e8 37 e2 ff ff        call    0x50c470
  0050E239:  68 30 6a 4f 00        push    0x4f6a30
  0050E23E:  68 c4 a6 5d 00        push    0x5da6c4
  0050E243:  8b ce                 mov     ecx, esi
  0050E245:  e8 26 e2 ff ff        call    0x50c470
  0050E24A:  68 00 e7 50 00        push    0x50e700
  0050E24F:  68 b4 a6 5d 00        push    0x5da6b4
  0050E254:  8b ce                 mov     ecx, esi
  0050E256:  e8 15 e2 ff ff        call    0x50c470
  0050E25B:  68 20 e7 50 00        push    0x50e720
  0050E260:  68 a4 a6 5d 00        push    0x5da6a4
  0050E265:  8b ce                 mov     ecx, esi
  0050E267:  e8 04 e2 ff ff        call    0x50c470
  0050E26C:  68 40 e7 50 00        push    0x50e740
  0050E271:  68 98 a6 5d 00        push    0x5da698
  0050E276:  8b ce                 mov     ecx, esi
  0050E278:  e8 f3 e1 ff ff        call    0x50c470
  0050E27D:  68 50 e7 50 00        push    0x50e750
  0050E282:  68 84 a6 5d 00        push    0x5da684
  0050E287:  8b ce                 mov     ecx, esi
  0050E289:  e8 e2 e1 ff ff        call    0x50c470
  0050E28E:  e8 4d 19 fd ff        call    0x4dfbe0
  0050E293:  50                    push    eax
  0050E294:  68 08 01 00 00        push    0x108
  0050E299:  e8 22 f2 08 00        call    0x59d4c0
  0050E29E:  83 c4 08              add     esp, 8
  0050E2A1:  3b c7                 cmp     eax, edi
  0050E2A3:  74 1f                 je      0x50e2c4
  0050E2A5:  57                    push    edi
  0050E2A6:  57                    push    edi
  0050E2A7:  6a 08                 push    8
  0050E2A9:  6a 01                 push    1
  0050E2AB:  68 20 03 00 00        push    0x320
  0050E2B0:  8b c8                 mov     ecx, eax
  0050E2B2:  e8 59 44 00 00        call    0x512710
  0050E2B7:  89 86 d8 02 00 00     mov     dword ptr [esi + 0x2d8], eax
  0050E2BD:  8b c6                 mov     eax, esi
  0050E2BF:  5f                    pop     edi
  0050E2C0:  5e                    pop     esi
  0050E2C1:  c2 04 00              ret     4

; Function: GARAGE_sub_510700
; Address:  0x00510700 - 0x00510710 (16 bytes)
; Module:   fe_garage.c
; Target:   Porsche.exe (MSVC 6.0 / Win32 PE)
.intel_syntax noprefix
_GARAGE_sub_510700:
  00510700:  6a 00                 push    0
  00510702:  e8 19 d1 f9 ff        call    0x4ad820
  00510707:  59                    pop     ecx
  00510708:  c3                    ret     
  00510709:  90                    nop     
  0051070A:  90                    nop     
  0051070B:  90                    nop     
  0051070C:  90                    nop     
  0051070D:  90                    nop     
  0051070E:  90                    nop     
  0051070F:  90                    nop     

; Function: GARAGE_sub_510b20
; Address:  0x00510B20 - 0x00510B40 (32 bytes)
; Module:   fe_garage.c
; Target:   Porsche.exe (MSVC 6.0 / Win32 PE)
.intel_syntax noprefix
_GARAGE_sub_510b20:
  00510B20:  8a 81 d8 00 00 00     mov     al, byte ptr [ecx + 0xd8]
  00510B26:  84 c0                 test    al, al
  00510B28:  75 10                 jne     0x510b3a
  00510B2A:  8b 81 dc 00 00 00     mov     eax, dword ptr [ecx + 0xdc]
  00510B30:  85 c0                 test    eax, eax
  00510B32:  75 06                 jne     0x510b3a
  00510B34:  b8 01 00 00 00        mov     eax, 1
  00510B39:  c3                    ret     
  00510B3A:  33 c0                 xor     eax, eax
  00510B3C:  c3                    ret     
  00510B3D:  90                    nop     
  00510B3E:  90                    nop     
  00510B3F:  90                    nop     

; Function: GARAGE_sub_510b40
; Address:  0x00510B40 - 0x00510B60 (32 bytes)
; Module:   fe_garage.c
; Target:   Porsche.exe (MSVC 6.0 / Win32 PE)
.intel_syntax noprefix
_GARAGE_sub_510b40:
  00510B40:  8a 81 d8 00 00 00     mov     al, byte ptr [ecx + 0xd8]
  00510B46:  84 c0                 test    al, al
  00510B48:  74 12                 je      0x510b5c
  00510B4A:  81 b9 dc 00 00 00 ff 00 00 00  cmp     dword ptr [ecx + 0xdc], 0xff
  00510B54:  75 06                 jne     0x510b5c
  00510B56:  b8 01 00 00 00        mov     eax, 1
  00510B5B:  c3                    ret     
  00510B5C:  33 c0                 xor     eax, eax
  00510B5E:  c3                    ret     
  00510B5F:  90                    nop     

; Function: GARAGE_sub_510b60
; Address:  0x00510B60 - 0x00510B70 (16 bytes)
; Module:   fe_garage.c
; Target:   Porsche.exe (MSVC 6.0 / Win32 PE)
.intel_syntax noprefix
_GARAGE_sub_510b60:
  00510B60:  8a 81 f8 00 00 00     mov     al, byte ptr [ecx + 0xf8]
  00510B66:  c6 81 f8 00 00 00 00  mov     byte ptr [ecx + 0xf8], 0
  00510B6D:  c3                    ret     
  00510B6E:  90                    nop     
  00510B6F:  90                    nop     

; Function: GARAGE_sub_510b70
; Address:  0x00510B70 - 0x00510B80 (16 bytes)
; Module:   fe_garage.c
; Target:   Porsche.exe (MSVC 6.0 / Win32 PE)
.intel_syntax noprefix
_GARAGE_sub_510b70:
  00510B70:  8a 81 f9 00 00 00     mov     al, byte ptr [ecx + 0xf9]
  00510B76:  c3                    ret     
  00510B77:  90                    nop     
  00510B78:  90                    nop     
  00510B79:  90                    nop     
  00510B7A:  90                    nop     
  00510B7B:  90                    nop     
  00510B7C:  90                    nop     
  00510B7D:  90                    nop     
  00510B7E:  90                    nop     
  00510B7F:  90                    nop     

; Function: GARAGE_sub_512fe0
; Address:  0x00512FE0 - 0x00512FF0 (16 bytes)
; Module:   fe_garage.c
; Target:   Porsche.exe (MSVC 6.0 / Win32 PE)
.intel_syntax noprefix
_GARAGE_sub_512fe0:
  00512FE0:  8b 81 fc 00 00 00     mov     eax, dword ptr [ecx + 0xfc]
  00512FE6:  8b 80 e4 00 00 00     mov     eax, dword ptr [eax + 0xe4]
  00512FEC:  c3                    ret     
  00512FED:  90                    nop     
  00512FEE:  90                    nop     
  00512FEF:  90                    nop     

; Function: GARAGE_sub_5130e0
; Address:  0x005130E0 - 0x00513100 (32 bytes)
; Module:   fe_garage.c
; Target:   Porsche.exe (MSVC 6.0 / Win32 PE)
.intel_syntax noprefix
_GARAGE_sub_5130e0:
  005130E0:  8a 81 f0 00 00 00     mov     al, byte ptr [ecx + 0xf0]
  005130E6:  84 c0                 test    al, al
  005130E8:  74 0a                 je      0x5130f4
  005130EA:  c6 81 f0 00 00 00 00  mov     byte ptr [ecx + 0xf0], 0
  005130F1:  b0 01                 mov     al, 1
  005130F3:  c3                    ret     
  005130F4:  32 c0                 xor     al, al
  005130F6:  c3                    ret     
  005130F7:  90                    nop     
  005130F8:  90                    nop     
  005130F9:  90                    nop     
  005130FA:  90                    nop     
  005130FB:  90                    nop     
  005130FC:  90                    nop     
  005130FD:  90                    nop     
  005130FE:  90                    nop     
  005130FF:  90                    nop     

; Function: GARAGE_sub_513c4d
; Address:  0x00513C4D - 0x00513C60 (19 bytes)
; Module:   fe_garage.c
; Target:   Porsche.exe (MSVC 6.0 / Win32 PE)
.intel_syntax noprefix
_GARAGE_sub_513c4d:
  00513C4D:  33 c0                 xor     eax, eax
  00513C4F:  5e                    pop     esi
  00513C50:  83 c4 10              add     esp, 0x10
  00513C53:  c2 08 00              ret     8
  00513C56:  90                    nop     
  00513C57:  90                    nop     
  00513C58:  90                    nop     
  00513C59:  90                    nop     
  00513C5A:  90                    nop     
  00513C5B:  90                    nop     
  00513C5C:  90                    nop     
  00513C5D:  90                    nop     
  00513C5E:  90                    nop     
  00513C5F:  90                    nop     

; Function: GARAGE_sub_5146d0
; Address:  0x005146D0 - 0x005146E3 (19 bytes)
; Module:   fe_garage.c
; Target:   Porsche.exe (MSVC 6.0 / Win32 PE)
.intel_syntax noprefix
_GARAGE_sub_5146d0:
  005146D0:  8b 44 24 04           mov     eax, dword ptr [esp + 4]
  005146D4:  85 c0                 test    eax, eax
  005146D6:  75 0b                 jne     0x5146e3
  005146D8:  e8 43 2e 00 00        call    0x517520
  005146DD:  83 c0 0e              add     eax, 0xe
  005146E0:  c2 04 00              ret     4

; Function: GARAGE_sub_515100
; Address:  0x00515100 - 0x00515113 (19 bytes)
; Module:   fe_garage.c
; Target:   Porsche.exe (MSVC 6.0 / Win32 PE)
.intel_syntax noprefix
_GARAGE_sub_515100:
  00515100:  8b 44 24 04           mov     eax, dword ptr [esp + 4]
  00515104:  85 c0                 test    eax, eax
  00515106:  75 0b                 jne     0x515113
  00515108:  e8 13 24 00 00        call    0x517520
  0051510D:  83 c0 0e              add     eax, 0xe
  00515110:  c2 04 00              ret     4

; Function: GARAGE_sub_51568a
; Address:  0x0051568A - 0x005156A0 (22 bytes)
; Module:   fe_garage.c
; Target:   Porsche.exe (MSVC 6.0 / Win32 PE)
.intel_syntax noprefix
_GARAGE_sub_51568a:
  0051568A:  33 c0                 xor     eax, eax
  0051568C:  89 46 24              mov     dword ptr [esi + 0x24], eax
  0051568F:  8b c6                 mov     eax, esi
  00515691:  5e                    pop     esi
  00515692:  c2 04 00              ret     4
  00515695:  90                    nop     
  00515696:  90                    nop     
  00515697:  90                    nop     
  00515698:  90                    nop     
  00515699:  90                    nop     
  0051569A:  90                    nop     
  0051569B:  90                    nop     
  0051569C:  90                    nop     
  0051569D:  90                    nop     
  0051569E:  90                    nop     
  0051569F:  90                    nop     

; Function: GARAGE_sub_515720
; Address:  0x00515720 - 0x00515730 (16 bytes)
; Module:   fe_garage.c
; Target:   Porsche.exe (MSVC 6.0 / Win32 PE)
.intel_syntax noprefix
_GARAGE_sub_515720:
  00515720:  b8 30 6d 5e 00        mov     eax, 0x5e6d30
  00515725:  c2 04 00              ret     4
  00515728:  90                    nop     
  00515729:  90                    nop     
  0051572A:  90                    nop     
  0051572B:  90                    nop     
  0051572C:  90                    nop     
  0051572D:  90                    nop     
  0051572E:  90                    nop     
  0051572F:  90                    nop     