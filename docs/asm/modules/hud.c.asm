; Module: hud.c
; Total Matched Functions: 83
; Target: Porsche.exe

; Function: HUD_sub_41e130
; Address:  0x0041E130 - 0x0041E140 (16 bytes)
; Module:   hud.c
; Target:   Porsche.exe (MSVC 6.0 / Win32 PE)
.intel_syntax noprefix
_HUD_sub_41e130:
  0041E130:  8b 44 24 04           mov     eax, dword ptr [esp + 4]
  0041E134:  89 81 ac 00 00 00     mov     dword ptr [ecx + 0xac], eax
  0041E13A:  c2 04 00              ret     4
  0041E13D:  90                    nop     
  0041E13E:  90                    nop     
  0041E13F:  90                    nop     

; Function: HUD_sub_0041E140
; Address:  0x0041E140 - 0x0041E14C (12 bytes)
; Module:   hud.c
; Target:   Porsche.exe (MSVC 6.0 / Win32 PE)
.intel_syntax noprefix
_HUD_sub_0041E140:
  0041E140:  a1 a4 49 60 00        mov     eax, dword ptr [0x6049a4]
  0041E145:  8b 51 6c              mov     edx, dword ptr [ecx + 0x6c]
  0041E148:  2b c2                 sub     eax, edx

; Function: HUD_sub_0041E14C
; Address:  0x0041E14C - 0x0041E160 (20 bytes)
; Module:   hud.c
; Target:   Porsche.exe (MSVC 6.0 / Win32 PE)
.intel_syntax noprefix
_HUD_sub_0041E14C:
  0041E14C:  00 00                 add     byte ptr [eax], al
  0041E14E:  00 7f 0c              add     byte ptr [edi + 0xc], bh
  0041E151:  e8 0a c3 00 00        call    0x42a460
  0041E156:  85 c0                 test    eax, eax
  0041E158:  74 03                 je      0x41e15d
  0041E15A:  32 c0                 xor     al, al
  0041E15C:  c3                    ret     
  0041E15D:  b0 01                 mov     al, 1
  0041E15F:  c3                    ret     

; Function: HUD_get_dword_60a854
; Address:  0x0041E160 - 0x0041E170 (16 bytes)
; Module:   hud.c
; Target:   Porsche.exe (MSVC 6.0 / Win32 PE)
.intel_syntax noprefix
_HUD_get_dword_60a854:
  0041E160:  a1 54 a8 60 00        mov     eax, dword ptr [0x60a854]
  0041E165:  c3                    ret     
  0041E166:  90                    nop     
  0041E167:  90                    nop     
  0041E168:  90                    nop     
  0041E169:  90                    nop     
  0041E16A:  90                    nop     
  0041E16B:  90                    nop     
  0041E16C:  90                    nop     
  0041E16D:  90                    nop     
  0041E16E:  90                    nop     
  0041E16F:  90                    nop     

; Function: HUD_sub_0041E170
; Address:  0x0041E170 - 0x0041E2B0 (320 bytes)
; Module:   hud.c
; Target:   Porsche.exe (MSVC 6.0 / Win32 PE)
.intel_syntax noprefix
_HUD_sub_0041E170:
  0041E170:  8b 44 24 0c           mov     eax, dword ptr [esp + 0xc]
  0041E174:  8b 4c 24 10           mov     ecx, dword ptr [esp + 0x10]
  0041E178:  8b 54 24 08           mov     edx, dword ptr [esp + 8]
  0041E17C:  83 ec 64              sub     esp, 0x64
  0041E17F:  a3 e0 a7 60 00        mov     dword ptr [0x60a7e0], eax
  0041E184:  a1 58 a8 60 00        mov     eax, dword ptr [0x60a858]
  0041E189:  53                    push    ebx
  0041E18A:  33 db                 xor     ebx, ebx
  0041E18C:  3b c3                 cmp     eax, ebx
  0041E18E:  89 0d fc a6 60 00     mov     dword ptr [0x60a6fc], ecx
  0041E194:  89 15 38 a8 60 00     mov     dword ptr [0x60a838], edx
  0041E19A:  0f 85 ee 00 00 00     jne     0x41e28e
  0041E1A0:  8b 44 24 6c           mov     eax, dword ptr [esp + 0x6c]
  0041E1A4:  50                    push    eax
  0041E1A5:  68 84 ab 5c 00        push    0x5cab84
  0041E1AA:  68 70 a7 60 00        push    0x60a770
  0041E1AF:  e8 1b 13 18 00        call    0x59f4cf
  0041E1B4:  8b 0d f0 91 65 00     mov     ecx, dword ptr [0x6591f0]
  0041E1BA:  8d 54 24 10           lea     edx, [esp + 0x10]
  0041E1BE:  51                    push    ecx
  0041E1BF:  68 78 ab 5c 00        push    0x5cab78
  0041E1C4:  52                    push    edx
  0041E1C5:  89 1d 3c a8 60 00     mov     dword ptr [0x60a83c], ebx
  0041E1CB:  c6 05 50 a8 60 00 01  mov     byte ptr [0x60a850], 1
  0041E1D2:  e8 f8 12 18 00        call    0x59f4cf
  0041E1D7:  8d 44 24 1c           lea     eax, [esp + 0x1c]
  0041E1DB:  53                    push    ebx
  0041E1DC:  50                    push    eax
  0041E1DD:  e8 ee db 17 00        call    0x59bdd0
  0041E1E2:  8b 0d 7c 92 65 00     mov     ecx, dword ptr [0x65927c]
  0041E1E8:  83 c4 20              add     esp, 0x20
  0041E1EB:  a3 54 a8 60 00        mov     dword ptr [0x60a854], eax
  0041E1F0:  e8 7b 86 09 00        call    0x4b6870
  0041E1F5:  8b 0d 54 a8 60 00     mov     ecx, dword ptr [0x60a854]
  0041E1FB:  50                    push    eax
  0041E1FC:  53                    push    ebx
  0041E1FD:  51                    push    ecx
  0041E1FE:  e8 3d 71 11 00        call    0x535340
  0041E203:  6a 0c                 push    0xc
  0041E205:  e8 86 f2 17 00        call    0x59d490
  0041E20A:  83 c4 10              add     esp, 0x10
  0041E20D:  3b c3                 cmp     eax, ebx
  0041E20F:  74 0f                 je      0x41e220
  0041E211:  89 18                 mov     dword ptr [eax], ebx
  0041E213:  89 58 04              mov     dword ptr [eax + 4], ebx
  0041E216:  89 58 08              mov     dword ptr [eax + 8], ebx
  0041E219:  a3 f8 a6 60 00        mov     dword ptr [0x60a6f8], eax
  0041E21E:  eb 06                 jmp     0x41e226
  0041E220:  89 1d f8 a6 60 00     mov     dword ptr [0x60a6f8], ebx
  0041E226:  6a 0c                 push    0xc
  0041E228:  e8 63 f2 17 00        call    0x59d490
  0041E22D:  83 c4 04              add     esp, 4
  0041E230:  3b c3                 cmp     eax, ebx
  0041E232:  74 0f                 je      0x41e243
  0041E234:  89 18                 mov     dword ptr [eax], ebx
  0041E236:  89 58 04              mov     dword ptr [eax + 4], ebx
  0041E239:  89 58 08              mov     dword ptr [eax + 8], ebx
  0041E23C:  a3 e4 a7 60 00        mov     dword ptr [0x60a7e4], eax
  0041E241:  eb 06                 jmp     0x41e249
  0041E243:  89 1d e4 a7 60 00     mov     dword ptr [0x60a7e4], ebx
  0041E249:  e8 52 15 00 00        call    0x41f7a0
  0041E24E:  84 c0                 test    al, al
  0041E250:  75 30                 jne     0x41e282
  0041E252:  e8 99 09 00 00        call    0x41ebf0
  0041E257:  8b 15 48 a8 60 00     mov     edx, dword ptr [0x60a848]
  0041E25D:  52                    push    edx
  0041E25E:  e8 6d ef 17 00        call    0x59d1d0
  0041E263:  a1 44 a8 60 00        mov     eax, dword ptr [0x60a844]
  0041E268:  89 1d 48 a8 60 00     mov     dword ptr [0x60a848], ebx
  0041E26E:  50                    push    eax
  0041E26F:  e8 5c ef 17 00        call    0x59d1d0
  0041E274:  83 c4 08              add     esp, 8
  0041E277:  89 1d 44 a8 60 00     mov     dword ptr [0x60a844], ebx
  0041E27D:  e8 1e 15 00 00        call    0x41f7a0
  0041E282:  8a 0d 79 76 61 00     mov     cl, byte ptr [0x617679]
  0041E288:  88 0d 00 a7 60 00     mov     byte ptr [0x60a700], cl
  0041E28E:  a1 58 a8 60 00        mov     eax, dword ptr [0x60a858]
  0041E293:  89 1d 04 a7 60 00     mov     dword ptr [0x60a704], ebx
  0041E299:  40                    inc     eax
  0041E29A:  88 1d 01 a7 60 00     mov     byte ptr [0x60a701], bl
  0041E2A0:  a3 58 a8 60 00        mov     dword ptr [0x60a858], eax
  0041E2A5:  5b                    pop     ebx
  0041E2A6:  83 c4 64              add     esp, 0x64
  0041E2A9:  c3                    ret     
  0041E2AA:  90                    nop     
  0041E2AB:  90                    nop     
  0041E2AC:  90                    nop     
  0041E2AD:  90                    nop     
  0041E2AE:  90                    nop     
  0041E2AF:  90                    nop     

; Function: HUD_sub_0041E2B0
; Address:  0x0041E2B0 - 0x0041E2C0 (16 bytes)
; Module:   hud.c
; Target:   Porsche.exe (MSVC 6.0 / Win32 PE)
.intel_syntax noprefix
_HUD_sub_0041E2B0:
  0041E2B0:  a1 98 5c 65 00        mov     eax, dword ptr [0x655c98]
  0041E2B5:  a3 3c a8 60 00        mov     dword ptr [0x60a83c], eax
  0041E2BA:  e9 31 09 00 00        jmp     0x41ebf0
  0041E2BF:  90                    nop     

; Function: HUD_sub_0041E2C0
; Address:  0x0041E2C0 - 0x0041E3EA (298 bytes)
; Module:   hud.c
; Target:   Porsche.exe (MSVC 6.0 / Win32 PE)
.intel_syntax noprefix
_HUD_sub_0041E2C0:
  0041E2C0:  51                    push    ecx
  0041E2C1:  a1 58 a8 60 00        mov     eax, dword ptr [0x60a858]
  0041E2C6:  53                    push    ebx
  0041E2C7:  55                    push    ebp
  0041E2C8:  48                    dec     eax
  0041E2C9:  56                    push    esi
  0041E2CA:  57                    push    edi
  0041E2CB:  a3 58 a8 60 00        mov     dword ptr [0x60a858], eax
  0041E2D0:  0f 85 98 01 00 00     jne     0x41e46e
  0041E2D6:  a1 54 a8 60 00        mov     eax, dword ptr [0x60a854]
  0041E2DB:  50                    push    eax
  0041E2DC:  e8 6f 22 11 00        call    0x530550
  0041E2E1:  8b 0d 48 a8 60 00     mov     ecx, dword ptr [0x60a848]
  0041E2E7:  33 ed                 xor     ebp, ebp
  0041E2E9:  51                    push    ecx
  0041E2EA:  89 2d 54 a8 60 00     mov     dword ptr [0x60a854], ebp
  0041E2F0:  e8 db ee 17 00        call    0x59d1d0
  0041E2F5:  8b 15 44 a8 60 00     mov     edx, dword ptr [0x60a844]
  0041E2FB:  89 2d 48 a8 60 00     mov     dword ptr [0x60a848], ebp
  0041E301:  52                    push    edx
  0041E302:  e8 c9 ee 17 00        call    0x59d1d0
  0041E307:  a1 f8 a6 60 00        mov     eax, dword ptr [0x60a6f8]
  0041E30C:  83 c4 0c              add     esp, 0xc
  0041E30F:  3b c5                 cmp     eax, ebp
  0041E311:  89 2d 44 a8 60 00     mov     dword ptr [0x60a844], ebp
  0041E317:  0f 84 9d 00 00 00     je      0x41e3ba
  0041E31D:  8b 18                 mov     ebx, dword ptr [eax]
  0041E31F:  8b 70 04              mov     esi, dword ptr [eax + 4]
  0041E322:  8d 78 04              lea     edi, [eax + 4]
  0041E325:  8b 44 24 10           mov     eax, dword ptr [esp + 0x10]
  0041E329:  55                    push    ebp
  0041E32A:  50                    push    eax
  0041E32B:  53                    push    ebx
  0041E32C:  56                    push    esi
  0041E32D:  56                    push    esi
  0041E32E:  e8 9d 86 01 00        call    0x4369d0
  0041E333:  2b f3                 sub     esi, ebx
  0041E335:  89 44 24 24           mov     dword ptr [esp + 0x24], eax
  0041E339:  8b 07                 mov     eax, dword ptr [edi]
  0041E33B:  83 c4 14              add     esp, 0x14
  0041E33E:  c1 fe 02              sar     esi, 2
  0041E341:  c1 e6 02              shl     esi, 2
  0041E344:  2b c6                 sub     eax, esi
  0041E346:  89 07                 mov     dword ptr [edi], eax
  0041E348:  8b 3d f8 a6 60 00     mov     edi, dword ptr [0x60a6f8]
  0041E34E:  3b fd                 cmp     edi, ebp
  0041E350:  74 62                 je      0x41e3b4
  0041E352:  8b 1f                 mov     ebx, dword ptr [edi]
  0041E354:  8b 47 08              mov     eax, dword ptr [edi + 8]
  0041E357:  2b c3                 sub     eax, ebx
  0041E359:  89 5c 24 10           mov     dword ptr [esp + 0x10], ebx
  0041E35D:  c1 f8 02              sar     eax, 2
  0041E360:  74 49                 je      0x41e3ab
  0041E362:  8b 0d d0 2e 5e 00     mov     ecx, dword ptr [0x5e2ed0]
  0041E368:  8d 2c 85 00 00 00 00  lea     ebp, [eax*4]
  0041E36F:  81 fd 00 01 00 00     cmp     ebp, 0x100
  0041E375:  8d 71 28              lea     esi, [ecx + 0x28]
  0041E378:  76 0b                 jbe     0x41e385
  0041E37A:  53                    push    ebx
  0041E37B:  e8 50 ee 17 00        call    0x59d1d0
  0041E380:  83 c4 04              add     esp, 4
  0041E383:  eb 24                 jmp     0x41e3a9
  0041E385:  8b 16                 mov     edx, dword ptr [esi]
  0041E387:  52                    push    edx
  0041E388:  e8 e3 24 11 00        call    0x530870
  0041E38D:  8d 45 ff              lea     eax, [ebp - 1]
  0041E390:  c1 e8 03              shr     eax, 3
  0041E393:  8b 4c 86 0c           mov     ecx, dword ptr [esi + eax*4 + 0xc]
  0041E397:  89 4b 04              mov     dword ptr [ebx + 4], ecx
  0041E39A:  89 5c 86 0c           mov     dword ptr [esi + eax*4 + 0xc], ebx
  0041E39E:  8b 16                 mov     edx, dword ptr [esi]
  0041E3A0:  52                    push    edx
  0041E3A1:  e8 da 24 11 00        call    0x530880
  0041E3A6:  83 c4 08              add     esp, 8
  0041E3A9:  33 ed                 xor     ebp, ebp
  0041E3AB:  57                    push    edi
  0041E3AC:  e8 3f f1 17 00        call    0x59d4f0
  0041E3B1:  83 c4 04              add     esp, 4
  0041E3B4:  89 2d f8 a6 60 00     mov     dword ptr [0x60a6f8], ebp
  0041E3BA:  8b 15 e4 a7 60 00     mov     edx, dword ptr [0x60a7e4]
  0041E3C0:  3b d5                 cmp     edx, ebp
  0041E3C2:  0f 84 a6 00 00 00     je      0x41e46e
  0041E3C8:  8b 42 04              mov     eax, dword ptr [edx + 4]
  0041E3CB:  8d 7a 04              lea     edi, [edx + 4]
  0041E3CE:  8b 32                 mov     esi, dword ptr [edx]
  0041E3D0:  8b c8                 mov     ecx, eax
  0041E3D2:  2b c1                 sub     eax, ecx
  0041E3D4:  8b d6                 mov     edx, esi
  0041E3D6:  c1 f8 02              sar     eax, 2
  0041E3D9:  3b c5                 cmp     eax, ebp
  0041E3DB:  7e 0f                 jle     0x41e3ec
  0041E3DD:  8b d9                 mov     ebx, ecx
  0041E3DF:  2b de                 sub     ebx, esi
  0041E3E1:  8b 2c 13              mov     ebp, dword ptr [ebx + edx]
  0041E3E4:  89 2a                 mov     dword ptr [edx], ebp
  0041E3E6:  83 c2 04              add     edx, 4
  0041E3E9:  48                    dec     eax

; Function: HUD_sub_41e5c0
; Address:  0x0041E5C0 - 0x0041E5E0 (32 bytes)
; Module:   hud.c
; Target:   Porsche.exe (MSVC 6.0 / Win32 PE)
.intel_syntax noprefix
_HUD_sub_41e5c0:
  0041E5C0:  a1 f8 a6 60 00        mov     eax, dword ptr [0x60a6f8]
  0041E5C5:  8b 15 3c a8 60 00     mov     edx, dword ptr [0x60a83c]
  0041E5CB:  8b 08                 mov     ecx, dword ptr [eax]
  0041E5CD:  8b 04 91              mov     eax, dword ptr [ecx + edx*4]
  0041E5D0:  f7 40 14 00 00 00 ff  test    dword ptr [eax + 0x14], 0xff000000
  0041E5D7:  0f 94 c0              sete    al
  0041E5DA:  c3                    ret     
  0041E5DB:  90                    nop     
  0041E5DC:  90                    nop     
  0041E5DD:  90                    nop     
  0041E5DE:  90                    nop     
  0041E5DF:  90                    nop     

; Function: HUD_sub_41e670
; Address:  0x0041E670 - 0x0041E690 (32 bytes)
; Module:   hud.c
; Target:   Porsche.exe (MSVC 6.0 / Win32 PE)
.intel_syntax noprefix
_HUD_sub_41e670:
  0041E670:  a1 f8 a6 60 00        mov     eax, dword ptr [0x60a6f8]
  0041E675:  8b 15 3c a8 60 00     mov     edx, dword ptr [0x60a83c]
  0041E67B:  8b 08                 mov     ecx, dword ptr [eax]
  0041E67D:  8b 04 91              mov     eax, dword ptr [ecx + edx*4]
  0041E680:  8b 4c 24 04           mov     ecx, dword ptr [esp + 4]
  0041E684:  89 48 44              mov     dword ptr [eax + 0x44], ecx
  0041E687:  c3                    ret     
  0041E688:  90                    nop     
  0041E689:  90                    nop     
  0041E68A:  90                    nop     
  0041E68B:  90                    nop     
  0041E68C:  90                    nop     
  0041E68D:  90                    nop     
  0041E68E:  90                    nop     
  0041E68F:  90                    nop     

; Function: HUD_set_flag_60a850_true
; Address:  0x0041E710 - 0x0041E720 (16 bytes)
; Module:   hud.c
; Target:   Porsche.exe (MSVC 6.0 / Win32 PE)
.intel_syntax noprefix
_HUD_set_flag_60a850_true:
  0041E710:  c6 05 50 a8 60 00 01  mov     byte ptr [0x60a850], 1
  0041E717:  c3                    ret     
  0041E718:  90                    nop     
  0041E719:  90                    nop     
  0041E71A:  90                    nop     
  0041E71B:  90                    nop     
  0041E71C:  90                    nop     
  0041E71D:  90                    nop     
  0041E71E:  90                    nop     
  0041E71F:  90                    nop     

; Function: HUD_set_flag_60a850_false
; Address:  0x0041E720 - 0x0041E730 (16 bytes)
; Module:   hud.c
; Target:   Porsche.exe (MSVC 6.0 / Win32 PE)
.intel_syntax noprefix
_HUD_set_flag_60a850_false:
  0041E720:  c6 05 50 a8 60 00 00  mov     byte ptr [0x60a850], 0
  0041E727:  c3                    ret     
  0041E728:  90                    nop     
  0041E729:  90                    nop     
  0041E72A:  90                    nop     
  0041E72B:  90                    nop     
  0041E72C:  90                    nop     
  0041E72D:  90                    nop     
  0041E72E:  90                    nop     
  0041E72F:  90                    nop     

; Function: HUD_sub_41e730
; Address:  0x0041E730 - 0x0041E750 (32 bytes)
; Module:   hud.c
; Target:   Porsche.exe (MSVC 6.0 / Win32 PE)
.intel_syntax noprefix
_HUD_sub_41e730:
  0041E730:  a1 e4 a7 60 00        mov     eax, dword ptr [0x60a7e4]
  0041E735:  8b 15 3c a8 60 00     mov     edx, dword ptr [0x60a83c]
  0041E73B:  8b 08                 mov     ecx, dword ptr [eax]
  0041E73D:  8b 04 91              mov     eax, dword ptr [ecx + edx*4]
  0041E740:  c7 40 5c 01 00 00 00  mov     dword ptr [eax + 0x5c], 1
  0041E747:  c3                    ret     
  0041E748:  90                    nop     
  0041E749:  90                    nop     
  0041E74A:  90                    nop     
  0041E74B:  90                    nop     
  0041E74C:  90                    nop     
  0041E74D:  90                    nop     
  0041E74E:  90                    nop     
  0041E74F:  90                    nop     

; Function: HUD_sub_41e750
; Address:  0x0041E750 - 0x0041E770 (32 bytes)
; Module:   hud.c
; Target:   Porsche.exe (MSVC 6.0 / Win32 PE)
.intel_syntax noprefix
_HUD_sub_41e750:
  0041E750:  a1 e4 a7 60 00        mov     eax, dword ptr [0x60a7e4]
  0041E755:  8b 15 3c a8 60 00     mov     edx, dword ptr [0x60a83c]
  0041E75B:  8b 08                 mov     ecx, dword ptr [eax]
  0041E75D:  8b 04 91              mov     eax, dword ptr [ecx + edx*4]
  0041E760:  c7 40 5c 00 00 00 00  mov     dword ptr [eax + 0x5c], 0
  0041E767:  c3                    ret     
  0041E768:  90                    nop     
  0041E769:  90                    nop     
  0041E76A:  90                    nop     
  0041E76B:  90                    nop     
  0041E76C:  90                    nop     
  0041E76D:  90                    nop     
  0041E76E:  90                    nop     
  0041E76F:  90                    nop     

; Function: HUD_sub_41e7a0
; Address:  0x0041E7A0 - 0x0041E7C0 (32 bytes)
; Module:   hud.c
; Target:   Porsche.exe (MSVC 6.0 / Win32 PE)
.intel_syntax noprefix
_HUD_sub_41e7a0:
  0041E7A0:  a1 e4 a7 60 00        mov     eax, dword ptr [0x60a7e4]
  0041E7A5:  8b 15 3c a8 60 00     mov     edx, dword ptr [0x60a83c]
  0041E7AB:  8b 08                 mov     ecx, dword ptr [eax]
  0041E7AD:  8b 04 91              mov     eax, dword ptr [ecx + edx*4]
  0041E7B0:  8b 48 40              mov     ecx, dword ptr [eax + 0x40]
  0041E7B3:  85 c9                 test    ecx, ecx
  0041E7B5:  0f 95 c0              setne   al
  0041E7B8:  c3                    ret     
  0041E7B9:  90                    nop     
  0041E7BA:  90                    nop     
  0041E7BB:  90                    nop     
  0041E7BC:  90                    nop     
  0041E7BD:  90                    nop     
  0041E7BE:  90                    nop     
  0041E7BF:  90                    nop     

; Function: HUD_sub_41e7c0
; Address:  0x0041E7C0 - 0x0041E7E0 (32 bytes)
; Module:   hud.c
; Target:   Porsche.exe (MSVC 6.0 / Win32 PE)
.intel_syntax noprefix
_HUD_sub_41e7c0:
  0041E7C0:  a1 e4 a7 60 00        mov     eax, dword ptr [0x60a7e4]
  0041E7C5:  8b 15 3c a8 60 00     mov     edx, dword ptr [0x60a83c]
  0041E7CB:  8b 08                 mov     ecx, dword ptr [eax]
  0041E7CD:  8b 04 91              mov     eax, dword ptr [ecx + edx*4]
  0041E7D0:  83 78 40 03           cmp     dword ptr [eax + 0x40], 3
  0041E7D4:  0f 94 c0              sete    al
  0041E7D7:  c3                    ret     
  0041E7D8:  90                    nop     
  0041E7D9:  90                    nop     
  0041E7DA:  90                    nop     
  0041E7DB:  90                    nop     
  0041E7DC:  90                    nop     
  0041E7DD:  90                    nop     
  0041E7DE:  90                    nop     
  0041E7DF:  90                    nop     

; Function: HUD_sub_41e7e0
; Address:  0x0041E7E0 - 0x0041E800 (32 bytes)
; Module:   hud.c
; Target:   Porsche.exe (MSVC 6.0 / Win32 PE)
.intel_syntax noprefix
_HUD_sub_41e7e0:
  0041E7E0:  a1 e4 a7 60 00        mov     eax, dword ptr [0x60a7e4]
  0041E7E5:  8b 15 3c a8 60 00     mov     edx, dword ptr [0x60a83c]
  0041E7EB:  8b 08                 mov     ecx, dword ptr [eax]
  0041E7ED:  8b 04 91              mov     eax, dword ptr [ecx + edx*4]
  0041E7F0:  c7 40 40 03 00 00 00  mov     dword ptr [eax + 0x40], 3
  0041E7F7:  c3                    ret     
  0041E7F8:  90                    nop     
  0041E7F9:  90                    nop     
  0041E7FA:  90                    nop     
  0041E7FB:  90                    nop     
  0041E7FC:  90                    nop     
  0041E7FD:  90                    nop     
  0041E7FE:  90                    nop     
  0041E7FF:  90                    nop     

; Function: HUD_sub_41e800
; Address:  0x0041E800 - 0x0041E820 (32 bytes)
; Module:   hud.c
; Target:   Porsche.exe (MSVC 6.0 / Win32 PE)
.intel_syntax noprefix
_HUD_sub_41e800:
  0041E800:  a1 e4 a7 60 00        mov     eax, dword ptr [0x60a7e4]
  0041E805:  8b 15 3c a8 60 00     mov     edx, dword ptr [0x60a83c]
  0041E80B:  8b 08                 mov     ecx, dword ptr [eax]
  0041E80D:  8b 04 91              mov     eax, dword ptr [ecx + edx*4]
  0041E810:  c7 40 40 01 00 00 00  mov     dword ptr [eax + 0x40], 1
  0041E817:  c3                    ret     
  0041E818:  90                    nop     
  0041E819:  90                    nop     
  0041E81A:  90                    nop     
  0041E81B:  90                    nop     
  0041E81C:  90                    nop     
  0041E81D:  90                    nop     
  0041E81E:  90                    nop     
  0041E81F:  90                    nop     

; Function: HUD_sub_41e820
; Address:  0x0041E820 - 0x0041E840 (32 bytes)
; Module:   hud.c
; Target:   Porsche.exe (MSVC 6.0 / Win32 PE)
.intel_syntax noprefix
_HUD_sub_41e820:
  0041E820:  a1 e4 a7 60 00        mov     eax, dword ptr [0x60a7e4]
  0041E825:  8b 15 3c a8 60 00     mov     edx, dword ptr [0x60a83c]
  0041E82B:  8b 08                 mov     ecx, dword ptr [eax]
  0041E82D:  8b 04 91              mov     eax, dword ptr [ecx + edx*4]
  0041E830:  c7 40 40 02 00 00 00  mov     dword ptr [eax + 0x40], 2
  0041E837:  c3                    ret     
  0041E838:  90                    nop     
  0041E839:  90                    nop     
  0041E83A:  90                    nop     
  0041E83B:  90                    nop     
  0041E83C:  90                    nop     
  0041E83D:  90                    nop     
  0041E83E:  90                    nop     
  0041E83F:  90                    nop     

; Function: HUD_get_flag_60a850
; Address:  0x0041E840 - 0x0041E850 (16 bytes)
; Module:   hud.c
; Target:   Porsche.exe (MSVC 6.0 / Win32 PE)
.intel_syntax noprefix
_HUD_get_flag_60a850:
  0041E840:  a0 50 a8 60 00        mov     al, byte ptr [0x60a850]
  0041E845:  c3                    ret     
  0041E846:  90                    nop     
  0041E847:  90                    nop     
  0041E848:  90                    nop     
  0041E849:  90                    nop     
  0041E84A:  90                    nop     
  0041E84B:  90                    nop     
  0041E84C:  90                    nop     
  0041E84D:  90                    nop     
  0041E84E:  90                    nop     
  0041E84F:  90                    nop     

; Function: HUD_sub_41e8b0
; Address:  0x0041E8B0 - 0x0041E8D0 (32 bytes)
; Module:   hud.c
; Target:   Porsche.exe (MSVC 6.0 / Win32 PE)
.intel_syntax noprefix
_HUD_sub_41e8b0:
  0041E8B0:  a1 e4 a7 60 00        mov     eax, dword ptr [0x60a7e4]
  0041E8B5:  8b 15 3c a8 60 00     mov     edx, dword ptr [0x60a83c]
  0041E8BB:  8b 08                 mov     ecx, dword ptr [eax]
  0041E8BD:  8b 04 91              mov     eax, dword ptr [ecx + edx*4]
  0041E8C0:  33 c9                 xor     ecx, ecx
  0041E8C2:  83 78 3c 01           cmp     dword ptr [eax + 0x3c], 1
  0041E8C6:  0f 94 c1              sete    cl
  0041E8C9:  8a c1                 mov     al, cl
  0041E8CB:  c3                    ret     
  0041E8CC:  90                    nop     
  0041E8CD:  90                    nop     
  0041E8CE:  90                    nop     
  0041E8CF:  90                    nop     

; Function: HUD_sub_41e900
; Address:  0x0041E900 - 0x0041E920 (32 bytes)
; Module:   hud.c
; Target:   Porsche.exe (MSVC 6.0 / Win32 PE)
.intel_syntax noprefix
_HUD_sub_41e900:
  0041E900:  a1 e4 a7 60 00        mov     eax, dword ptr [0x60a7e4]
  0041E905:  8b 15 3c a8 60 00     mov     edx, dword ptr [0x60a83c]
  0041E90B:  8b 08                 mov     ecx, dword ptr [eax]
  0041E90D:  8b 04 91              mov     eax, dword ptr [ecx + edx*4]
  0041E910:  33 c9                 xor     ecx, ecx
  0041E912:  83 78 64 01           cmp     dword ptr [eax + 0x64], 1
  0041E916:  0f 94 c1              sete    cl
  0041E919:  8a c1                 mov     al, cl
  0041E91B:  c3                    ret     
  0041E91C:  90                    nop     
  0041E91D:  90                    nop     
  0041E91E:  90                    nop     
  0041E91F:  90                    nop     

; Function: HUD_sub_41e920
; Address:  0x0041E920 - 0x0041E940 (32 bytes)
; Module:   hud.c
; Target:   Porsche.exe (MSVC 6.0 / Win32 PE)
.intel_syntax noprefix
_HUD_sub_41e920:
  0041E920:  a1 e4 a7 60 00        mov     eax, dword ptr [0x60a7e4]
  0041E925:  8b 15 3c a8 60 00     mov     edx, dword ptr [0x60a83c]
  0041E92B:  8b 08                 mov     ecx, dword ptr [eax]
  0041E92D:  8b 04 91              mov     eax, dword ptr [ecx + edx*4]
  0041E930:  33 c9                 xor     ecx, ecx
  0041E932:  83 78 30 01           cmp     dword ptr [eax + 0x30], 1
  0041E936:  0f 94 c1              sete    cl
  0041E939:  8a c1                 mov     al, cl
  0041E93B:  c3                    ret     
  0041E93C:  90                    nop     
  0041E93D:  90                    nop     
  0041E93E:  90                    nop     
  0041E93F:  90                    nop     

; Function: HUD_sub_41e940
; Address:  0x0041E940 - 0x0041E960 (32 bytes)
; Module:   hud.c
; Target:   Porsche.exe (MSVC 6.0 / Win32 PE)
.intel_syntax noprefix
_HUD_sub_41e940:
  0041E940:  a1 e4 a7 60 00        mov     eax, dword ptr [0x60a7e4]
  0041E945:  8b 15 3c a8 60 00     mov     edx, dword ptr [0x60a83c]
  0041E94B:  8b 08                 mov     ecx, dword ptr [eax]
  0041E94D:  8b 04 91              mov     eax, dword ptr [ecx + edx*4]
  0041E950:  33 c9                 xor     ecx, ecx
  0041E952:  83 78 30 02           cmp     dword ptr [eax + 0x30], 2
  0041E956:  0f 94 c1              sete    cl
  0041E959:  8a c1                 mov     al, cl
  0041E95B:  c3                    ret     
  0041E95C:  90                    nop     
  0041E95D:  90                    nop     
  0041E95E:  90                    nop     
  0041E95F:  90                    nop     

; Function: HUD_sub_41e960
; Address:  0x0041E960 - 0x0041E980 (32 bytes)
; Module:   hud.c
; Target:   Porsche.exe (MSVC 6.0 / Win32 PE)
.intel_syntax noprefix
_HUD_sub_41e960:
  0041E960:  a1 e4 a7 60 00        mov     eax, dword ptr [0x60a7e4]
  0041E965:  8b 15 3c a8 60 00     mov     edx, dword ptr [0x60a83c]
  0041E96B:  8b 08                 mov     ecx, dword ptr [eax]
  0041E96D:  8b 04 91              mov     eax, dword ptr [ecx + edx*4]
  0041E970:  33 c9                 xor     ecx, ecx
  0041E972:  83 78 38 02           cmp     dword ptr [eax + 0x38], 2
  0041E976:  0f 94 c1              sete    cl
  0041E979:  8a c1                 mov     al, cl
  0041E97B:  c3                    ret     
  0041E97C:  90                    nop     
  0041E97D:  90                    nop     
  0041E97E:  90                    nop     
  0041E97F:  90                    nop     

; Function: HUD_sub_41e980
; Address:  0x0041E980 - 0x0041E9A0 (32 bytes)
; Module:   hud.c
; Target:   Porsche.exe (MSVC 6.0 / Win32 PE)
.intel_syntax noprefix
_HUD_sub_41e980:
  0041E980:  a1 e4 a7 60 00        mov     eax, dword ptr [0x60a7e4]
  0041E985:  8b 15 3c a8 60 00     mov     edx, dword ptr [0x60a83c]
  0041E98B:  8b 08                 mov     ecx, dword ptr [eax]
  0041E98D:  8b 04 91              mov     eax, dword ptr [ecx + edx*4]
  0041E990:  33 c9                 xor     ecx, ecx
  0041E992:  83 78 38 01           cmp     dword ptr [eax + 0x38], 1
  0041E996:  0f 94 c1              sete    cl
  0041E999:  8a c1                 mov     al, cl
  0041E99B:  c3                    ret     
  0041E99C:  90                    nop     
  0041E99D:  90                    nop     
  0041E99E:  90                    nop     
  0041E99F:  90                    nop     

; Function: HUD_sub_41e9a0
; Address:  0x0041E9A0 - 0x0041E9C0 (32 bytes)
; Module:   hud.c
; Target:   Porsche.exe (MSVC 6.0 / Win32 PE)
.intel_syntax noprefix
_HUD_sub_41e9a0:
  0041E9A0:  a1 e4 a7 60 00        mov     eax, dword ptr [0x60a7e4]
  0041E9A5:  8b 15 3c a8 60 00     mov     edx, dword ptr [0x60a83c]
  0041E9AB:  8b 08                 mov     ecx, dword ptr [eax]
  0041E9AD:  8b 04 91              mov     eax, dword ptr [ecx + edx*4]
  0041E9B0:  8b 48 5c              mov     ecx, dword ptr [eax + 0x5c]
  0041E9B3:  85 c9                 test    ecx, ecx
  0041E9B5:  0f 95 c0              setne   al
  0041E9B8:  c3                    ret     
  0041E9B9:  90                    nop     
  0041E9BA:  90                    nop     
  0041E9BB:  90                    nop     
  0041E9BC:  90                    nop     
  0041E9BD:  90                    nop     
  0041E9BE:  90                    nop     
  0041E9BF:  90                    nop     

; Function: HUD_get_float_5b0444
; Address:  0x0041EA40 - 0x0041EA50 (16 bytes)
; Module:   hud.c
; Target:   Porsche.exe (MSVC 6.0 / Win32 PE)
.intel_syntax noprefix
_HUD_get_float_5b0444:
  0041EA40:  d9 05 44 04 5b 00     fld     dword ptr [0x5b0444]
  0041EA46:  c3                    ret     
  0041EA47:  90                    nop     
  0041EA48:  90                    nop     
  0041EA49:  90                    nop     
  0041EA4A:  90                    nop     
  0041EA4B:  90                    nop     
  0041EA4C:  90                    nop     
  0041EA4D:  90                    nop     
  0041EA4E:  90                    nop     
  0041EA4F:  90                    nop     

; Function: HUD_sub_0041EA50
; Address:  0x0041EA50 - 0x0041EBF0 (416 bytes)
; Module:   hud.c
; Target:   Porsche.exe (MSVC 6.0 / Win32 PE)
.intel_syntax noprefix
_HUD_sub_0041EA50:
  0041EA50:  e8 7b 14 00 00        call    0x41fed0
  0041EA55:  a1 40 92 65 00        mov     eax, dword ptr [0x659240]
  0041EA5A:  68 a0 ab 5c 00        push    0x5caba0
  0041EA5F:  68 70 a7 60 00        push    0x60a770
  0041EA64:  50                    push    eax
  0041EA65:  68 98 ab 5c 00        push    0x5cab98
  0041EA6A:  68 90 a7 60 00        push    0x60a790
  0041EA6F:  e8 5b 0a 18 00        call    0x59f4cf
  0041EA74:  68 90 a7 60 00        push    0x60a790
  0041EA79:  e8 a2 d6 17 00        call    0x59c120
  0041EA7E:  83 c4 18              add     esp, 0x18
  0041EA81:  85 c0                 test    eax, eax
  0041EA83:  75 1e                 jne     0x41eaa3
  0041EA85:  8b 0d 40 92 65 00     mov     ecx, dword ptr [0x659240]
  0041EA8B:  68 88 ab 5c 00        push    0x5cab88
  0041EA90:  51                    push    ecx
  0041EA91:  68 88 a5 5c 00        push    0x5ca588
  0041EA96:  68 90 a7 60 00        push    0x60a790
  0041EA9B:  e8 2f 0a 18 00        call    0x59f4cf
  0041EAA0:  83 c4 10              add     esp, 0x10
  0041EAA3:  68 80 00 00 00        push    0x80
  0041EAA8:  68 90 a7 60 00        push    0x60a790
  0041EAAD:  e8 ee db 17 00        call    0x59c6a0
  0041EAB2:  8b 15 40 92 65 00     mov     edx, dword ptr [0x659240]
  0041EAB8:  68 a0 ab 5c 00        push    0x5caba0
  0041EABD:  68 70 a7 60 00        push    0x60a770
  0041EAC2:  52                    push    edx
  0041EAC3:  68 98 ab 5c 00        push    0x5cab98
  0041EAC8:  68 90 a7 60 00        push    0x60a790
  0041EACD:  e8 fd 09 18 00        call    0x59f4cf
  0041EAD2:  68 90 a7 60 00        push    0x60a790
  0041EAD7:  e8 44 d6 17 00        call    0x59c120
  0041EADC:  83 c4 20              add     esp, 0x20
  0041EADF:  85 c0                 test    eax, eax
  0041EAE1:  75 1d                 jne     0x41eb00
  0041EAE3:  a1 40 92 65 00        mov     eax, dword ptr [0x659240]
  0041EAE8:  68 88 ab 5c 00        push    0x5cab88
  0041EAED:  50                    push    eax
  0041EAEE:  68 88 a5 5c 00        push    0x5ca588
  0041EAF3:  68 90 a7 60 00        push    0x60a790
  0041EAF8:  e8 d2 09 18 00        call    0x59f4cf
  0041EAFD:  83 c4 10              add     esp, 0x10
  0041EB00:  8b 0d 4c a8 60 00     mov     ecx, dword ptr [0x60a84c]
  0041EB06:  8b 15 44 a8 60 00     mov     edx, dword ptr [0x60a844]
  0041EB0C:  51                    push    ecx
  0041EB0D:  52                    push    edx
  0041EB0E:  68 90 a7 60 00        push    0x60a790
  0041EB13:  e8 08 db 17 00        call    0x59c620
  0041EB18:  a1 40 92 65 00        mov     eax, dword ptr [0x659240]
  0041EB1D:  68 b8 ab 5c 00        push    0x5cabb8
  0041EB22:  68 70 a7 60 00        push    0x60a770
  0041EB27:  50                    push    eax
  0041EB28:  68 98 ab 5c 00        push    0x5cab98
  0041EB2D:  68 e8 a7 60 00        push    0x60a7e8
  0041EB32:  e8 98 09 18 00        call    0x59f4cf
  0041EB37:  68 e8 a7 60 00        push    0x60a7e8
  0041EB3C:  e8 df d5 17 00        call    0x59c120
  0041EB41:  83 c4 24              add     esp, 0x24
  0041EB44:  85 c0                 test    eax, eax
  0041EB46:  75 1e                 jne     0x41eb66
  0041EB48:  8b 0d 40 92 65 00     mov     ecx, dword ptr [0x659240]
  0041EB4E:  68 a8 ab 5c 00        push    0x5caba8
  0041EB53:  51                    push    ecx
  0041EB54:  68 88 a5 5c 00        push    0x5ca588
  0041EB59:  68 e8 a7 60 00        push    0x60a7e8
  0041EB5E:  e8 6c 09 18 00        call    0x59f4cf
  0041EB63:  83 c4 10              add     esp, 0x10
  0041EB66:  68 80 00 00 00        push    0x80
  0041EB6B:  68 e8 a7 60 00        push    0x60a7e8
  0041EB70:  e8 2b db 17 00        call    0x59c6a0
  0041EB75:  8b 15 40 92 65 00     mov     edx, dword ptr [0x659240]
  0041EB7B:  68 b8 ab 5c 00        push    0x5cabb8
  0041EB80:  68 70 a7 60 00        push    0x60a770
  0041EB85:  52                    push    edx
  0041EB86:  68 98 ab 5c 00        push    0x5cab98
  0041EB8B:  68 e8 a7 60 00        push    0x60a7e8
  0041EB90:  e8 3a 09 18 00        call    0x59f4cf
  0041EB95:  68 e8 a7 60 00        push    0x60a7e8
  0041EB9A:  e8 81 d5 17 00        call    0x59c120
  0041EB9F:  83 c4 20              add     esp, 0x20
  0041EBA2:  85 c0                 test    eax, eax
  0041EBA4:  75 1d                 jne     0x41ebc3
  0041EBA6:  a1 40 92 65 00        mov     eax, dword ptr [0x659240]
  0041EBAB:  68 a8 ab 5c 00        push    0x5caba8
  0041EBB0:  50                    push    eax
  0041EBB1:  68 88 a5 5c 00        push    0x5ca588
  0041EBB6:  68 e8 a7 60 00        push    0x60a7e8
  0041EBBB:  e8 0f 09 18 00        call    0x59f4cf
  0041EBC0:  83 c4 10              add     esp, 0x10
  0041EBC3:  a1 40 a8 60 00        mov     eax, dword ptr [0x60a840]
  0041EBC8:  8d 0c 40              lea     ecx, [eax + eax*2]
  0041EBCB:  8d 14 88              lea     edx, [eax + ecx*4]
  0041EBCE:  a1 48 a8 60 00        mov     eax, dword ptr [0x60a848]
  0041EBD3:  c1 e2 03              shl     edx, 3
  0041EBD6:  52                    push    edx
  0041EBD7:  50                    push    eax
  0041EBD8:  68 e8 a7 60 00        push    0x60a7e8
  0041EBDD:  e8 3e da 17 00        call    0x59c620
  0041EBE2:  83 c4 0c              add     esp, 0xc
  0041EBE5:  c3                    ret     
  0041EBE6:  90                    nop     
  0041EBE7:  90                    nop     
  0041EBE8:  90                    nop     
  0041EBE9:  90                    nop     
  0041EBEA:  90                    nop     
  0041EBEB:  90                    nop     
  0041EBEC:  90                    nop     
  0041EBED:  90                    nop     
  0041EBEE:  90                    nop     
  0041EBEF:  90                    nop     

; Function: HUD_sub_0041EBF0
; Address:  0x0041EBF0 - 0x0041EF0C (796 bytes)
; Module:   hud.c
; Target:   Porsche.exe (MSVC 6.0 / Win32 PE)
.intel_syntax noprefix
_HUD_sub_0041EBF0:
  0041EBF0:  a1 40 92 65 00        mov     eax, dword ptr [0x659240]
  0041EBF5:  83 ec 10              sub     esp, 0x10
  0041EBF8:  68 a0 ab 5c 00        push    0x5caba0
  0041EBFD:  68 70 a7 60 00        push    0x60a770
  0041EC02:  50                    push    eax
  0041EC03:  68 98 ab 5c 00        push    0x5cab98
  0041EC08:  68 90 a7 60 00        push    0x60a790
  0041EC0D:  e8 bd 08 18 00        call    0x59f4cf
  0041EC12:  68 90 a7 60 00        push    0x60a790
  0041EC17:  e8 04 d5 17 00        call    0x59c120
  0041EC1C:  83 c4 18              add     esp, 0x18
  0041EC1F:  85 c0                 test    eax, eax
  0041EC21:  75 1e                 jne     0x41ec41
  0041EC23:  8b 0d 40 92 65 00     mov     ecx, dword ptr [0x659240]
  0041EC29:  68 88 ab 5c 00        push    0x5cab88
  0041EC2E:  51                    push    ecx
  0041EC2F:  68 88 a5 5c 00        push    0x5ca588
  0041EC34:  68 90 a7 60 00        push    0x60a790
  0041EC39:  e8 91 08 18 00        call    0x59f4cf
  0041EC3E:  83 c4 10              add     esp, 0x10
  0041EC41:  53                    push    ebx
  0041EC42:  55                    push    ebp
  0041EC43:  56                    push    esi
  0041EC44:  57                    push    edi
  0041EC45:  68 90 a7 60 00        push    0x60a790
  0041EC4A:  e8 a1 d5 17 00        call    0x59c1f0
  0041EC4F:  8b c8                 mov     ecx, eax
  0041EC51:  b8 89 88 88 88        mov     eax, 0x88888889
  0041EC56:  f7 e1                 mul     ecx
  0041EC58:  8b ea                 mov     ebp, edx
  0041EC5A:  83 c4 04              add     esp, 4
  0041EC5D:  c1 ed 08              shr     ebp, 8
  0041EC60:  8d b1 e0 01 00 00     lea     esi, [ecx + 0x1e0]
  0041EC66:  85 c9                 test    ecx, ecx
  0041EC68:  89 74 24 1c           mov     dword ptr [esp + 0x1c], esi
  0041EC6C:  0f 8e b8 00 00 00     jle     0x41ed2a
  0041EC72:  68 c0 ab 5c 00        push    0x5cabc0
  0041EC77:  6a 00                 push    0
  0041EC79:  56                    push    esi
  0041EC7A:  e8 31 e5 17 00        call    0x59d1b0
  0041EC7F:  8b 15 40 92 65 00     mov     edx, dword ptr [0x659240]
  0041EC85:  68 a0 ab 5c 00        push    0x5caba0
  0041EC8A:  68 70 a7 60 00        push    0x60a770
  0041EC8F:  52                    push    edx
  0041EC90:  8b f8                 mov     edi, eax
  0041EC92:  68 98 ab 5c 00        push    0x5cab98
  0041EC97:  68 90 a7 60 00        push    0x60a790
  0041EC9C:  89 7c 24 30           mov     dword ptr [esp + 0x30], edi
  0041ECA0:  e8 2a 08 18 00        call    0x59f4cf
  0041ECA5:  68 90 a7 60 00        push    0x60a790
  0041ECAA:  e8 71 d4 17 00        call    0x59c120
  0041ECAF:  83 c4 24              add     esp, 0x24
  0041ECB2:  85 c0                 test    eax, eax
  0041ECB4:  75 1d                 jne     0x41ecd3
  0041ECB6:  a1 40 92 65 00        mov     eax, dword ptr [0x659240]
  0041ECBB:  68 88 ab 5c 00        push    0x5cab88
  0041ECC0:  50                    push    eax
  0041ECC1:  68 88 a5 5c 00        push    0x5ca588
  0041ECC6:  68 90 a7 60 00        push    0x60a790
  0041ECCB:  e8 ff 07 18 00        call    0x59f4cf
  0041ECD0:  83 c4 10              add     esp, 0x10
  0041ECD3:  56                    push    esi
  0041ECD4:  57                    push    edi
  0041ECD5:  68 90 a7 60 00        push    0x60a790
  0041ECDA:  e8 61 d3 17 00        call    0x59c040
  0041ECDF:  83 c4 0c              add     esp, 0xc
  0041ECE2:  85 c0                 test    eax, eax
  0041ECE4:  7e 3e                 jle     0x41ed24
  0041ECE6:  a1 38 a8 60 00        mov     eax, dword ptr [0x60a838]
  0041ECEB:  8d 5c 6d 00           lea     ebx, [ebp + ebp*2]
  0041ECEF:  b9 78 00 00 00        mov     ecx, 0x78
  0041ECF4:  8d 04 40              lea     eax, [eax + eax*2]
  0041ECF7:  8d 1c 9b              lea     ebx, [ebx + ebx*4]
  0041ECFA:  c1 e3 05              shl     ebx, 5
  0041ECFD:  8d 34 80              lea     esi, [eax + eax*4]
  0041ED00:  03 df                 add     ebx, edi
  0041ED02:  c1 e6 05              shl     esi, 5
  0041ED05:  03 f7                 add     esi, edi
  0041ED07:  8b fb                 mov     edi, ebx
  0041ED09:  f3 a5                 rep movsd dword ptr es:[edi], dword ptr [esi]
  0041ED0B:  8b 0d 38 a8 60 00     mov     ecx, dword ptr [0x60a838]
  0041ED11:  8b 14 8d 38 ab 5c 00  mov     edx, dword ptr [ecx*4 + 0x5cab38]
  0041ED18:  52                    push    edx
  0041ED19:  53                    push    ebx
  0041ED1A:  e8 b0 07 18 00        call    0x59f4cf
  0041ED1F:  83 c4 08              add     esp, 8
  0041ED22:  eb 0a                 jmp     0x41ed2e
  0041ED24:  8b 5c 24 18           mov     ebx, dword ptr [esp + 0x18]
  0041ED28:  eb 08                 jmp     0x41ed32
  0041ED2A:  8b 5c 24 18           mov     ebx, dword ptr [esp + 0x18]
  0041ED2E:  8b 7c 24 10           mov     edi, dword ptr [esp + 0x10]
  0041ED32:  a1 40 92 65 00        mov     eax, dword ptr [0x659240]
  0041ED37:  68 b8 ab 5c 00        push    0x5cabb8
  0041ED3C:  68 70 a7 60 00        push    0x60a770
  0041ED41:  50                    push    eax
  0041ED42:  68 98 ab 5c 00        push    0x5cab98
  0041ED47:  68 e8 a7 60 00        push    0x60a7e8
  0041ED4C:  e8 7e 07 18 00        call    0x59f4cf
  0041ED51:  68 e8 a7 60 00        push    0x60a7e8
  0041ED56:  e8 c5 d3 17 00        call    0x59c120
  0041ED5B:  83 c4 18              add     esp, 0x18
  0041ED5E:  85 c0                 test    eax, eax
  0041ED60:  75 1e                 jne     0x41ed80
  0041ED62:  8b 0d 40 92 65 00     mov     ecx, dword ptr [0x659240]
  0041ED68:  68 a8 ab 5c 00        push    0x5caba8
  0041ED6D:  51                    push    ecx
  0041ED6E:  68 88 a5 5c 00        push    0x5ca588
  0041ED73:  68 e8 a7 60 00        push    0x60a7e8
  0041ED78:  e8 52 07 18 00        call    0x59f4cf
  0041ED7D:  83 c4 10              add     esp, 0x10
  0041ED80:  68 e8 a7 60 00        push    0x60a7e8
  0041ED85:  e8 66 d4 17 00        call    0x59c1f0
  0041ED8A:  83 c4 04              add     esp, 4
  0041ED8D:  8d 48 68              lea     ecx, [eax + 0x68]
  0041ED90:  85 c0                 test    eax, eax
  0041ED92:  89 4c 24 18           mov     dword ptr [esp + 0x18], ecx
  0041ED96:  0f 8e b9 00 00 00     jle     0x41ee55
  0041ED9C:  68 c0 ab 5c 00        push    0x5cabc0
  0041EDA1:  6a 00                 push    0
  0041EDA3:  51                    push    ecx
  0041EDA4:  e8 07 e4 17 00        call    0x59d1b0
  0041EDA9:  8b 15 40 92 65 00     mov     edx, dword ptr [0x659240]
  0041EDAF:  68 b8 ab 5c 00        push    0x5cabb8
  0041EDB4:  68 70 a7 60 00        push    0x60a770
  0041EDB9:  52                    push    edx
  0041EDBA:  8b f0                 mov     esi, eax
  0041EDBC:  68 98 ab 5c 00        push    0x5cab98
  0041EDC1:  68 e8 a7 60 00        push    0x60a7e8
  0041EDC6:  89 74 24 34           mov     dword ptr [esp + 0x34], esi
  0041EDCA:  e8 00 07 18 00        call    0x59f4cf
  0041EDCF:  68 e8 a7 60 00        push    0x60a7e8
  0041EDD4:  e8 47 d3 17 00        call    0x59c120
  0041EDD9:  83 c4 24              add     esp, 0x24
  0041EDDC:  85 c0                 test    eax, eax
  0041EDDE:  75 1d                 jne     0x41edfd
  0041EDE0:  a1 40 92 65 00        mov     eax, dword ptr [0x659240]
  0041EDE5:  68 a8 ab 5c 00        push    0x5caba8
  0041EDEA:  50                    push    eax
  0041EDEB:  68 88 a5 5c 00        push    0x5ca588
  0041EDF0:  68 e8 a7 60 00        push    0x60a7e8
  0041EDF5:  e8 d5 06 18 00        call    0x59f4cf
  0041EDFA:  83 c4 10              add     esp, 0x10
  0041EDFD:  8b 4c 24 18           mov     ecx, dword ptr [esp + 0x18]
  0041EE01:  51                    push    ecx
  0041EE02:  56                    push    esi
  0041EE03:  68 e8 a7 60 00        push    0x60a7e8
  0041EE08:  e8 33 d2 17 00        call    0x59c040
  0041EE0D:  83 c4 0c              add     esp, 0xc
  0041EE10:  85 c0                 test    eax, eax
  0041EE12:  7e 3b                 jle     0x41ee4f
  0041EE14:  8b 0d 38 a8 60 00     mov     ecx, dword ptr [0x60a838]
  0041EE1A:  8d 54 6d 00           lea     edx, [ebp + ebp*2]
  0041EE1E:  8d 44 95 00           lea     eax, [ebp + edx*4]
  0041EE22:  8d 14 49              lea     edx, [ecx + ecx*2]
  0041EE25:  8d 0c 91              lea     ecx, [ecx + edx*4]
  0041EE28:  8d 04 c6              lea     eax, [esi + eax*8]
  0041EE2B:  8b f8                 mov     edi, eax
  0041EE2D:  8d 34 ce              lea     esi, [esi + ecx*8]
  0041EE30:  b9 1a 00 00 00        mov     ecx, 0x1a
  0041EE35:  f3 a5                 rep movsd dword ptr es:[edi], dword ptr [esi]
  0041EE37:  8b 15 e0 a7 60 00     mov     edx, dword ptr [0x60a7e0]
  0041EE3D:  8b 7c 24 10           mov     edi, dword ptr [esp + 0x10]
  0041EE41:  89 50 28              mov     dword ptr [eax + 0x28], edx
  0041EE44:  8b 0d fc a6 60 00     mov     ecx, dword ptr [0x60a6fc]
  0041EE4A:  89 48 2c              mov     dword ptr [eax + 0x2c], ecx
  0041EE4D:  eb 0a                 jmp     0x41ee59
  0041EE4F:  8b 44 24 18           mov     eax, dword ptr [esp + 0x18]
  0041EE53:  eb 08                 jmp     0x41ee5d
  0041EE55:  8b 44 24 18           mov     eax, dword ptr [esp + 0x18]
  0041EE59:  8b 74 24 14           mov     esi, dword ptr [esp + 0x14]
  0041EE5D:  50                    push    eax
  0041EE5E:  53                    push    ebx
  0041EE5F:  e8 8c 01 00 00        call    0x41eff0
  0041EE64:  8b 15 40 92 65 00     mov     edx, dword ptr [0x659240]
  0041EE6A:  68 a0 ab 5c 00        push    0x5caba0
  0041EE6F:  68 70 a7 60 00        push    0x60a770
  0041EE74:  52                    push    edx
  0041EE75:  68 98 ab 5c 00        push    0x5cab98
  0041EE7A:  68 90 a7 60 00        push    0x60a790
  0041EE7F:  e8 4b 06 18 00        call    0x59f4cf
  0041EE84:  68 90 a7 60 00        push    0x60a790
  0041EE89:  e8 92 d2 17 00        call    0x59c120
  0041EE8E:  83 c4 20              add     esp, 0x20
  0041EE91:  85 c0                 test    eax, eax
  0041EE93:  75 1d                 jne     0x41eeb2
  0041EE95:  a1 40 92 65 00        mov     eax, dword ptr [0x659240]
  0041EE9A:  68 88 ab 5c 00        push    0x5cab88
  0041EE9F:  50                    push    eax
  0041EEA0:  68 88 a5 5c 00        push    0x5ca588
  0041EEA5:  68 90 a7 60 00        push    0x60a790
  0041EEAA:  e8 20 06 18 00        call    0x59f4cf
  0041EEAF:  83 c4 10              add     esp, 0x10
  0041EEB2:  68 80 00 00 00        push    0x80
  0041EEB7:  68 90 a7 60 00        push    0x60a790
  0041EEBC:  e8 df d7 17 00        call    0x59c6a0
  0041EEC1:  8b 0d 40 92 65 00     mov     ecx, dword ptr [0x659240]
  0041EEC7:  68 a0 ab 5c 00        push    0x5caba0
  0041EECC:  68 70 a7 60 00        push    0x60a770
  0041EED1:  51                    push    ecx
  0041EED2:  68 98 ab 5c 00        push    0x5cab98
  0041EED7:  68 90 a7 60 00        push    0x60a790
  0041EEDC:  e8 ee 05 18 00        call    0x59f4cf
  0041EEE1:  68 90 a7 60 00        push    0x60a790
  0041EEE6:  e8 35 d2 17 00        call    0x59c120
  0041EEEB:  83 c4 20              add     esp, 0x20
  0041EEEE:  85 c0                 test    eax, eax
  0041EEF0:  75 1e                 jne     0x41ef10
  0041EEF2:  8b 15 40 92 65 00     mov     edx, dword ptr [0x659240]
  0041EEF8:  68 88 ab 5c 00        push    0x5cab88
  0041EEFD:  52                    push    edx
  0041EEFE:  68 88 a5 5c 00        push    0x5ca588
  0041EF03:  68 90 a7 60 00        push    0x60a790

; Function: HUD_sub_0041EF0C
; Address:  0x0041EF0C - 0x0041EFF0 (228 bytes)
; Module:   hud.c
; Target:   Porsche.exe (MSVC 6.0 / Win32 PE)
.intel_syntax noprefix
_HUD_sub_0041EF0C:
  0041EF0C:  00 83 c4 10 8b 44     add     byte ptr [ebx + 0x448b10c4], al
  0041EF12:  24 1c                 and     al, 0x1c
  0041EF14:  50                    push    eax
  0041EF15:  57                    push    edi
  0041EF16:  68 90 a7 60 00        push    0x60a790
  0041EF1B:  e8 00 d7 17 00        call    0x59c620
  0041EF20:  8b 0d 40 92 65 00     mov     ecx, dword ptr [0x659240]
  0041EF26:  68 b8 ab 5c 00        push    0x5cabb8
  0041EF2B:  68 70 a7 60 00        push    0x60a770
  0041EF30:  51                    push    ecx
  0041EF31:  68 98 ab 5c 00        push    0x5cab98
  0041EF36:  68 e8 a7 60 00        push    0x60a7e8
  0041EF3B:  e8 8f 05 18 00        call    0x59f4cf
  0041EF40:  68 e8 a7 60 00        push    0x60a7e8
  0041EF45:  e8 d6 d1 17 00        call    0x59c120
  0041EF4A:  83 c4 24              add     esp, 0x24
  0041EF4D:  85 c0                 test    eax, eax
  0041EF4F:  75 1e                 jne     0x41ef6f
  0041EF51:  8b 15 40 92 65 00     mov     edx, dword ptr [0x659240]
  0041EF57:  68 a8 ab 5c 00        push    0x5caba8
  0041EF5C:  52                    push    edx
  0041EF5D:  68 88 a5 5c 00        push    0x5ca588
  0041EF62:  68 e8 a7 60 00        push    0x60a7e8
  0041EF67:  e8 63 05 18 00        call    0x59f4cf
  0041EF6C:  83 c4 10              add     esp, 0x10
  0041EF6F:  68 80 00 00 00        push    0x80
  0041EF74:  68 e8 a7 60 00        push    0x60a7e8
  0041EF79:  e8 22 d7 17 00        call    0x59c6a0
  0041EF7E:  a1 40 92 65 00        mov     eax, dword ptr [0x659240]
  0041EF83:  68 b8 ab 5c 00        push    0x5cabb8
  0041EF88:  68 70 a7 60 00        push    0x60a770
  0041EF8D:  50                    push    eax
  0041EF8E:  68 98 ab 5c 00        push    0x5cab98
  0041EF93:  68 e8 a7 60 00        push    0x60a7e8
  0041EF98:  e8 32 05 18 00        call    0x59f4cf
  0041EF9D:  68 e8 a7 60 00        push    0x60a7e8
  0041EFA2:  e8 79 d1 17 00        call    0x59c120
  0041EFA7:  83 c4 20              add     esp, 0x20
  0041EFAA:  85 c0                 test    eax, eax
  0041EFAC:  75 1e                 jne     0x41efcc
  0041EFAE:  8b 0d 40 92 65 00     mov     ecx, dword ptr [0x659240]
  0041EFB4:  68 a8 ab 5c 00        push    0x5caba8
  0041EFB9:  51                    push    ecx
  0041EFBA:  68 88 a5 5c 00        push    0x5ca588
  0041EFBF:  68 e8 a7 60 00        push    0x60a7e8
  0041EFC4:  e8 06 05 18 00        call    0x59f4cf
  0041EFC9:  83 c4 10              add     esp, 0x10
  0041EFCC:  8b 54 24 18           mov     edx, dword ptr [esp + 0x18]
  0041EFD0:  52                    push    edx
  0041EFD1:  56                    push    esi
  0041EFD2:  68 e8 a7 60 00        push    0x60a7e8
  0041EFD7:  e8 44 d6 17 00        call    0x59c620
  0041EFDC:  83 c4 0c              add     esp, 0xc
  0041EFDF:  5f                    pop     edi
  0041EFE0:  5e                    pop     esi
  0041EFE1:  5d                    pop     ebp
  0041EFE2:  5b                    pop     ebx
  0041EFE3:  83 c4 10              add     esp, 0x10
  0041EFE6:  c3                    ret     
  0041EFE7:  90                    nop     
  0041EFE8:  90                    nop     
  0041EFE9:  90                    nop     
  0041EFEA:  90                    nop     
  0041EFEB:  90                    nop     
  0041EFEC:  90                    nop     
  0041EFED:  90                    nop     
  0041EFEE:  90                    nop     
  0041EFEF:  90                    nop     

; Function: HUD_sub_0041F7A0
; Address:  0x0041F7A0 - 0x0041FB40 (928 bytes)
; Module:   hud.c
; Target:   Porsche.exe (MSVC 6.0 / Win32 PE)
.intel_syntax noprefix
_HUD_sub_0041F7A0:
  0041F7A0:  51                    push    ecx
  0041F7A1:  a1 44 a8 60 00        mov     eax, dword ptr [0x60a844]
  0041F7A6:  53                    push    ebx
  0041F7A7:  33 db                 xor     ebx, ebx
  0041F7A9:  55                    push    ebp
  0041F7AA:  56                    push    esi
  0041F7AB:  3b c3                 cmp     eax, ebx
  0041F7AD:  57                    push    edi
  0041F7AE:  74 0f                 je      0x41f7bf
  0041F7B0:  50                    push    eax
  0041F7B1:  e8 1a da 17 00        call    0x59d1d0
  0041F7B6:  83 c4 04              add     esp, 4
  0041F7B9:  89 1d 44 a8 60 00     mov     dword ptr [0x60a844], ebx
  0041F7BF:  a1 48 a8 60 00        mov     eax, dword ptr [0x60a848]
  0041F7C4:  3b c3                 cmp     eax, ebx
  0041F7C6:  74 0f                 je      0x41f7d7
  0041F7C8:  50                    push    eax
  0041F7C9:  e8 02 da 17 00        call    0x59d1d0
  0041F7CE:  83 c4 04              add     esp, 4
  0041F7D1:  89 1d 48 a8 60 00     mov     dword ptr [0x60a848], ebx
  0041F7D7:  8b 3d f8 a6 60 00     mov     edi, dword ptr [0x60a6f8]
  0041F7DD:  8b 2f                 mov     ebp, dword ptr [edi]
  0041F7DF:  8b 77 04              mov     esi, dword ptr [edi + 4]
  0041F7E2:  55                    push    ebp
  0041F7E3:  56                    push    esi
  0041F7E4:  56                    push    esi
  0041F7E5:  e8 86 ed 09 00        call    0x4be570
  0041F7EA:  2b f5                 sub     esi, ebp
  0041F7EC:  89 44 24 1c           mov     dword ptr [esp + 0x1c], eax
  0041F7F0:  8b 47 04              mov     eax, dword ptr [edi + 4]
  0041F7F3:  c1 fe 02              sar     esi, 2
  0041F7F6:  c1 e6 02              shl     esi, 2
  0041F7F9:  2b c6                 sub     eax, esi
  0041F7FB:  89 47 04              mov     dword ptr [edi + 4], eax
  0041F7FE:  8b 3d e4 a7 60 00     mov     edi, dword ptr [0x60a7e4]
  0041F804:  8b 2f                 mov     ebp, dword ptr [edi]
  0041F806:  8b 77 04              mov     esi, dword ptr [edi + 4]
  0041F809:  55                    push    ebp
  0041F80A:  56                    push    esi
  0041F80B:  56                    push    esi
  0041F80C:  e8 5f ed 09 00        call    0x4be570
  0041F811:  2b f5                 sub     esi, ebp
  0041F813:  89 44 24 28           mov     dword ptr [esp + 0x28], eax
  0041F817:  8b 47 04              mov     eax, dword ptr [edi + 4]
  0041F81A:  68 a0 ab 5c 00        push    0x5caba0
  0041F81F:  c1 fe 02              sar     esi, 2
  0041F822:  c1 e6 02              shl     esi, 2
  0041F825:  2b c6                 sub     eax, esi
  0041F827:  68 70 a7 60 00        push    0x60a770
  0041F82C:  89 47 04              mov     dword ptr [edi + 4], eax
  0041F82F:  a1 40 92 65 00        mov     eax, dword ptr [0x659240]
  0041F834:  50                    push    eax
  0041F835:  68 98 ab 5c 00        push    0x5cab98
  0041F83A:  68 90 a7 60 00        push    0x60a790
  0041F83F:  e8 8b fc 17 00        call    0x59f4cf
  0041F844:  68 90 a7 60 00        push    0x60a790
  0041F849:  e8 d2 c8 17 00        call    0x59c120
  0041F84E:  83 c4 30              add     esp, 0x30
  0041F851:  85 c0                 test    eax, eax
  0041F853:  75 1e                 jne     0x41f873
  0041F855:  8b 0d 40 92 65 00     mov     ecx, dword ptr [0x659240]
  0041F85B:  68 88 ab 5c 00        push    0x5cab88
  0041F860:  51                    push    ecx
  0041F861:  68 88 a5 5c 00        push    0x5ca588
  0041F866:  68 90 a7 60 00        push    0x60a790
  0041F86B:  e8 5f fc 17 00        call    0x59f4cf
  0041F870:  83 c4 10              add     esp, 0x10
  0041F873:  68 90 a7 60 00        push    0x60a790
  0041F878:  e8 73 c9 17 00        call    0x59c1f0
  0041F87D:  68 c0 ab 5c 00        push    0x5cabc0
  0041F882:  53                    push    ebx
  0041F883:  50                    push    eax
  0041F884:  a3 4c a8 60 00        mov     dword ptr [0x60a84c], eax
  0041F889:  e8 22 d9 17 00        call    0x59d1b0
  0041F88E:  8b 15 40 92 65 00     mov     edx, dword ptr [0x659240]
  0041F894:  68 a0 ab 5c 00        push    0x5caba0
  0041F899:  68 70 a7 60 00        push    0x60a770
  0041F89E:  52                    push    edx
  0041F89F:  68 98 ab 5c 00        push    0x5cab98
  0041F8A4:  68 90 a7 60 00        push    0x60a790
  0041F8A9:  8b f0                 mov     esi, eax
  0041F8AB:  e8 1f fc 17 00        call    0x59f4cf
  0041F8B0:  68 90 a7 60 00        push    0x60a790
  0041F8B5:  e8 66 c8 17 00        call    0x59c120
  0041F8BA:  83 c4 28              add     esp, 0x28
  0041F8BD:  85 c0                 test    eax, eax
  0041F8BF:  75 1d                 jne     0x41f8de
  0041F8C1:  a1 40 92 65 00        mov     eax, dword ptr [0x659240]
  0041F8C6:  68 88 ab 5c 00        push    0x5cab88
  0041F8CB:  50                    push    eax
  0041F8CC:  68 88 a5 5c 00        push    0x5ca588
  0041F8D1:  68 90 a7 60 00        push    0x60a790
  0041F8D6:  e8 f4 fb 17 00        call    0x59f4cf
  0041F8DB:  83 c4 10              add     esp, 0x10
  0041F8DE:  8b 0d 4c a8 60 00     mov     ecx, dword ptr [0x60a84c]
  0041F8E4:  51                    push    ecx
  0041F8E5:  56                    push    esi
  0041F8E6:  68 90 a7 60 00        push    0x60a790
  0041F8EB:  e8 50 c7 17 00        call    0x59c040
  0041F8F0:  83 c4 0c              add     esp, 0xc
  0041F8F3:  bb 04 00 00 00        mov     ebx, 4
  0041F8F8:  85 c0                 test    eax, eax
  0041F8FA:  7e 64                 jle     0x41f960
  0041F8FC:  b8 89 88 88 88        mov     eax, 0x88888889
  0041F901:  33 ff                 xor     edi, edi
  0041F903:  f7 25 4c a8 60 00     mul     dword ptr [0x60a84c]
  0041F909:  c1 ea 08              shr     edx, 8
  0041F90C:  85 d2                 test    edx, edx
  0041F90E:  89 15 40 a8 60 00     mov     dword ptr [0x60a840], edx
  0041F914:  89 35 44 a8 60 00     mov     dword ptr [0x60a844], esi
  0041F91A:  7e 4d                 jle     0x41f969
  0041F91C:  33 f6                 xor     esi, esi
  0041F91E:  8b 15 44 a8 60 00     mov     edx, dword ptr [0x60a844]
  0041F924:  8b 0d f8 a6 60 00     mov     ecx, dword ptr [0x60a6f8]
  0041F92A:  03 d6                 add     edx, esi
  0041F92C:  89 54 24 10           mov     dword ptr [esp + 0x10], edx
  0041F930:  8b 41 04              mov     eax, dword ptr [ecx + 4]
  0041F933:  3b 41 08              cmp     eax, dword ptr [ecx + 8]
  0041F936:  74 0b                 je      0x41f943
  0041F938:  85 c0                 test    eax, eax
  0041F93A:  74 02                 je      0x41f93e
  0041F93C:  89 10                 mov     dword ptr [eax], edx
  0041F93E:  01 59 04              add     dword ptr [ecx + 4], ebx
  0041F941:  eb 0b                 jmp     0x41f94e
  0041F943:  8d 54 24 10           lea     edx, [esp + 0x10]
  0041F947:  52                    push    edx
  0041F948:  50                    push    eax
  0041F949:  e8 12 59 06 00        call    0x485260
  0041F94E:  a1 40 a8 60 00        mov     eax, dword ptr [0x60a840]
  0041F953:  47                    inc     edi
  0041F954:  81 c6 e0 01 00 00     add     esi, 0x1e0
  0041F95A:  3b f8                 cmp     edi, eax
  0041F95C:  7c c0                 jl      0x41f91e
  0041F95E:  eb 09                 jmp     0x41f969
  0041F960:  56                    push    esi
  0041F961:  e8 6a d8 17 00        call    0x59d1d0
  0041F966:  83 c4 04              add     esp, 4
  0041F969:  a1 40 92 65 00        mov     eax, dword ptr [0x659240]
  0041F96E:  68 b8 ab 5c 00        push    0x5cabb8
  0041F973:  68 70 a7 60 00        push    0x60a770
  0041F978:  50                    push    eax
  0041F979:  68 98 ab 5c 00        push    0x5cab98
  0041F97E:  68 e8 a7 60 00        push    0x60a7e8
  0041F983:  e8 47 fb 17 00        call    0x59f4cf
  0041F988:  68 e8 a7 60 00        push    0x60a7e8
  0041F98D:  e8 8e c7 17 00        call    0x59c120
  0041F992:  83 c4 18              add     esp, 0x18
  0041F995:  85 c0                 test    eax, eax
  0041F997:  75 1e                 jne     0x41f9b7
  0041F999:  8b 0d 40 92 65 00     mov     ecx, dword ptr [0x659240]
  0041F99F:  68 a8 ab 5c 00        push    0x5caba8
  0041F9A4:  51                    push    ecx
  0041F9A5:  68 88 a5 5c 00        push    0x5ca588
  0041F9AA:  68 e8 a7 60 00        push    0x60a7e8
  0041F9AF:  e8 1b fb 17 00        call    0x59f4cf
  0041F9B4:  83 c4 10              add     esp, 0x10
  0041F9B7:  68 e8 a7 60 00        push    0x60a7e8
  0041F9BC:  e8 2f c8 17 00        call    0x59c1f0
  0041F9C1:  8b f0                 mov     esi, eax
  0041F9C3:  68 cc ab 5c 00        push    0x5cabcc
  0041F9C8:  6a 00                 push    0
  0041F9CA:  56                    push    esi
  0041F9CB:  e8 e0 d7 17 00        call    0x59d1b0
  0041F9D0:  8b 15 40 92 65 00     mov     edx, dword ptr [0x659240]
  0041F9D6:  68 b8 ab 5c 00        push    0x5cabb8
  0041F9DB:  68 70 a7 60 00        push    0x60a770
  0041F9E0:  52                    push    edx
  0041F9E1:  68 98 ab 5c 00        push    0x5cab98
  0041F9E6:  68 e8 a7 60 00        push    0x60a7e8
  0041F9EB:  8b f8                 mov     edi, eax
  0041F9ED:  e8 dd fa 17 00        call    0x59f4cf
  0041F9F2:  68 e8 a7 60 00        push    0x60a7e8
  0041F9F7:  e8 24 c7 17 00        call    0x59c120
  0041F9FC:  83 c4 28              add     esp, 0x28
  0041F9FF:  85 c0                 test    eax, eax
  0041FA01:  75 1d                 jne     0x41fa20
  0041FA03:  a1 40 92 65 00        mov     eax, dword ptr [0x659240]
  0041FA08:  68 a8 ab 5c 00        push    0x5caba8
  0041FA0D:  50                    push    eax
  0041FA0E:  68 88 a5 5c 00        push    0x5ca588
  0041FA13:  68 e8 a7 60 00        push    0x60a7e8
  0041FA18:  e8 b2 fa 17 00        call    0x59f4cf
  0041FA1D:  83 c4 10              add     esp, 0x10
  0041FA20:  56                    push    esi
  0041FA21:  57                    push    edi
  0041FA22:  68 e8 a7 60 00        push    0x60a7e8
  0041FA27:  e8 14 c6 17 00        call    0x59c040
  0041FA2C:  83 c4 0c              add     esp, 0xc
  0041FA2F:  85 c0                 test    eax, eax
  0041FA31:  7e 57                 jle     0x41fa8a
  0041FA33:  8b 2d 40 a8 60 00     mov     ebp, dword ptr [0x60a840]
  0041FA39:  89 3d 48 a8 60 00     mov     dword ptr [0x60a848], edi
  0041FA3F:  33 ff                 xor     edi, edi
  0041FA41:  85 ed                 test    ebp, ebp
  0041FA43:  7e 54                 jle     0x41fa99
  0041FA45:  33 f6                 xor     esi, esi
  0041FA47:  8b 0d 48 a8 60 00     mov     ecx, dword ptr [0x60a848]
  0041FA4D:  8d 14 0e              lea     edx, [esi + ecx]
  0041FA50:  8b 0d e4 a7 60 00     mov     ecx, dword ptr [0x60a7e4]
  0041FA56:  89 54 24 10           mov     dword ptr [esp + 0x10], edx
  0041FA5A:  8b 41 04              mov     eax, dword ptr [ecx + 4]
  0041FA5D:  8b 69 08              mov     ebp, dword ptr [ecx + 8]
  0041FA60:  3b c5                 cmp     eax, ebp
  0041FA62:  74 0b                 je      0x41fa6f
  0041FA64:  85 c0                 test    eax, eax
  0041FA66:  74 02                 je      0x41fa6a
  0041FA68:  89 10                 mov     dword ptr [eax], edx
  0041FA6A:  01 59 04              add     dword ptr [ecx + 4], ebx
  0041FA6D:  eb 0b                 jmp     0x41fa7a
  0041FA6F:  8d 54 24 10           lea     edx, [esp + 0x10]
  0041FA73:  52                    push    edx
  0041FA74:  50                    push    eax
  0041FA75:  e8 e6 57 06 00        call    0x485260
  0041FA7A:  8b 2d 40 a8 60 00     mov     ebp, dword ptr [0x60a840]
  0041FA80:  47                    inc     edi
  0041FA81:  83 c6 68              add     esi, 0x68
  0041FA84:  3b fd                 cmp     edi, ebp
  0041FA86:  7c bf                 jl      0x41fa47
  0041FA88:  eb 0f                 jmp     0x41fa99
  0041FA8A:  57                    push    edi
  0041FA8B:  e8 40 d7 17 00        call    0x59d1d0
  0041FA90:  8b 2d 40 a8 60 00     mov     ebp, dword ptr [0x60a840]
  0041FA96:  83 c4 04              add     esp, 4
  0041FA99:  32 c0                 xor     al, al
  0041FA9B:  33 ff                 xor     edi, edi
  0041FA9D:  85 ed                 test    ebp, ebp
  0041FA9F:  0f 8e 8c 00 00 00     jle     0x41fb31
  0041FAA5:  a1 e4 a7 60 00        mov     eax, dword ptr [0x60a7e4]
  0041FAAA:  8b 08                 mov     ecx, dword ptr [eax]
  0041FAAC:  a1 f8 a6 60 00        mov     eax, dword ptr [0x60a6f8]
  0041FAB1:  89 4c 24 10           mov     dword ptr [esp + 0x10], ecx
  0041FAB5:  8b 54 24 10           mov     edx, dword ptr [esp + 0x10]
  0041FAB9:  8b 35 e0 a7 60 00     mov     esi, dword ptr [0x60a7e0]
  0041FABF:  8b 0c ba              mov     ecx, dword ptr [edx + edi*4]
  0041FAC2:  8b 51 28              mov     edx, dword ptr [ecx + 0x28]
  0041FAC5:  3b d6                 cmp     edx, esi
  0041FAC7:  75 4c                 jne     0x41fb15
  0041FAC9:  8b 49 2c              mov     ecx, dword ptr [ecx + 0x2c]
  0041FACC:  8b 15 fc a6 60 00     mov     edx, dword ptr [0x60a6fc]
  0041FAD2:  3b ca                 cmp     ecx, edx
  0041FAD4:  75 3f                 jne     0x41fb15
  0041FAD6:  8b 10                 mov     edx, dword ptr [eax]
  0041FAD8:  8b 0d 38 a8 60 00     mov     ecx, dword ptr [0x60a838]
  0041FADE:  8b 34 ba              mov     esi, dword ptr [edx + edi*4]
  0041FAE1:  8b 0c 8d 38 ab 5c 00  mov     ecx, dword ptr [ecx*4 + 0x5cab38]
  0041FAE8:  8a 19                 mov     bl, byte ptr [ecx]
  0041FAEA:  8a d3                 mov     dl, bl
  0041FAEC:  3a 1e                 cmp     bl, byte ptr [esi]
  0041FAEE:  75 1c                 jne     0x41fb0c
  0041FAF0:  84 d2                 test    dl, dl
  0041FAF2:  74 14                 je      0x41fb08
  0041FAF4:  8a 59 01              mov     bl, byte ptr [ecx + 1]
  0041FAF7:  8a d3                 mov     dl, bl
  0041FAF9:  3a 5e 01              cmp     bl, byte ptr [esi + 1]
  0041FAFC:  75 0e                 jne     0x41fb0c
  0041FAFE:  83 c1 02              add     ecx, 2
  0041FB01:  83 c6 02              add     esi, 2
  0041FB04:  84 d2                 test    dl, dl
  0041FB06:  75 e0                 jne     0x41fae8
  0041FB08:  33 c9                 xor     ecx, ecx
  0041FB0A:  eb 05                 jmp     0x41fb11
  0041FB0C:  1b c9                 sbb     ecx, ecx
  0041FB0E:  83 d9 ff              sbb     ecx, -1
  0041FB11:  85 c9                 test    ecx, ecx
  0041FB13:  74 0d                 je      0x41fb22
  0041FB15:  47                    inc     edi
  0041FB16:  3b fd                 cmp     edi, ebp
  0041FB18:  7c 9b                 jl      0x41fab5
  0041FB1A:  5f                    pop     edi
  0041FB1B:  5e                    pop     esi
  0041FB1C:  5d                    pop     ebp
  0041FB1D:  32 c0                 xor     al, al
  0041FB1F:  5b                    pop     ebx
  0041FB20:  59                    pop     ecx
  0041FB21:  c3                    ret     
  0041FB22:  b3 01                 mov     bl, 1
  0041FB24:  89 3d 3c a8 60 00     mov     dword ptr [0x60a83c], edi
  0041FB2A:  e8 11 00 00 00        call    0x41fb40
  0041FB2F:  8a c3                 mov     al, bl
  0041FB31:  5f                    pop     edi
  0041FB32:  5e                    pop     esi
  0041FB33:  5d                    pop     ebp
  0041FB34:  5b                    pop     ebx
  0041FB35:  59                    pop     ecx
  0041FB36:  c3                    ret     
  0041FB37:  90                    nop     
  0041FB38:  90                    nop     
  0041FB39:  90                    nop     
  0041FB3A:  90                    nop     
  0041FB3B:  90                    nop     
  0041FB3C:  90                    nop     
  0041FB3D:  90                    nop     
  0041FB3E:  90                    nop     
  0041FB3F:  90                    nop     

; Function: HUD_sub_420450
; Address:  0x00420450 - 0x00420470 (32 bytes)
; Module:   hud.c
; Target:   Porsche.exe (MSVC 6.0 / Win32 PE)
.intel_syntax noprefix
_HUD_sub_420450:
  00420450:  a1 f8 a6 60 00        mov     eax, dword ptr [0x60a6f8]
  00420455:  8b 15 3c a8 60 00     mov     edx, dword ptr [0x60a83c]
  0042045B:  8b 08                 mov     ecx, dword ptr [eax]
  0042045D:  8b 04 91              mov     eax, dword ptr [ecx + edx*4]
  00420460:  8b 40 30              mov     eax, dword ptr [eax + 0x30]
  00420463:  c3                    ret     
  00420464:  90                    nop     
  00420465:  90                    nop     
  00420466:  90                    nop     
  00420467:  90                    nop     
  00420468:  90                    nop     
  00420469:  90                    nop     
  0042046A:  90                    nop     
  0042046B:  90                    nop     
  0042046C:  90                    nop     
  0042046D:  90                    nop     
  0042046E:  90                    nop     
  0042046F:  90                    nop     

; Function: HUD_sub_420470
; Address:  0x00420470 - 0x00420490 (32 bytes)
; Module:   hud.c
; Target:   Porsche.exe (MSVC 6.0 / Win32 PE)
.intel_syntax noprefix
_HUD_sub_420470:
  00420470:  a1 f8 a6 60 00        mov     eax, dword ptr [0x60a6f8]
  00420475:  8b 15 3c a8 60 00     mov     edx, dword ptr [0x60a83c]
  0042047B:  8b 08                 mov     ecx, dword ptr [eax]
  0042047D:  8b 04 91              mov     eax, dword ptr [ecx + edx*4]
  00420480:  8b 80 0c 01 00 00     mov     eax, dword ptr [eax + 0x10c]
  00420486:  c3                    ret     
  00420487:  90                    nop     
  00420488:  90                    nop     
  00420489:  90                    nop     
  0042048A:  90                    nop     
  0042048B:  90                    nop     
  0042048C:  90                    nop     
  0042048D:  90                    nop     
  0042048E:  90                    nop     
  0042048F:  90                    nop     

; Function: HUD_sub_420490
; Address:  0x00420490 - 0x004204B0 (32 bytes)
; Module:   hud.c
; Target:   Porsche.exe (MSVC 6.0 / Win32 PE)
.intel_syntax noprefix
_HUD_sub_420490:
  00420490:  a1 f8 a6 60 00        mov     eax, dword ptr [0x60a6f8]
  00420495:  8b 15 3c a8 60 00     mov     edx, dword ptr [0x60a83c]
  0042049B:  8b 08                 mov     ecx, dword ptr [eax]
  0042049D:  8b 04 91              mov     eax, dword ptr [ecx + edx*4]
  004204A0:  8b 40 14              mov     eax, dword ptr [eax + 0x14]
  004204A3:  c3                    ret     
  004204A4:  90                    nop     
  004204A5:  90                    nop     
  004204A6:  90                    nop     
  004204A7:  90                    nop     
  004204A8:  90                    nop     
  004204A9:  90                    nop     
  004204AA:  90                    nop     
  004204AB:  90                    nop     
  004204AC:  90                    nop     
  004204AD:  90                    nop     
  004204AE:  90                    nop     
  004204AF:  90                    nop     

; Function: HUD_sub_4204b0
; Address:  0x004204B0 - 0x004204D0 (32 bytes)
; Module:   hud.c
; Target:   Porsche.exe (MSVC 6.0 / Win32 PE)
.intel_syntax noprefix
_HUD_sub_4204b0:
  004204B0:  a1 f8 a6 60 00        mov     eax, dword ptr [0x60a6f8]
  004204B5:  8b 15 3c a8 60 00     mov     edx, dword ptr [0x60a83c]
  004204BB:  8b 08                 mov     ecx, dword ptr [eax]
  004204BD:  8b 04 91              mov     eax, dword ptr [ecx + edx*4]
  004204C0:  8b 40 18              mov     eax, dword ptr [eax + 0x18]
  004204C3:  c3                    ret     
  004204C4:  90                    nop     
  004204C5:  90                    nop     
  004204C6:  90                    nop     
  004204C7:  90                    nop     
  004204C8:  90                    nop     
  004204C9:  90                    nop     
  004204CA:  90                    nop     
  004204CB:  90                    nop     
  004204CC:  90                    nop     
  004204CD:  90                    nop     
  004204CE:  90                    nop     
  004204CF:  90                    nop     

; Function: HUD_sub_4204d0
; Address:  0x004204D0 - 0x004204F0 (32 bytes)
; Module:   hud.c
; Target:   Porsche.exe (MSVC 6.0 / Win32 PE)
.intel_syntax noprefix
_HUD_sub_4204d0:
  004204D0:  a1 f8 a6 60 00        mov     eax, dword ptr [0x60a6f8]
  004204D5:  8b 15 3c a8 60 00     mov     edx, dword ptr [0x60a83c]
  004204DB:  8b 08                 mov     ecx, dword ptr [eax]
  004204DD:  8b 04 91              mov     eax, dword ptr [ecx + edx*4]
  004204E0:  8b 40 1c              mov     eax, dword ptr [eax + 0x1c]
  004204E3:  c3                    ret     
  004204E4:  90                    nop     
  004204E5:  90                    nop     
  004204E6:  90                    nop     
  004204E7:  90                    nop     
  004204E8:  90                    nop     
  004204E9:  90                    nop     
  004204EA:  90                    nop     
  004204EB:  90                    nop     
  004204EC:  90                    nop     
  004204ED:  90                    nop     
  004204EE:  90                    nop     
  004204EF:  90                    nop     

; Function: HUD_sub_420520
; Address:  0x00420520 - 0x00420540 (32 bytes)
; Module:   hud.c
; Target:   Porsche.exe (MSVC 6.0 / Win32 PE)
.intel_syntax noprefix
_HUD_sub_420520:
  00420520:  a1 f8 a6 60 00        mov     eax, dword ptr [0x60a6f8]
  00420525:  8b 15 3c a8 60 00     mov     edx, dword ptr [0x60a83c]
  0042052B:  8b 08                 mov     ecx, dword ptr [eax]
  0042052D:  8b 04 91              mov     eax, dword ptr [ecx + edx*4]
  00420530:  8b 40 28              mov     eax, dword ptr [eax + 0x28]
  00420533:  c3                    ret     
  00420534:  90                    nop     
  00420535:  90                    nop     
  00420536:  90                    nop     
  00420537:  90                    nop     
  00420538:  90                    nop     
  00420539:  90                    nop     
  0042053A:  90                    nop     
  0042053B:  90                    nop     
  0042053C:  90                    nop     
  0042053D:  90                    nop     
  0042053E:  90                    nop     
  0042053F:  90                    nop     

; Function: HUD_sub_420540
; Address:  0x00420540 - 0x00420560 (32 bytes)
; Module:   hud.c
; Target:   Porsche.exe (MSVC 6.0 / Win32 PE)
.intel_syntax noprefix
_HUD_sub_420540:
  00420540:  a1 f8 a6 60 00        mov     eax, dword ptr [0x60a6f8]
  00420545:  8b 15 3c a8 60 00     mov     edx, dword ptr [0x60a83c]
  0042054B:  8b 08                 mov     ecx, dword ptr [eax]
  0042054D:  8b 04 91              mov     eax, dword ptr [ecx + edx*4]
  00420550:  8b 40 2c              mov     eax, dword ptr [eax + 0x2c]
  00420553:  c3                    ret     
  00420554:  90                    nop     
  00420555:  90                    nop     
  00420556:  90                    nop     
  00420557:  90                    nop     
  00420558:  90                    nop     
  00420559:  90                    nop     
  0042055A:  90                    nop     
  0042055B:  90                    nop     
  0042055C:  90                    nop     
  0042055D:  90                    nop     
  0042055E:  90                    nop     
  0042055F:  90                    nop     

; Function: HUD_sub_420560
; Address:  0x00420560 - 0x00420580 (32 bytes)
; Module:   hud.c
; Target:   Porsche.exe (MSVC 6.0 / Win32 PE)
.intel_syntax noprefix
_HUD_sub_420560:
  00420560:  a1 f8 a6 60 00        mov     eax, dword ptr [0x60a6f8]
  00420565:  8b 15 3c a8 60 00     mov     edx, dword ptr [0x60a83c]
  0042056B:  8b 08                 mov     ecx, dword ptr [eax]
  0042056D:  8b 04 91              mov     eax, dword ptr [ecx + edx*4]
  00420570:  8b 40 3c              mov     eax, dword ptr [eax + 0x3c]
  00420573:  c3                    ret     
  00420574:  90                    nop     
  00420575:  90                    nop     
  00420576:  90                    nop     
  00420577:  90                    nop     
  00420578:  90                    nop     
  00420579:  90                    nop     
  0042057A:  90                    nop     
  0042057B:  90                    nop     
  0042057C:  90                    nop     
  0042057D:  90                    nop     
  0042057E:  90                    nop     
  0042057F:  90                    nop     

; Function: HUD_sub_420580
; Address:  0x00420580 - 0x004205A0 (32 bytes)
; Module:   hud.c
; Target:   Porsche.exe (MSVC 6.0 / Win32 PE)
.intel_syntax noprefix
_HUD_sub_420580:
  00420580:  a1 f8 a6 60 00        mov     eax, dword ptr [0x60a6f8]
  00420585:  8b 15 3c a8 60 00     mov     edx, dword ptr [0x60a83c]
  0042058B:  8b 08                 mov     ecx, dword ptr [eax]
  0042058D:  8b 04 91              mov     eax, dword ptr [ecx + edx*4]
  00420590:  8b 40 40              mov     eax, dword ptr [eax + 0x40]
  00420593:  c3                    ret     
  00420594:  90                    nop     
  00420595:  90                    nop     
  00420596:  90                    nop     
  00420597:  90                    nop     
  00420598:  90                    nop     
  00420599:  90                    nop     
  0042059A:  90                    nop     
  0042059B:  90                    nop     
  0042059C:  90                    nop     
  0042059D:  90                    nop     
  0042059E:  90                    nop     
  0042059F:  90                    nop     

; Function: HUD_sub_4205a0
; Address:  0x004205A0 - 0x004205C0 (32 bytes)
; Module:   hud.c
; Target:   Porsche.exe (MSVC 6.0 / Win32 PE)
.intel_syntax noprefix
_HUD_sub_4205a0:
  004205A0:  a1 f8 a6 60 00        mov     eax, dword ptr [0x60a6f8]
  004205A5:  8b 15 3c a8 60 00     mov     edx, dword ptr [0x60a83c]
  004205AB:  8b 08                 mov     ecx, dword ptr [eax]
  004205AD:  8b 04 91              mov     eax, dword ptr [ecx + edx*4]
  004205B0:  8b 40 34              mov     eax, dword ptr [eax + 0x34]
  004205B3:  c3                    ret     
  004205B4:  90                    nop     
  004205B5:  90                    nop     
  004205B6:  90                    nop     
  004205B7:  90                    nop     
  004205B8:  90                    nop     
  004205B9:  90                    nop     
  004205BA:  90                    nop     
  004205BB:  90                    nop     
  004205BC:  90                    nop     
  004205BD:  90                    nop     
  004205BE:  90                    nop     
  004205BF:  90                    nop     

; Function: HUD_sub_4205c0
; Address:  0x004205C0 - 0x004205E0 (32 bytes)
; Module:   hud.c
; Target:   Porsche.exe (MSVC 6.0 / Win32 PE)
.intel_syntax noprefix
_HUD_sub_4205c0:
  004205C0:  a1 f8 a6 60 00        mov     eax, dword ptr [0x60a6f8]
  004205C5:  8b 15 3c a8 60 00     mov     edx, dword ptr [0x60a83c]
  004205CB:  8b 08                 mov     ecx, dword ptr [eax]
  004205CD:  8b 04 91              mov     eax, dword ptr [ecx + edx*4]
  004205D0:  8b 40 38              mov     eax, dword ptr [eax + 0x38]
  004205D3:  c3                    ret     
  004205D4:  90                    nop     
  004205D5:  90                    nop     
  004205D6:  90                    nop     
  004205D7:  90                    nop     
  004205D8:  90                    nop     
  004205D9:  90                    nop     
  004205DA:  90                    nop     
  004205DB:  90                    nop     
  004205DC:  90                    nop     
  004205DD:  90                    nop     
  004205DE:  90                    nop     
  004205DF:  90                    nop     

; Function: HUD_sub_4205e0
; Address:  0x004205E0 - 0x00420600 (32 bytes)
; Module:   hud.c
; Target:   Porsche.exe (MSVC 6.0 / Win32 PE)
.intel_syntax noprefix
_HUD_sub_4205e0:
  004205E0:  a1 f8 a6 60 00        mov     eax, dword ptr [0x60a6f8]
  004205E5:  8b 15 3c a8 60 00     mov     edx, dword ptr [0x60a83c]
  004205EB:  8b 08                 mov     ecx, dword ptr [eax]
  004205ED:  8b 04 91              mov     eax, dword ptr [ecx + edx*4]
  004205F0:  83 c0 4c              add     eax, 0x4c
  004205F3:  c3                    ret     
  004205F4:  90                    nop     
  004205F5:  90                    nop     
  004205F6:  90                    nop     
  004205F7:  90                    nop     
  004205F8:  90                    nop     
  004205F9:  90                    nop     
  004205FA:  90                    nop     
  004205FB:  90                    nop     
  004205FC:  90                    nop     
  004205FD:  90                    nop     
  004205FE:  90                    nop     
  004205FF:  90                    nop     

; Function: HUD_sub_420600
; Address:  0x00420600 - 0x00420620 (32 bytes)
; Module:   hud.c
; Target:   Porsche.exe (MSVC 6.0 / Win32 PE)
.intel_syntax noprefix
_HUD_sub_420600:
  00420600:  a1 f8 a6 60 00        mov     eax, dword ptr [0x60a6f8]
  00420605:  8b 15 3c a8 60 00     mov     edx, dword ptr [0x60a83c]
  0042060B:  8b 08                 mov     ecx, dword ptr [eax]
  0042060D:  8b 04 91              mov     eax, dword ptr [ecx + edx*4]
  00420610:  83 c0 64              add     eax, 0x64
  00420613:  c3                    ret     
  00420614:  90                    nop     
  00420615:  90                    nop     
  00420616:  90                    nop     
  00420617:  90                    nop     
  00420618:  90                    nop     
  00420619:  90                    nop     
  0042061A:  90                    nop     
  0042061B:  90                    nop     
  0042061C:  90                    nop     
  0042061D:  90                    nop     
  0042061E:  90                    nop     
  0042061F:  90                    nop     

; Function: HUD_sub_420620
; Address:  0x00420620 - 0x00420640 (32 bytes)
; Module:   hud.c
; Target:   Porsche.exe (MSVC 6.0 / Win32 PE)
.intel_syntax noprefix
_HUD_sub_420620:
  00420620:  a1 f8 a6 60 00        mov     eax, dword ptr [0x60a6f8]
  00420625:  8b 15 3c a8 60 00     mov     edx, dword ptr [0x60a83c]
  0042062B:  8b 08                 mov     ecx, dword ptr [eax]
  0042062D:  8b 04 91              mov     eax, dword ptr [ecx + edx*4]
  00420630:  83 c0 7c              add     eax, 0x7c
  00420633:  c3                    ret     
  00420634:  90                    nop     
  00420635:  90                    nop     
  00420636:  90                    nop     
  00420637:  90                    nop     
  00420638:  90                    nop     
  00420639:  90                    nop     
  0042063A:  90                    nop     
  0042063B:  90                    nop     
  0042063C:  90                    nop     
  0042063D:  90                    nop     
  0042063E:  90                    nop     
  0042063F:  90                    nop     

; Function: HUD_sub_420640
; Address:  0x00420640 - 0x00420660 (32 bytes)
; Module:   hud.c
; Target:   Porsche.exe (MSVC 6.0 / Win32 PE)
.intel_syntax noprefix
_HUD_sub_420640:
  00420640:  a1 f8 a6 60 00        mov     eax, dword ptr [0x60a6f8]
  00420645:  8b 15 3c a8 60 00     mov     edx, dword ptr [0x60a83c]
  0042064B:  8b 08                 mov     ecx, dword ptr [eax]
  0042064D:  8b 0c 91              mov     ecx, dword ptr [ecx + edx*4]
  00420650:  8b 81 94 00 00 00     mov     eax, dword ptr [ecx + 0x94]
  00420656:  8b 91 98 00 00 00     mov     edx, dword ptr [ecx + 0x98]
  0042065C:  c3                    ret     
  0042065D:  90                    nop     
  0042065E:  90                    nop     
  0042065F:  90                    nop     

; Function: HUD_sub_420660
; Address:  0x00420660 - 0x00420680 (32 bytes)
; Module:   hud.c
; Target:   Porsche.exe (MSVC 6.0 / Win32 PE)
.intel_syntax noprefix
_HUD_sub_420660:
  00420660:  8b 44 24 04           mov     eax, dword ptr [esp + 4]
  00420664:  8b 4c 24 08           mov     ecx, dword ptr [esp + 8]
  00420668:  a3 08 a7 60 00        mov     dword ptr [0x60a708], eax
  0042066D:  89 0d 0c a7 60 00     mov     dword ptr [0x60a70c], ecx
  00420673:  c3                    ret     
  00420674:  90                    nop     
  00420675:  90                    nop     
  00420676:  90                    nop     
  00420677:  90                    nop     
  00420678:  90                    nop     
  00420679:  90                    nop     
  0042067A:  90                    nop     
  0042067B:  90                    nop     
  0042067C:  90                    nop     
  0042067D:  90                    nop     
  0042067E:  90                    nop     
  0042067F:  90                    nop     

; Function: HUD_sub_420680
; Address:  0x00420680 - 0x004206A0 (32 bytes)
; Module:   hud.c
; Target:   Porsche.exe (MSVC 6.0 / Win32 PE)
.intel_syntax noprefix
_HUD_sub_420680:
  00420680:  8b 44 24 04           mov     eax, dword ptr [esp + 4]
  00420684:  8b 4c 24 08           mov     ecx, dword ptr [esp + 8]
  00420688:  a3 10 a7 60 00        mov     dword ptr [0x60a710], eax
  0042068D:  89 0d 14 a7 60 00     mov     dword ptr [0x60a714], ecx
  00420693:  c3                    ret     
  00420694:  90                    nop     
  00420695:  90                    nop     
  00420696:  90                    nop     
  00420697:  90                    nop     
  00420698:  90                    nop     
  00420699:  90                    nop     
  0042069A:  90                    nop     
  0042069B:  90                    nop     
  0042069C:  90                    nop     
  0042069D:  90                    nop     
  0042069E:  90                    nop     
  0042069F:  90                    nop     

; Function: HUD_sub_4206a0
; Address:  0x004206A0 - 0x004206C0 (32 bytes)
; Module:   hud.c
; Target:   Porsche.exe (MSVC 6.0 / Win32 PE)
.intel_syntax noprefix
_HUD_sub_4206a0:
  004206A0:  8b 44 24 04           mov     eax, dword ptr [esp + 4]
  004206A4:  8b 4c 24 08           mov     ecx, dword ptr [esp + 8]
  004206A8:  a3 18 a7 60 00        mov     dword ptr [0x60a718], eax
  004206AD:  89 0d 1c a7 60 00     mov     dword ptr [0x60a71c], ecx
  004206B3:  c3                    ret     
  004206B4:  90                    nop     
  004206B5:  90                    nop     
  004206B6:  90                    nop     
  004206B7:  90                    nop     
  004206B8:  90                    nop     
  004206B9:  90                    nop     
  004206BA:  90                    nop     
  004206BB:  90                    nop     
  004206BC:  90                    nop     
  004206BD:  90                    nop     
  004206BE:  90                    nop     
  004206BF:  90                    nop     

; Function: HUD_sub_4206c0
; Address:  0x004206C0 - 0x004206E0 (32 bytes)
; Module:   hud.c
; Target:   Porsche.exe (MSVC 6.0 / Win32 PE)
.intel_syntax noprefix
_HUD_sub_4206c0:
  004206C0:  8b 44 24 04           mov     eax, dword ptr [esp + 4]
  004206C4:  8b 4c 24 08           mov     ecx, dword ptr [esp + 8]
  004206C8:  a3 60 a7 60 00        mov     dword ptr [0x60a760], eax
  004206CD:  89 0d 64 a7 60 00     mov     dword ptr [0x60a764], ecx
  004206D3:  c3                    ret     
  004206D4:  90                    nop     
  004206D5:  90                    nop     
  004206D6:  90                    nop     
  004206D7:  90                    nop     
  004206D8:  90                    nop     
  004206D9:  90                    nop     
  004206DA:  90                    nop     
  004206DB:  90                    nop     
  004206DC:  90                    nop     
  004206DD:  90                    nop     
  004206DE:  90                    nop     
  004206DF:  90                    nop     

; Function: HUD_sub_4206e0
; Address:  0x004206E0 - 0x00420700 (32 bytes)
; Module:   hud.c
; Target:   Porsche.exe (MSVC 6.0 / Win32 PE)
.intel_syntax noprefix
_HUD_sub_4206e0:
  004206E0:  8b 44 24 04           mov     eax, dword ptr [esp + 4]
  004206E4:  8b 4c 24 08           mov     ecx, dword ptr [esp + 8]
  004206E8:  a3 20 a7 60 00        mov     dword ptr [0x60a720], eax
  004206ED:  89 0d 24 a7 60 00     mov     dword ptr [0x60a724], ecx
  004206F3:  c3                    ret     
  004206F4:  90                    nop     
  004206F5:  90                    nop     
  004206F6:  90                    nop     
  004206F7:  90                    nop     
  004206F8:  90                    nop     
  004206F9:  90                    nop     
  004206FA:  90                    nop     
  004206FB:  90                    nop     
  004206FC:  90                    nop     
  004206FD:  90                    nop     
  004206FE:  90                    nop     
  004206FF:  90                    nop     

; Function: HUD_sub_420700
; Address:  0x00420700 - 0x00420720 (32 bytes)
; Module:   hud.c
; Target:   Porsche.exe (MSVC 6.0 / Win32 PE)
.intel_syntax noprefix
_HUD_sub_420700:
  00420700:  8b 44 24 04           mov     eax, dword ptr [esp + 4]
  00420704:  8b 4c 24 08           mov     ecx, dword ptr [esp + 8]
  00420708:  a3 68 a7 60 00        mov     dword ptr [0x60a768], eax
  0042070D:  89 0d 6c a7 60 00     mov     dword ptr [0x60a76c], ecx
  00420713:  c3                    ret     
  00420714:  90                    nop     
  00420715:  90                    nop     
  00420716:  90                    nop     
  00420717:  90                    nop     
  00420718:  90                    nop     
  00420719:  90                    nop     
  0042071A:  90                    nop     
  0042071B:  90                    nop     
  0042071C:  90                    nop     
  0042071D:  90                    nop     
  0042071E:  90                    nop     
  0042071F:  90                    nop     

; Function: HUD_sub_420720
; Address:  0x00420720 - 0x00420740 (32 bytes)
; Module:   hud.c
; Target:   Porsche.exe (MSVC 6.0 / Win32 PE)
.intel_syntax noprefix
_HUD_sub_420720:
  00420720:  8b 44 24 04           mov     eax, dword ptr [esp + 4]
  00420724:  8b 4c 24 08           mov     ecx, dword ptr [esp + 8]
  00420728:  a3 30 a7 60 00        mov     dword ptr [0x60a730], eax
  0042072D:  89 0d 34 a7 60 00     mov     dword ptr [0x60a734], ecx
  00420733:  c3                    ret     
  00420734:  90                    nop     
  00420735:  90                    nop     
  00420736:  90                    nop     
  00420737:  90                    nop     
  00420738:  90                    nop     
  00420739:  90                    nop     
  0042073A:  90                    nop     
  0042073B:  90                    nop     
  0042073C:  90                    nop     
  0042073D:  90                    nop     
  0042073E:  90                    nop     
  0042073F:  90                    nop     

; Function: HUD_sub_420740
; Address:  0x00420740 - 0x00420760 (32 bytes)
; Module:   hud.c
; Target:   Porsche.exe (MSVC 6.0 / Win32 PE)
.intel_syntax noprefix
_HUD_sub_420740:
  00420740:  8b 44 24 04           mov     eax, dword ptr [esp + 4]
  00420744:  8b 4c 24 08           mov     ecx, dword ptr [esp + 8]
  00420748:  a3 28 a7 60 00        mov     dword ptr [0x60a728], eax
  0042074D:  89 0d 2c a7 60 00     mov     dword ptr [0x60a72c], ecx
  00420753:  c3                    ret     
  00420754:  90                    nop     
  00420755:  90                    nop     
  00420756:  90                    nop     
  00420757:  90                    nop     
  00420758:  90                    nop     
  00420759:  90                    nop     
  0042075A:  90                    nop     
  0042075B:  90                    nop     
  0042075C:  90                    nop     
  0042075D:  90                    nop     
  0042075E:  90                    nop     
  0042075F:  90                    nop     

; Function: HUD_sub_420760
; Address:  0x00420760 - 0x00420780 (32 bytes)
; Module:   hud.c
; Target:   Porsche.exe (MSVC 6.0 / Win32 PE)
.intel_syntax noprefix
_HUD_sub_420760:
  00420760:  8b 44 24 04           mov     eax, dword ptr [esp + 4]
  00420764:  8b 4c 24 08           mov     ecx, dword ptr [esp + 8]
  00420768:  a3 38 a7 60 00        mov     dword ptr [0x60a738], eax
  0042076D:  89 0d 3c a7 60 00     mov     dword ptr [0x60a73c], ecx
  00420773:  c3                    ret     
  00420774:  90                    nop     
  00420775:  90                    nop     
  00420776:  90                    nop     
  00420777:  90                    nop     
  00420778:  90                    nop     
  00420779:  90                    nop     
  0042077A:  90                    nop     
  0042077B:  90                    nop     
  0042077C:  90                    nop     
  0042077D:  90                    nop     
  0042077E:  90                    nop     
  0042077F:  90                    nop     

; Function: HUD_sub_420780
; Address:  0x00420780 - 0x004207A0 (32 bytes)
; Module:   hud.c
; Target:   Porsche.exe (MSVC 6.0 / Win32 PE)
.intel_syntax noprefix
_HUD_sub_420780:
  00420780:  8b 44 24 04           mov     eax, dword ptr [esp + 4]
  00420784:  8b 4c 24 08           mov     ecx, dword ptr [esp + 8]
  00420788:  a3 50 a7 60 00        mov     dword ptr [0x60a750], eax
  0042078D:  89 0d 54 a7 60 00     mov     dword ptr [0x60a754], ecx
  00420793:  c3                    ret     
  00420794:  90                    nop     
  00420795:  90                    nop     
  00420796:  90                    nop     
  00420797:  90                    nop     
  00420798:  90                    nop     
  00420799:  90                    nop     
  0042079A:  90                    nop     
  0042079B:  90                    nop     
  0042079C:  90                    nop     
  0042079D:  90                    nop     
  0042079E:  90                    nop     
  0042079F:  90                    nop     

; Function: HUD_sub_4207a0
; Address:  0x004207A0 - 0x004207C0 (32 bytes)
; Module:   hud.c
; Target:   Porsche.exe (MSVC 6.0 / Win32 PE)
.intel_syntax noprefix
_HUD_sub_4207a0:
  004207A0:  8b 44 24 04           mov     eax, dword ptr [esp + 4]
  004207A4:  8b 4c 24 08           mov     ecx, dword ptr [esp + 8]
  004207A8:  a3 58 a7 60 00        mov     dword ptr [0x60a758], eax
  004207AD:  89 0d 5c a7 60 00     mov     dword ptr [0x60a75c], ecx
  004207B3:  c3                    ret     
  004207B4:  90                    nop     
  004207B5:  90                    nop     
  004207B6:  90                    nop     
  004207B7:  90                    nop     
  004207B8:  90                    nop     
  004207B9:  90                    nop     
  004207BA:  90                    nop     
  004207BB:  90                    nop     
  004207BC:  90                    nop     
  004207BD:  90                    nop     
  004207BE:  90                    nop     
  004207BF:  90                    nop     

; Function: HUD_sub_4207c0
; Address:  0x004207C0 - 0x004207E0 (32 bytes)
; Module:   hud.c
; Target:   Porsche.exe (MSVC 6.0 / Win32 PE)
.intel_syntax noprefix
_HUD_sub_4207c0:
  004207C0:  8b 44 24 04           mov     eax, dword ptr [esp + 4]
  004207C4:  8b 4c 24 08           mov     ecx, dword ptr [esp + 8]
  004207C8:  a3 40 a7 60 00        mov     dword ptr [0x60a740], eax
  004207CD:  89 0d 44 a7 60 00     mov     dword ptr [0x60a744], ecx
  004207D3:  c3                    ret     
  004207D4:  90                    nop     
  004207D5:  90                    nop     
  004207D6:  90                    nop     
  004207D7:  90                    nop     
  004207D8:  90                    nop     
  004207D9:  90                    nop     
  004207DA:  90                    nop     
  004207DB:  90                    nop     
  004207DC:  90                    nop     
  004207DD:  90                    nop     
  004207DE:  90                    nop     
  004207DF:  90                    nop     

; Function: HUD_sub_4207e0
; Address:  0x004207E0 - 0x00420800 (32 bytes)
; Module:   hud.c
; Target:   Porsche.exe (MSVC 6.0 / Win32 PE)
.intel_syntax noprefix
_HUD_sub_4207e0:
  004207E0:  8b 44 24 04           mov     eax, dword ptr [esp + 4]
  004207E4:  8b 4c 24 08           mov     ecx, dword ptr [esp + 8]
  004207E8:  a3 48 a7 60 00        mov     dword ptr [0x60a748], eax
  004207ED:  89 0d 4c a7 60 00     mov     dword ptr [0x60a74c], ecx
  004207F3:  c3                    ret     
  004207F4:  90                    nop     
  004207F5:  90                    nop     
  004207F6:  90                    nop     
  004207F7:  90                    nop     
  004207F8:  90                    nop     
  004207F9:  90                    nop     
  004207FA:  90                    nop     
  004207FB:  90                    nop     
  004207FC:  90                    nop     
  004207FD:  90                    nop     
  004207FE:  90                    nop     
  004207FF:  90                    nop     

; Function: HUD_sub_420800
; Address:  0x00420800 - 0x00420820 (32 bytes)
; Module:   hud.c
; Target:   Porsche.exe (MSVC 6.0 / Win32 PE)
.intel_syntax noprefix
_HUD_sub_420800:
  00420800:  a1 f8 a6 60 00        mov     eax, dword ptr [0x60a6f8]
  00420805:  8b 15 3c a8 60 00     mov     edx, dword ptr [0x60a83c]
  0042080B:  8b 08                 mov     ecx, dword ptr [eax]
  0042080D:  8b 0c 91              mov     ecx, dword ptr [ecx + edx*4]
  00420810:  8b 81 9c 00 00 00     mov     eax, dword ptr [ecx + 0x9c]
  00420816:  8b 91 a0 00 00 00     mov     edx, dword ptr [ecx + 0xa0]
  0042081C:  c3                    ret     
  0042081D:  90                    nop     
  0042081E:  90                    nop     
  0042081F:  90                    nop     

; Function: HUD_sub_420820
; Address:  0x00420820 - 0x00420840 (32 bytes)
; Module:   hud.c
; Target:   Porsche.exe (MSVC 6.0 / Win32 PE)
.intel_syntax noprefix
_HUD_sub_420820:
  00420820:  a1 f8 a6 60 00        mov     eax, dword ptr [0x60a6f8]
  00420825:  8b 15 3c a8 60 00     mov     edx, dword ptr [0x60a83c]
  0042082B:  8b 08                 mov     ecx, dword ptr [eax]
  0042082D:  8b 0c 91              mov     ecx, dword ptr [ecx + edx*4]
  00420830:  8b 81 a4 00 00 00     mov     eax, dword ptr [ecx + 0xa4]
  00420836:  8b 91 a8 00 00 00     mov     edx, dword ptr [ecx + 0xa8]
  0042083C:  c3                    ret     
  0042083D:  90                    nop     
  0042083E:  90                    nop     
  0042083F:  90                    nop     

; Function: HUD_sub_420840
; Address:  0x00420840 - 0x00420860 (32 bytes)
; Module:   hud.c
; Target:   Porsche.exe (MSVC 6.0 / Win32 PE)
.intel_syntax noprefix
_HUD_sub_420840:
  00420840:  a1 e4 a7 60 00        mov     eax, dword ptr [0x60a7e4]
  00420845:  8b 15 3c a8 60 00     mov     edx, dword ptr [0x60a83c]
  0042084B:  8b 08                 mov     ecx, dword ptr [eax]
  0042084D:  8b 0c 91              mov     ecx, dword ptr [ecx + edx*4]
  00420850:  8b 01                 mov     eax, dword ptr [ecx]
  00420852:  8b 51 04              mov     edx, dword ptr [ecx + 4]
  00420855:  c3                    ret     
  00420856:  90                    nop     
  00420857:  90                    nop     
  00420858:  90                    nop     
  00420859:  90                    nop     
  0042085A:  90                    nop     
  0042085B:  90                    nop     
  0042085C:  90                    nop     
  0042085D:  90                    nop     
  0042085E:  90                    nop     
  0042085F:  90                    nop     

; Function: HUD_sub_420860
; Address:  0x00420860 - 0x00420880 (32 bytes)
; Module:   hud.c
; Target:   Porsche.exe (MSVC 6.0 / Win32 PE)
.intel_syntax noprefix
_HUD_sub_420860:
  00420860:  a1 f8 a6 60 00        mov     eax, dword ptr [0x60a6f8]
  00420865:  8b 15 3c a8 60 00     mov     edx, dword ptr [0x60a83c]
  0042086B:  8b 08                 mov     ecx, dword ptr [eax]
  0042086D:  8b 0c 91              mov     ecx, dword ptr [ecx + edx*4]
  00420870:  8b 81 ac 00 00 00     mov     eax, dword ptr [ecx + 0xac]
  00420876:  8b 91 b0 00 00 00     mov     edx, dword ptr [ecx + 0xb0]
  0042087C:  c3                    ret     
  0042087D:  90                    nop     
  0042087E:  90                    nop     
  0042087F:  90                    nop     

; Function: HUD_sub_420880
; Address:  0x00420880 - 0x004208A0 (32 bytes)
; Module:   hud.c
; Target:   Porsche.exe (MSVC 6.0 / Win32 PE)
.intel_syntax noprefix
_HUD_sub_420880:
  00420880:  a1 e4 a7 60 00        mov     eax, dword ptr [0x60a7e4]
  00420885:  8b 15 3c a8 60 00     mov     edx, dword ptr [0x60a83c]
  0042088B:  8b 08                 mov     ecx, dword ptr [eax]
  0042088D:  8b 0c 91              mov     ecx, dword ptr [ecx + edx*4]
  00420890:  8b 41 14              mov     eax, dword ptr [ecx + 0x14]
  00420893:  8b 51 18              mov     edx, dword ptr [ecx + 0x18]
  00420896:  c3                    ret     
  00420897:  90                    nop     
  00420898:  90                    nop     
  00420899:  90                    nop     
  0042089A:  90                    nop     
  0042089B:  90                    nop     
  0042089C:  90                    nop     
  0042089D:  90                    nop     
  0042089E:  90                    nop     
  0042089F:  90                    nop     

; Function: HUD_sub_4208a0
; Address:  0x004208A0 - 0x004208C0 (32 bytes)
; Module:   hud.c
; Target:   Porsche.exe (MSVC 6.0 / Win32 PE)
.intel_syntax noprefix
_HUD_sub_4208a0:
  004208A0:  a1 f8 a6 60 00        mov     eax, dword ptr [0x60a6f8]
  004208A5:  8b 15 3c a8 60 00     mov     edx, dword ptr [0x60a83c]
  004208AB:  8b 08                 mov     ecx, dword ptr [eax]
  004208AD:  8b 0c 91              mov     ecx, dword ptr [ecx + edx*4]
  004208B0:  8b 81 bc 00 00 00     mov     eax, dword ptr [ecx + 0xbc]
  004208B6:  8b 91 c0 00 00 00     mov     edx, dword ptr [ecx + 0xc0]
  004208BC:  c3                    ret     
  004208BD:  90                    nop     
  004208BE:  90                    nop     
  004208BF:  90                    nop     

; Function: HUD_sub_4208c0
; Address:  0x004208C0 - 0x004208E0 (32 bytes)
; Module:   hud.c
; Target:   Porsche.exe (MSVC 6.0 / Win32 PE)
.intel_syntax noprefix
_HUD_sub_4208c0:
  004208C0:  a1 f8 a6 60 00        mov     eax, dword ptr [0x60a6f8]
  004208C5:  8b 15 3c a8 60 00     mov     edx, dword ptr [0x60a83c]
  004208CB:  8b 08                 mov     ecx, dword ptr [eax]
  004208CD:  8b 0c 91              mov     ecx, dword ptr [ecx + edx*4]
  004208D0:  8b 81 b4 00 00 00     mov     eax, dword ptr [ecx + 0xb4]
  004208D6:  8b 91 b8 00 00 00     mov     edx, dword ptr [ecx + 0xb8]
  004208DC:  c3                    ret     
  004208DD:  90                    nop     
  004208DE:  90                    nop     
  004208DF:  90                    nop     

; Function: HUD_sub_4208e0
; Address:  0x004208E0 - 0x00420900 (32 bytes)
; Module:   hud.c
; Target:   Porsche.exe (MSVC 6.0 / Win32 PE)
.intel_syntax noprefix
_HUD_sub_4208e0:
  004208E0:  a1 f8 a6 60 00        mov     eax, dword ptr [0x60a6f8]
  004208E5:  8b 15 3c a8 60 00     mov     edx, dword ptr [0x60a83c]
  004208EB:  8b 08                 mov     ecx, dword ptr [eax]
  004208ED:  8b 0c 91              mov     ecx, dword ptr [ecx + edx*4]
  004208F0:  8b 81 14 01 00 00     mov     eax, dword ptr [ecx + 0x114]
  004208F6:  8b 91 18 01 00 00     mov     edx, dword ptr [ecx + 0x118]
  004208FC:  c3                    ret     
  004208FD:  90                    nop     
  004208FE:  90                    nop     
  004208FF:  90                    nop     

; Function: HUD_sub_420900
; Address:  0x00420900 - 0x00420910 (16 bytes)
; Module:   hud.c
; Target:   Porsche.exe (MSVC 6.0 / Win32 PE)
.intel_syntax noprefix
_HUD_sub_420900:
  00420900:  b8 78 00 00 00        mov     eax, 0x78
  00420905:  ba 1b 00 00 00        mov     edx, 0x1b
  0042090A:  c3                    ret     
  0042090B:  90                    nop     
  0042090C:  90                    nop     
  0042090D:  90                    nop     
  0042090E:  90                    nop     
  0042090F:  90                    nop     

; Function: HUD_sub_420910
; Address:  0x00420910 - 0x00420930 (32 bytes)
; Module:   hud.c
; Target:   Porsche.exe (MSVC 6.0 / Win32 PE)
.intel_syntax noprefix
_HUD_sub_420910:
  00420910:  a1 f8 a6 60 00        mov     eax, dword ptr [0x60a6f8]
  00420915:  8b 15 3c a8 60 00     mov     edx, dword ptr [0x60a83c]
  0042091B:  8b 08                 mov     ecx, dword ptr [eax]
  0042091D:  8b 0c 91              mov     ecx, dword ptr [ecx + edx*4]
  00420920:  8b 81 04 01 00 00     mov     eax, dword ptr [ecx + 0x104]
  00420926:  8b 89 08 01 00 00     mov     ecx, dword ptr [ecx + 0x108]
  0042092C:  8b d1                 mov     edx, ecx
  0042092E:  c3                    ret     
  0042092F:  90                    nop     

; Function: HUD_sub_420930
; Address:  0x00420930 - 0x00420950 (32 bytes)
; Module:   hud.c
; Target:   Porsche.exe (MSVC 6.0 / Win32 PE)
.intel_syntax noprefix
_HUD_sub_420930:
  00420930:  a1 f8 a6 60 00        mov     eax, dword ptr [0x60a6f8]
  00420935:  8b 15 3c a8 60 00     mov     edx, dword ptr [0x60a83c]
  0042093B:  8b 08                 mov     ecx, dword ptr [eax]
  0042093D:  8b 0c 91              mov     ecx, dword ptr [ecx + edx*4]
  00420940:  8b 81 e4 00 00 00     mov     eax, dword ptr [ecx + 0xe4]
  00420946:  8b 91 e8 00 00 00     mov     edx, dword ptr [ecx + 0xe8]
  0042094C:  c3                    ret     
  0042094D:  90                    nop     
  0042094E:  90                    nop     
  0042094F:  90                    nop     

; Function: HUD_sub_004211D0
; Address:  0x004211D0 - 0x00421260 (144 bytes)
; Module:   hud.c
; Target:   Porsche.exe (MSVC 6.0 / Win32 PE)
.intel_syntax noprefix
_HUD_sub_004211D0:
  004211D0:  53                    push    ebx
  004211D1:  8b 5c 24 0c           mov     ebx, dword ptr [esp + 0xc]
  004211D5:  56                    push    esi
  004211D6:  8b 35 d0 2e 5e 00     mov     esi, dword ptr [0x5e2ed0]
  004211DC:  8d 04 dd 00 00 00 00  lea     eax, [ebx*8]
  004211E3:  57                    push    edi
  004211E4:  2b c3                 sub     eax, ebx
  004211E6:  8b 7c 24 10           mov     edi, dword ptr [esp + 0x10]
  004211EA:  8d 04 80              lea     eax, [eax + eax*4]
  004211ED:  c1 e0 02              shl     eax, 2
  004211F0:  2b f0                 sub     esi, eax
  004211F2:  83 c6 28              add     esi, 0x28
  004211F5:  81 ff 00 01 00 00     cmp     edi, 0x100
  004211FB:  76 24                 jbe     0x421221
  004211FD:  8b 15 d4 2e 5e 00     mov     edx, dword ptr [0x5e2ed4]
  00421203:  8d 0c 9d 00 00 00 00  lea     ecx, [ebx*4]
  0042120A:  2b d1                 sub     edx, ecx
  0042120C:  68 b4 9d 5c 00        push    0x5c9db4
  00421211:  8b 02                 mov     eax, dword ptr [edx]
  00421213:  50                    push    eax
  00421214:  57                    push    edi
  00421215:  e8 96 bf 17 00        call    0x59d1b0
  0042121A:  83 c4 0c              add     esp, 0xc
  0042121D:  5f                    pop     edi
  0042121E:  5e                    pop     esi
  0042121F:  5b                    pop     ebx
  00421220:  c3                    ret     
  00421221:  8b 06                 mov     eax, dword ptr [esi]
  00421223:  50                    push    eax
  00421224:  e8 47 f6 10 00        call    0x530870
  00421229:  83 c4 04              add     esp, 4
  0042122C:  4f                    dec     edi
  0042122D:  c1 ef 03              shr     edi, 3
  00421230:  8b 44 be 0c           mov     eax, dword ptr [esi + edi*4 + 0xc]
  00421234:  85 c0                 test    eax, eax
  00421236:  75 0a                 jne     0x421242
  00421238:  53                    push    ebx
  00421239:  57                    push    edi
  0042123A:  e8 71 c1 17 00        call    0x59d3b0
  0042123F:  83 c4 08              add     esp, 8
  00421242:  8b 5c be 0c           mov     ebx, dword ptr [esi + edi*4 + 0xc]
  00421246:  8b 4b 04              mov     ecx, dword ptr [ebx + 4]
  00421249:  89 4c be 0c           mov     dword ptr [esi + edi*4 + 0xc], ecx
  0042124D:  8b 16                 mov     edx, dword ptr [esi]
  0042124F:  52                    push    edx
  00421250:  e8 2b f6 10 00        call    0x530880
  00421255:  83 c4 04              add     esp, 4
  00421258:  8b c3                 mov     eax, ebx
  0042125A:  5f                    pop     edi
  0042125B:  5e                    pop     esi
  0042125C:  5b                    pop     ebx
  0042125D:  c3                    ret     
  0042125E:  90                    nop     
  0042125F:  90                    nop     

; Function: HUD_sub_0042275B
; Address:  0x0042275B - 0x004229D0 (629 bytes)
; Module:   hud.c
; Target:   Porsche.exe (MSVC 6.0 / Win32 PE)
.intel_syntax noprefix
_HUD_sub_0042275B:
  0042275B:  d1 fd                 sar     ebp, 1
  0042275D:  d8 86 cc 01 00 00     fadd    dword ptr [esi + 0x1cc]
  00422763:  d9 5c 24 30           fstp    dword ptr [esp + 0x30]
  00422767:  e8 34 de ff ff        call    0x4205a0
  0042276C:  03 c5                 add     eax, ebp
  0042276E:  03 c7                 add     eax, edi
  00422770:  89 44 24 10           mov     dword ptr [esp + 0x10], eax
  00422774:  db 44 24 10           fild    dword ptr [esp + 0x10]
  00422778:  d9 5c 24 3c           fstp    dword ptr [esp + 0x3c]
  0042277C:  e8 8f e1 ff ff        call    0x420910
  00422781:  89 44 24 14           mov     dword ptr [esp + 0x14], eax
  00422785:  89 54 24 18           mov     dword ptr [esp + 0x18], edx
  00422789:  e8 72 e1 ff ff        call    0x420900
  0042278E:  89 44 24 1c           mov     dword ptr [esp + 0x1c], eax
  00422792:  89 54 24 20           mov     dword ptr [esp + 0x20], edx
  00422796:  e8 25 de ff ff        call    0x4205c0
  0042279B:  8b 4c 24 20           mov     ecx, dword ptr [esp + 0x20]
  0042279F:  8d 04 40              lea     eax, [eax + eax*2]
  004227A2:  89 44 24 10           mov     dword ptr [esp + 0x10], eax
  004227A6:  8b 44 24 18           mov     eax, dword ptr [esp + 0x18]
  004227AA:  db 44 24 10           fild    dword ptr [esp + 0x10]
  004227AE:  8d 14 4b              lea     edx, [ebx + ecx*2]
  004227B1:  c7 44 24 44 00 00 00 00  mov     dword ptr [esp + 0x44], 0
  004227B9:  03 d0                 add     edx, eax
  004227BB:  c7 44 24 48 00 00 80 3f  mov     dword ptr [esp + 0x48], 0x3f800000
  004227C3:  89 54 24 10           mov     dword ptr [esp + 0x10], edx
  004227C7:  da 44 24 10           fiadd   dword ptr [esp + 0x10]
  004227CB:  d8 86 cc 01 00 00     fadd    dword ptr [esi + 0x1cc]
  004227D1:  d9 5c 24 40           fstp    dword ptr [esp + 0x40]
  004227D5:  e8 c6 dd ff ff        call    0x4205a0
  004227DA:  03 c5                 add     eax, ebp
  004227DC:  03 c7                 add     eax, edi
  004227DE:  89 44 24 10           mov     dword ptr [esp + 0x10], eax
  004227E2:  db 44 24 10           fild    dword ptr [esp + 0x10]
  004227E6:  d9 5c 24 4c           fstp    dword ptr [esp + 0x4c]
  004227EA:  e8 21 e1 ff ff        call    0x420910
  004227EF:  89 44 24 14           mov     dword ptr [esp + 0x14], eax
  004227F3:  8b ea                 mov     ebp, edx
  004227F5:  e8 06 e1 ff ff        call    0x420900
  004227FA:  89 44 24 14           mov     dword ptr [esp + 0x14], eax
  004227FE:  89 54 24 18           mov     dword ptr [esp + 0x18], edx
  00422802:  e8 b9 dd ff ff        call    0x4205c0
  00422807:  8b 4c 24 18           mov     ecx, dword ptr [esp + 0x18]
  0042280B:  8d 04 40              lea     eax, [eax + eax*2]
  0042280E:  89 44 24 10           mov     dword ptr [esp + 0x10], eax
  00422812:  c7 44 24 54 00 00 00 00  mov     dword ptr [esp + 0x54], 0
  0042281A:  db 44 24 10           fild    dword ptr [esp + 0x10]
  0042281E:  8d 14 4b              lea     edx, [ebx + ecx*2]
  00422821:  c7 44 24 58 00 00 80 3f  mov     dword ptr [esp + 0x58], 0x3f800000
  00422829:  03 d5                 add     edx, ebp
  0042282B:  89 54 24 10           mov     dword ptr [esp + 0x10], edx
  0042282F:  da 44 24 10           fiadd   dword ptr [esp + 0x10]
  00422833:  d8 86 cc 01 00 00     fadd    dword ptr [esi + 0x1cc]
  00422839:  d9 5c 24 50           fstp    dword ptr [esp + 0x50]
  0042283D:  e8 5e dd ff ff        call    0x4205a0
  00422842:  8b 4c 24 24           mov     ecx, dword ptr [esp + 0x24]
  00422846:  03 cf                 add     ecx, edi
  00422848:  2b c8                 sub     ecx, eax
  0042284A:  89 4c 24 10           mov     dword ptr [esp + 0x10], ecx
  0042284E:  db 44 24 10           fild    dword ptr [esp + 0x10]
  00422852:  d9 5c 24 5c           fstp    dword ptr [esp + 0x5c]
  00422856:  e8 b5 e0 ff ff        call    0x420910
  0042285B:  89 44 24 14           mov     dword ptr [esp + 0x14], eax
  0042285F:  8b fa                 mov     edi, edx
  00422861:  e8 9a e0 ff ff        call    0x420900
  00422866:  89 44 24 14           mov     dword ptr [esp + 0x14], eax
  0042286A:  8b ea                 mov     ebp, edx
  0042286C:  e8 4f dd ff ff        call    0x4205c0
  00422871:  8d 14 40              lea     edx, [eax + eax*2]
  00422874:  8d 04 6b              lea     eax, [ebx + ebp*2]
  00422877:  89 54 24 10           mov     dword ptr [esp + 0x10], edx
  0042287B:  03 c7                 add     eax, edi
  0042287D:  db 44 24 10           fild    dword ptr [esp + 0x10]
  00422881:  89 44 24 10           mov     dword ptr [esp + 0x10], eax
  00422885:  c7 44 24 64 00 00 00 00  mov     dword ptr [esp + 0x64], 0
  0042288D:  c7 44 24 68 00 00 80 3f  mov     dword ptr [esp + 0x68], 0x3f800000
  00422895:  33 ff                 xor     edi, edi
  00422897:  da 44 24 10           fiadd   dword ptr [esp + 0x10]
  0042289B:  d8 86 cc 01 00 00     fadd    dword ptr [esi + 0x1cc]
  004228A1:  d9 5c 24 60           fstp    dword ptr [esp + 0x60]
  004228A5:  e8 d6 dc ff ff        call    0x420580
  004228AA:  85 c0                 test    eax, eax
  004228AC:  7e 67                 jle     0x422915
  004228AE:  8d 9e 04 01 00 00     lea     ebx, [esi + 0x104]
  004228B4:  8d ae 0c 01 00 00     lea     ebp, [esi + 0x10c]
  004228BA:  8d 4c 24 2c           lea     ecx, [esp + 0x2c]
  004228BE:  53                    push    ebx
  004228BF:  51                    push    ecx
  004228C0:  e8 db 75 ff ff        call    0x419ea0
  004228C5:  8d 54 24 54           lea     edx, [esp + 0x54]
  004228C9:  55                    push    ebp
  004228CA:  52                    push    edx
  004228CB:  e8 d0 75 ff ff        call    0x419ea0
  004228D0:  d9 44 24 40           fld     dword ptr [esp + 0x40]
  004228D4:  d8 05 98 04 5b 00     fadd    dword ptr [0x5b0498]
  004228DA:  83 c4 10              add     esp, 0x10
  004228DD:  47                    inc     edi
  004228DE:  d9 5c 24 30           fstp    dword ptr [esp + 0x30]
  004228E2:  d9 44 24 40           fld     dword ptr [esp + 0x40]
  004228E6:  d8 05 98 04 5b 00     fadd    dword ptr [0x5b0498]
  004228EC:  d9 5c 24 40           fstp    dword ptr [esp + 0x40]
  004228F0:  d9 44 24 50           fld     dword ptr [esp + 0x50]
  004228F4:  d8 05 98 04 5b 00     fadd    dword ptr [0x5b0498]
  004228FA:  d9 5c 24 50           fstp    dword ptr [esp + 0x50]
  004228FE:  d9 44 24 60           fld     dword ptr [esp + 0x60]
  00422902:  d8 05 98 04 5b 00     fadd    dword ptr [0x5b0498]
  00422908:  d9 5c 24 60           fstp    dword ptr [esp + 0x60]
  0042290C:  e8 6f dc ff ff        call    0x420580
  00422911:  3b f8                 cmp     edi, eax
  00422913:  7c a5                 jl      0x4228ba
  00422915:  8b 8e c8 00 00 00     mov     ecx, dword ptr [esi + 0xc8]
  0042291B:  68 00 00 80 3f        push    0x3f800000
  00422920:  68 00 00 80 3f        push    0x3f800000
  00422925:  6a 00                 push    0
  00422927:  68 8c ac 5c 00        push    0x5cac8c
  0042292C:  e8 cf e9 00 00        call    0x431300
  00422931:  8b 8e c4 00 00 00     mov     ecx, dword ptr [esi + 0xc4]
  00422937:  68 00 00 80 3f        push    0x3f800000
  0042293C:  68 00 00 80 3f        push    0x3f800000
  00422941:  6a 00                 push    0
  00422943:  68 84 ac 5c 00        push    0x5cac84
  00422948:  e8 b3 e9 00 00        call    0x431300
  0042294D:  a1 c8 52 65 00        mov     eax, dword ptr [0x6552c8]
  00422952:  5f                    pop     edi
  00422953:  5d                    pop     ebp
  00422954:  83 f8 09              cmp     eax, 9
  00422957:  5b                    pop     ebx
  00422958:  75 38                 jne     0x422992
  0042295A:  6a 01                 push    1
  0042295C:  e8 ff 28 01 00        call    0x435260
  00422961:  83 c4 04              add     esp, 4
  00422964:  84 c0                 test    al, al
  00422966:  74 2a                 je      0x422992
  00422968:  e8 83 db ff ff        call    0x4204f0
  0042296D:  3d 06 06 ff cc        cmp     eax, 0xccff0606
  00422972:  75 0f                 jne     0x422983
  00422974:  8b 86 cc 00 00 00     mov     eax, dword ptr [esi + 0xcc]
  0042297A:  c7 40 24 00 ff ff cc  mov     dword ptr [eax + 0x24], 0xccffff00
  00422981:  eb 1d                 jmp     0x4229a0
  00422983:  8b 8e cc 00 00 00     mov     ecx, dword ptr [esi + 0xcc]
  00422989:  c7 41 24 00 00 ff cc  mov     dword ptr [ecx + 0x24], 0xccff0000
  00422990:  eb 0e                 jmp     0x4229a0
  00422992:  e8 19 db ff ff        call    0x4204b0
  00422997:  8b 96 cc 00 00 00     mov     edx, dword ptr [esi + 0xcc]
  0042299D:  89 42 24              mov     dword ptr [edx + 0x24], eax
  004229A0:  68 00 00 80 3f        push    0x3f800000
  004229A5:  68 00 00 80 3f        push    0x3f800000
  004229AA:  6a 00                 push    0
  004229AC:  6a 0c                 push    0xc
  004229AE:  e8 ad b7 ff ff        call    0x41e160
  004229B3:  50                    push    eax
  004229B4:  e8 a7 29 11 00        call    0x535360
  004229B9:  8b 8e cc 00 00 00     mov     ecx, dword ptr [esi + 0xcc]
  004229BF:  83 c4 08              add     esp, 8
  004229C2:  50                    push    eax
  004229C3:  e8 38 e9 00 00        call    0x431300
  004229C8:  5e                    pop     esi
  004229C9:  81 c4 8c 00 00 00     add     esp, 0x8c
  004229CF:  c3                    ret     

; Function: HUD_sub_00425740
; Address:  0x00425740 - 0x004257C2 (130 bytes)
; Module:   hud.c
; Target:   Porsche.exe (MSVC 6.0 / Win32 PE)
.intel_syntax noprefix
_HUD_sub_00425740:
  00425740:  a1 d4 a8 60 00        mov     eax, dword ptr [0x60a8d4]
  00425745:  53                    push    ebx
  00425746:  56                    push    esi
  00425747:  57                    push    edi
  00425748:  8b 78 04              mov     edi, dword ptr [eax + 4]
  0042574B:  8b 30                 mov     esi, dword ptr [eax]
  0042574D:  2b fe                 sub     edi, esi
  0042574F:  33 f6                 xor     esi, esi
  00425751:  c1 ff 03              sar     edi, 3
  00425754:  85 ff                 test    edi, edi
  00425756:  7e 2b                 jle     0x425783
  00425758:  eb 05                 jmp     0x42575f
  0042575A:  a1 d4 a8 60 00        mov     eax, dword ptr [0x60a8d4]
  0042575F:  8b 00                 mov     eax, dword ptr [eax]
  00425761:  8b 0c f0              mov     ecx, dword ptr [eax + esi*8]
  00425764:  8b 11                 mov     edx, dword ptr [ecx]
  00425766:  ff 52 18              call    dword ptr [edx + 0x18]
  00425769:  85 c0                 test    eax, eax
  0042576B:  74 11                 je      0x42577e
  0042576D:  a1 d4 a8 60 00        mov     eax, dword ptr [0x60a8d4]
  00425772:  6a 00                 push    0
  00425774:  8b 08                 mov     ecx, dword ptr [eax]
  00425776:  8b 0c f1              mov     ecx, dword ptr [ecx + esi*8]
  00425779:  8b 11                 mov     edx, dword ptr [ecx]
  0042577B:  ff 52 14              call    dword ptr [edx + 0x14]
  0042577E:  46                    inc     esi
  0042577F:  3b f7                 cmp     esi, edi
  00425781:  7c d7                 jl      0x42575a
  00425783:  8b 3d a4 a8 60 00     mov     edi, dword ptr [0x60a8a4]
  00425789:  8b 4f 04              mov     ecx, dword ptr [edi + 4]
  0042578C:  8b 1f                 mov     ebx, dword ptr [edi]
  0042578E:  8b d1                 mov     edx, ecx
  00425790:  8b c3                 mov     eax, ebx
  00425792:  2b ca                 sub     ecx, edx
  00425794:  c1 f9 03              sar     ecx, 3
  00425797:  85 c9                 test    ecx, ecx
  00425799:  7e 18                 jle     0x4257b3
  0042579B:  8b f2                 mov     esi, edx
  0042579D:  55                    push    ebp
  0042579E:  2b f3                 sub     esi, ebx
  004257A0:  8b 2c 06              mov     ebp, dword ptr [esi + eax]
  004257A3:  89 28                 mov     dword ptr [eax], ebp
  004257A5:  8b 6c 06 04           mov     ebp, dword ptr [esi + eax + 4]
  004257A9:  89 68 04              mov     dword ptr [eax + 4], ebp
  004257AC:  83 c0 08              add     eax, 8
  004257AF:  49                    dec     ecx
  004257B0:  75 ee                 jne     0x4257a0
  004257B2:  5d                    pop     ebp
  004257B3:  8b 47 04              mov     eax, dword ptr [edi + 4]
  004257B6:  2b d3                 sub     edx, ebx
  004257B8:  c1 fa 03              sar     edx, 3
  004257BB:  c1 e2 03              shl     edx, 3
  004257BE:  2b c2                 sub     eax, edx

; Function: HUD_sub_00427A20
; Address:  0x00427A20 - 0x00427A80 (96 bytes)
; Module:   hud.c
; Target:   Porsche.exe (MSVC 6.0 / Win32 PE)
.intel_syntax noprefix
_HUD_sub_00427A20:
  00427A20:  a1 40 92 65 00        mov     eax, dword ptr [0x659240]
  00427A25:  83 ec 64              sub     esp, 0x64
  00427A28:  8d 4c 24 00           lea     ecx, [esp]
  00427A2C:  56                    push    esi
  00427A2D:  57                    push    edi
  00427A2E:  68 e0 ac 5c 00        push    0x5cace0
  00427A33:  50                    push    eax
  00427A34:  68 c8 ac 5c 00        push    0x5cacc8
  00427A39:  51                    push    ecx
  00427A3A:  e8 90 7a 17 00        call    0x59f4cf
  00427A3F:  8d 54 24 18           lea     edx, [esp + 0x18]
  00427A43:  52                    push    edx
  00427A44:  e8 a7 47 17 00        call    0x59c1f0
  00427A49:  8b f8                 mov     edi, eax
  00427A4B:  8d 44 24 1c           lea     eax, [esp + 0x1c]
  00427A4F:  6a 00                 push    0
  00427A51:  50                    push    eax
  00427A52:  e8 79 43 17 00        call    0x59bdd0
  00427A57:  8b f0                 mov     esi, eax
  00427A59:  57                    push    edi
  00427A5A:  56                    push    esi
  00427A5B:  6a 00                 push    0
  00427A5D:  e8 ae 53 06 00        call    0x48ce10
  00427A62:  56                    push    esi
  00427A63:  e8 e8 8a 10 00        call    0x530550
  00427A68:  83 c4 2c              add     esp, 0x2c
  00427A6B:  5f                    pop     edi
  00427A6C:  5e                    pop     esi
  00427A6D:  83 c4 64              add     esp, 0x64
  00427A70:  c3                    ret     
  00427A71:  90                    nop     
  00427A72:  90                    nop     
  00427A73:  90                    nop     
  00427A74:  90                    nop     
  00427A75:  90                    nop     
  00427A76:  90                    nop     
  00427A77:  90                    nop     
  00427A78:  90                    nop     
  00427A79:  90                    nop     
  00427A7A:  90                    nop     
  00427A7B:  90                    nop     
  00427A7C:  90                    nop     
  00427A7D:  90                    nop     
  00427A7E:  90                    nop     
  00427A7F:  90                    nop     

; Function: HUD_sub_004286A1
; Address:  0x004286A1 - 0x004287F0 (335 bytes)
; Module:   hud.c
; Target:   Porsche.exe (MSVC 6.0 / Win32 PE)
.intel_syntax noprefix
_HUD_sub_004286A1:
  004286A1:  d1 ff                 sar     edi, 1
  004286A3:  03 fb                 add     edi, ebx
  004286A5:  e8 16 7f ff ff        call    0x4205c0
  004286AA:  8b d8                 mov     ebx, eax
  004286AC:  68 0c 01 00 00        push    0x10c
  004286B1:  03 dd                 add     ebx, ebp
  004286B3:  e8 d8 4d 17 00        call    0x59d490
  004286B8:  83 c4 04              add     esp, 4
  004286BB:  85 c0                 test    eax, eax
  004286BD:  74 24                 je      0x4286e3
  004286BF:  8b 4c 24 28           mov     ecx, dword ptr [esp + 0x28]
  004286C3:  8b 54 24 1c           mov     edx, dword ptr [esp + 0x1c]
  004286C7:  6a 00                 push    0
  004286C9:  6a 00                 push    0
  004286CB:  6a 00                 push    0
  004286CD:  6a 00                 push    0
  004286CF:  51                    push    ecx
  004286D0:  52                    push    edx
  004286D1:  53                    push    ebx
  004286D2:  57                    push    edi
  004286D3:  6a 00                 push    0
  004286D5:  68 e0 ac 5c 00        push    0x5cace0
  004286DA:  8b c8                 mov     ecx, eax
  004286DC:  e8 0f a7 ff ff        call    0x422df0
  004286E1:  eb 02                 jmp     0x4286e5
  004286E3:  33 c0                 xor     eax, eax
  004286E5:  6a 34                 push    0x34
  004286E7:  89 86 c4 00 00 00     mov     dword ptr [esi + 0xc4], eax
  004286ED:  33 db                 xor     ebx, ebx
  004286EF:  33 ed                 xor     ebp, ebp
  004286F1:  e8 9a 4d 17 00        call    0x59d490
  004286F6:  8b f8                 mov     edi, eax
  004286F8:  83 c4 04              add     esp, 4
  004286FB:  85 ff                 test    edi, edi
  004286FD:  74 23                 je      0x428722
  004286FF:  55                    push    ebp
  00428700:  55                    push    ebp
  00428701:  55                    push    ebp
  00428702:  33 c0                 xor     eax, eax
  00428704:  53                    push    ebx
  00428705:  50                    push    eax
  00428706:  50                    push    eax
  00428707:  e8 84 7d ff ff        call    0x420490
  0042870C:  50                    push    eax
  0042870D:  e8 9e 7d ff ff        call    0x4204b0
  00428712:  50                    push    eax
  00428713:  e8 c8 7e ff ff        call    0x4205e0
  00428718:  50                    push    eax
  00428719:  8b cf                 mov     ecx, edi
  0042871B:  e8 00 88 00 00        call    0x430f20
  00428720:  eb 02                 jmp     0x428724
  00428722:  33 c0                 xor     eax, eax
  00428724:  89 86 c8 00 00 00     mov     dword ptr [esi + 0xc8], eax
  0042872A:  e8 91 84 ff ff        call    0x420bc0
  0042872F:  52                    push    edx
  00428730:  50                    push    eax
  00428731:  e8 4a 80 ff ff        call    0x420780
  00428736:  83 c4 08              add     esp, 8
  00428739:  e8 82 84 ff ff        call    0x420bc0
  0042873E:  8b da                 mov     ebx, edx
  00428740:  8b f8                 mov     edi, eax
  00428742:  53                    push    ebx
  00428743:  57                    push    edi
  00428744:  8b ce                 mov     ecx, esi
  00428746:  e8 55 be 00 00        call    0x4345a0
  0042874B:  8b c3                 mov     eax, ebx
  0042874D:  8d 4f 02              lea     ecx, [edi + 2]
  00428750:  83 c0 02              add     eax, 2
  00428753:  6a 00                 push    0
  00428755:  50                    push    eax
  00428756:  51                    push    ecx
  00428757:  8b 8e c4 00 00 00     mov     ecx, dword ptr [esi + 0xc4]
  0042875D:  89 7c 24 38           mov     dword ptr [esp + 0x38], edi
  00428761:  e8 8a b3 ff ff        call    0x423af0
  00428766:  e8 a5 82 ff ff        call    0x420a10
  0042876B:  89 44 24 2c           mov     dword ptr [esp + 0x2c], eax
  0042876F:  8d 44 24 14           lea     eax, [esp + 0x14]
  00428773:  8b ea                 mov     ebp, edx
  00428775:  8d 4c 24 18           lea     ecx, [esp + 0x18]
  00428779:  50                    push    eax
  0042877A:  8d 54 24 20           lea     edx, [esp + 0x20]
  0042877E:  51                    push    ecx
  0042877F:  8d 44 24 2c           lea     eax, [esp + 0x2c]
  00428783:  52                    push    edx
  00428784:  50                    push    eax
  00428785:  68 10 47 00 00        push    0x4710
  0042878A:  e8 d1 59 ff ff        call    0x41e160
  0042878F:  50                    push    eax
  00428790:  e8 cb cb 10 00        call    0x535360
  00428795:  8b 8e c8 00 00 00     mov     ecx, dword ptr [esi + 0xc8]
  0042879B:  83 c4 08              add     esp, 8
  0042879E:  50                    push    eax
  0042879F:  e8 ac 8c 00 00        call    0x431450
  004287A4:  89 7c 24 2c           mov     dword ptr [esp + 0x2c], edi
  004287A8:  89 5c 24 30           mov     dword ptr [esp + 0x30], ebx
  004287AC:  e8 ef 7d ff ff        call    0x4205a0
  004287B1:  8b d8                 mov     ebx, eax
  004287B3:  03 df                 add     ebx, edi
  004287B5:  e8 06 7e ff ff        call    0x4205c0
  004287BA:  2b e8                 sub     ebp, eax
  004287BC:  89 6c 24 10           mov     dword ptr [esp + 0x10], ebp
  004287C0:  db 44 24 10           fild    dword ptr [esp + 0x10]
  004287C4:  d8 64 24 14           fsub    dword ptr [esp + 0x14]
  004287C8:  da 44 24 30           fiadd   dword ptr [esp + 0x30]
  004287CC:  e8 d7 6c 17 00        call    0x59f4a8
  004287D1:  8b 8e c8 00 00 00     mov     ecx, dword ptr [esi + 0xc8]
  004287D7:  50                    push    eax
  004287D8:  53                    push    ebx
  004287D9:  8b 11                 mov     edx, dword ptr [ecx]
  004287DB:  ff 52 0c              call    dword ptr [edx + 0xc]
  004287DE:  8b c6                 mov     eax, esi
  004287E0:  5f                    pop     edi
  004287E1:  5e                    pop     esi
  004287E2:  5d                    pop     ebp
  004287E3:  5b                    pop     ebx
  004287E4:  83 c4 24              add     esp, 0x24
  004287E7:  c3                    ret     
  004287E8:  90                    nop     
  004287E9:  90                    nop     
  004287EA:  90                    nop     
  004287EB:  90                    nop     
  004287EC:  90                    nop     
  004287ED:  90                    nop     
  004287EE:  90                    nop     
  004287EF:  90                    nop     

; Function: HUD_sub_00428B42
; Address:  0x00428B42 - 0x00428B89 (71 bytes)
; Module:   hud.c
; Target:   Porsche.exe (MSVC 6.0 / Win32 PE)
.intel_syntax noprefix
_HUD_sub_00428B42:
  00428B42:  d1 ff                 sar     edi, 1
  00428B44:  2b fd                 sub     edi, ebp
  00428B46:  e8 45 49 17 00        call    0x59d490
  00428B4B:  83 c4 04              add     esp, 4
  00428B4E:  85 c0                 test    eax, eax
  00428B50:  74 25                 je      0x428b77
  00428B52:  8b 4c 24 2c           mov     ecx, dword ptr [esp + 0x2c]
  00428B56:  8b 15 18 57 65 00     mov     edx, dword ptr [0x655718]
  00428B5C:  6a 01                 push    1
  00428B5E:  6a 00                 push    0
  00428B60:  6a 00                 push    0
  00428B62:  6a 00                 push    0
  00428B64:  55                    push    ebp
  00428B65:  53                    push    ebx
  00428B66:  57                    push    edi
  00428B67:  51                    push    ecx
  00428B68:  52                    push    edx
  00428B69:  68 48 ad 5c 00        push    0x5cad48
  00428B6E:  8b c8                 mov     ecx, eax
  00428B70:  e8 7b a2 ff ff        call    0x422df0
  00428B75:  eb 02                 jmp     0x428b79
  00428B77:  33 c0                 xor     eax, eax
  00428B79:  89 86 20 01 00 00     mov     dword ptr [esi + 0x120], eax
  00428B7F:  a1 64 76 61 00        mov     eax, dword ptr [0x617664]
  00428B84:  99                    cdq     
  00428B85:  2b c2                 sub     eax, edx

; Function: HUD_sub_00429571
; Address:  0x00429571 - 0x00429970 (1023 bytes)
; Module:   hud.c
; Target:   Porsche.exe (MSVC 6.0 / Win32 PE)
.intel_syntax noprefix
_HUD_sub_00429571:
  00429571:  1f                    pop     ds
  00429572:  03 d0                 add     edx, eax
  00429574:  85 d2                 test    edx, edx
  00429576:  7e 2a                 jle     0x4295a2
  00429578:  8b c6                 mov     eax, esi
  0042957A:  89 54 24 1c           mov     dword ptr [esp + 0x1c], edx
  0042957E:  2b c3                 sub     eax, ebx
  00429580:  89 44 24 14           mov     dword ptr [esp + 0x14], eax
  00429584:  eb 04                 jmp     0x42958a
  00429586:  8b 44 24 14           mov     eax, dword ptr [esp + 0x14]
  0042958A:  03 c5                 add     eax, ebp
  0042958C:  8b cd                 mov     ecx, ebp
  0042958E:  50                    push    eax
  0042958F:  e8 3c 07 00 00        call    0x429cd0
  00429594:  8b 44 24 1c           mov     eax, dword ptr [esp + 0x1c]
  00429598:  83 c5 0c              add     ebp, 0xc
  0042959B:  48                    dec     eax
  0042959C:  89 44 24 1c           mov     dword ptr [esp + 0x1c], eax
  004295A0:  75 e4                 jne     0x429586
  004295A2:  8b 47 04              mov     eax, dword ptr [edi + 4]
  004295A5:  3b e8                 cmp     ebp, eax
  004295A7:  89 44 24 14           mov     dword ptr [esp + 0x14], eax
  004295AB:  74 12                 je      0x4295bf
  004295AD:  8b cd                 mov     ecx, ebp
  004295AF:  e8 3c 04 00 00        call    0x4299f0
  004295B4:  8b 44 24 14           mov     eax, dword ptr [esp + 0x14]
  004295B8:  83 c5 0c              add     ebp, 0xc
  004295BB:  3b e8                 cmp     ebp, eax
  004295BD:  75 ee                 jne     0x4295ad
  004295BF:  2b f3                 sub     esi, ebx
  004295C1:  b8 55 55 55 d5        mov     eax, 0xd5555555
  004295C6:  f7 ee                 imul    esi
  004295C8:  d1 fa                 sar     edx, 1
  004295CA:  8b ca                 mov     ecx, edx
  004295CC:  8b 77 04              mov     esi, dword ptr [edi + 4]
  004295CF:  c1 e9 1f              shr     ecx, 0x1f
  004295D2:  8b 6c 24 2c           mov     ebp, dword ptr [esp + 0x2c]
  004295D6:  03 d1                 add     edx, ecx
  004295D8:  8b cd                 mov     ecx, ebp
  004295DA:  8d 14 52              lea     edx, [edx + edx*2]
  004295DD:  c1 e2 02              shl     edx, 2
  004295E0:  03 f2                 add     esi, edx
  004295E2:  89 77 04              mov     dword ptr [edi + 4], esi
  004295E5:  e8 26 0e 00 00        call    0x42a410
  004295EA:  84 c0                 test    al, al
  004295EC:  0f 85 59 03 00 00     jne     0x42994b
  004295F2:  a1 1c 57 65 00        mov     eax, dword ptr [0x65571c]
  004295F7:  85 c0                 test    eax, eax
  004295F9:  74 1e                 je      0x429619
  004295FB:  8b 0d fc 52 65 00     mov     ecx, dword ptr [0x6552fc]
  00429601:  8b 14 8d 0c 6d 5e 00  mov     edx, dword ptr [ecx*4 + 0x5e6d0c]
  00429608:  39 82 d4 0c 00 00     cmp     dword ptr [edx + 0xcd4], eax
  0042960E:  0f 8e a5 00 00 00     jle     0x4296b9
  00429614:  e9 9b 00 00 00        jmp     0x4296b4
  00429619:  83 3d 04 57 65 00 ff  cmp     dword ptr [0x655704], -1
  00429620:  74 6d                 je      0x42968f
  00429622:  a1 fc 52 65 00        mov     eax, dword ptr [0x6552fc]
  00429627:  8b 0c 85 0c 6d 5e 00  mov     ecx, dword ptr [eax*4 + 0x5e6d0c]
  0042962E:  8b 81 d8 0c 00 00     mov     eax, dword ptr [ecx + 0xcd8]
  00429634:  85 c0                 test    eax, eax
  00429636:  74 52                 je      0x42968a
  00429638:  89 44 24 18           mov     dword ptr [esp + 0x18], eax
  0042963C:  a1 10 57 65 00        mov     eax, dword ptr [0x655710]
  00429641:  83 f8 ff              cmp     eax, -1
  00429644:  74 24                 je      0x42966a
  00429646:  8b 95 40 01 00 00     mov     edx, dword ptr [ebp + 0x140]
  0042964C:  0f af d0              imul    edx, eax
  0042964F:  89 54 24 14           mov     dword ptr [esp + 0x14], edx
  00429653:  db 44 24 14           fild    dword ptr [esp + 0x14]
  00429657:  d8 0d d4 04 5b 00     fmul    dword ptr [0x5b04d4]
  0042965D:  da 44 24 18           fiadd   dword ptr [esp + 0x18]
  00429661:  e8 42 5e 17 00        call    0x59f4a8
  00429666:  89 44 24 18           mov     dword ptr [esp + 0x18], eax
  0042966A:  db 44 24 18           fild    dword ptr [esp + 0x18]
  0042966E:  db 05 04 57 65 00     fild    dword ptr [0x655704]
  00429674:  d8 0d d4 04 5b 00     fmul    dword ptr [0x5b04d4]
  0042967A:  de d9                 fcompp  
  0042967C:  df e0                 fnstsw  ax
  0042967E:  f6 c4 01              test    ah, 1
  00429681:  74 0c                 je      0x42968f
  00429683:  c6 44 24 10 00        mov     byte ptr [esp + 0x10], 0
  00429688:  eb 05                 jmp     0x42968f
  0042968A:  c6 44 24 10 01        mov     byte ptr [esp + 0x10], 1
  0042968F:  6a 00                 push    0
  00429691:  e8 ca bb 00 00        call    0x435260
  00429696:  83 c4 04              add     esp, 4
  00429699:  84 c0                 test    al, al
  0042969B:  74 05                 je      0x4296a2
  0042969D:  c6 44 24 10 00        mov     byte ptr [esp + 0x10], 0
  004296A2:  a1 0c 57 65 00        mov     eax, dword ptr [0x65570c]
  004296A7:  83 f8 ff              cmp     eax, -1
  004296AA:  74 0d                 je      0x4296b9
  004296AC:  39 85 40 01 00 00     cmp     dword ptr [ebp + 0x140], eax
  004296B2:  7e 05                 jle     0x4296b9
  004296B4:  c6 44 24 10 00        mov     byte ptr [esp + 0x10], 0
  004296B9:  e8 f2 e3 ff ff        call    0x427ab0
  004296BE:  83 f8 ff              cmp     eax, -1
  004296C1:  75 0b                 jne     0x4296ce
  004296C3:  8b 44 24 10           mov     eax, dword ptr [esp + 0x10]
  004296C7:  25 ff 00 00 00        and     eax, 0xff
  004296CC:  eb 05                 jmp     0x4296d3
  004296CE:  e8 dd e3 ff ff        call    0x427ab0
  004296D3:  a3 14 57 65 00        mov     dword ptr [0x655714], eax
  004296D8:  e8 23 cf 10 00        call    0x536600
  004296DD:  a1 14 57 65 00        mov     eax, dword ptr [0x655714]
  004296E2:  85 c0                 test    eax, eax
  004296E4:  74 30                 je      0x429716
  004296E6:  33 f6                 xor     esi, esi
  004296E8:  b8 ec 56 65 00        mov     eax, 0x6556ec
  004296ED:  83 38 00              cmp     dword ptr [eax], 0
  004296F0:  7e 01                 jle     0x4296f3
  004296F2:  46                    inc     esi
  004296F3:  83 c0 04              add     eax, 4
  004296F6:  3d f8 56 65 00        cmp     eax, 0x6556f8
  004296FB:  7c f0                 jl      0x4296ed
  004296FD:  e8 fe ce 10 00        call    0x536600
  00429702:  33 d2                 xor     edx, edx
  00429704:  6a 01                 push    1
  00429706:  f7 f6                 div     esi
  00429708:  68 28 ab 5c 00        push    0x5cab28
  0042970D:  8b 34 95 ec 56 65 00  mov     esi, dword ptr [edx*4 + 0x6556ec]
  00429714:  eb 2e                 jmp     0x429744
  00429716:  33 f6                 xor     esi, esi
  00429718:  b8 f8 56 65 00        mov     eax, 0x6556f8
  0042971D:  83 38 00              cmp     dword ptr [eax], 0
  00429720:  7e 01                 jle     0x429723
  00429722:  46                    inc     esi
  00429723:  83 c0 04              add     eax, 4
  00429726:  3d 04 57 65 00        cmp     eax, 0x655704
  0042972B:  7c f0                 jl      0x42971d
  0042972D:  e8 ce ce 10 00        call    0x536600
  00429732:  33 d2                 xor     edx, edx
  00429734:  6a 01                 push    1
  00429736:  f7 f6                 div     esi
  00429738:  68 20 ab 5c 00        push    0x5cab20
  0042973D:  8b 34 95 f8 56 65 00  mov     esi, dword ptr [edx*4 + 0x6556f8]
  00429744:  e8 e7 41 08 00        call    0x4ad930
  00429749:  83 c4 08              add     esp, 8
  0042974C:  56                    push    esi
  0042974D:  e8 0e 4a ff ff        call    0x41e160
  00429752:  50                    push    eax
  00429753:  e8 08 bc 10 00        call    0x535360
  00429758:  8b 0d fc 52 65 00     mov     ecx, dword ptr [0x6552fc]
  0042975E:  8b 14 8d 0c 6d 5e 00  mov     edx, dword ptr [ecx*4 + 0x5e6d0c]
  00429765:  8b 8a 58 05 00 00     mov     ecx, dword ptr [edx + 0x558]
  0042976B:  8d 94 24 bc 00 00 00  lea     edx, [esp + 0xbc]
  00429772:  81 c1 7c 01 00 00     add     ecx, 0x17c
  00429778:  51                    push    ecx
  00429779:  50                    push    eax
  0042977A:  52                    push    edx
  0042977B:  e8 4f 5d 17 00        call    0x59f4cf
  00429780:  8d bc 24 c8 00 00 00  lea     edi, [esp + 0xc8]
  00429787:  83 c9 ff              or      ecx, 0xffffffff
  0042978A:  33 c0                 xor     eax, eax
  0042978C:  83 c4 14              add     esp, 0x14
  0042978F:  f2 ae                 repne scasb al, byte ptr es:[edi]
  00429791:  f7 d1                 not     ecx
  00429793:  49                    dec     ecx
  00429794:  33 f6                 xor     esi, esi
  00429796:  8b d9                 mov     ebx, ecx
  00429798:  33 d2                 xor     edx, edx
  0042979A:  85 db                 test    ebx, ebx
  0042979C:  89 5c 24 18           mov     dword ptr [esp + 0x18], ebx
  004297A0:  89 54 24 10           mov     dword ptr [esp + 0x10], edx
  004297A4:  0f 8e a1 01 00 00     jle     0x42994b
  004297AA:  80 bc 14 b4 00 00 00 20  cmp     byte ptr [esp + edx + 0xb4], 0x20
  004297B2:  75 17                 jne     0x4297cb
  004297B4:  8a 84 14 b5 00 00 00  mov     al, byte ptr [esp + edx + 0xb5]
  004297BB:  42                    inc     edx
  004297BC:  3c 20                 cmp     al, 0x20
  004297BE:  74 f4                 je      0x4297b4
  004297C0:  8d 42 ff              lea     eax, [edx - 1]
  004297C3:  89 54 24 10           mov     dword ptr [esp + 0x10], edx
  004297C7:  89 44 24 14           mov     dword ptr [esp + 0x14], eax
  004297CB:  8b ca                 mov     ecx, edx
  004297CD:  2b ce                 sub     ecx, esi
  004297CF:  83 f9 32              cmp     ecx, 0x32
  004297D2:  7d 0b                 jge     0x4297df
  004297D4:  8d 43 ff              lea     eax, [ebx - 1]
  004297D7:  3b d0                 cmp     edx, eax
  004297D9:  0f 8c 5b 01 00 00     jl      0x42993a
  004297DF:  33 c0                 xor     eax, eax
  004297E1:  4b                    dec     ebx
  004297E2:  b9 20 00 00 00        mov     ecx, 0x20
  004297E7:  8d 7c 24 34           lea     edi, [esp + 0x34]
  004297EB:  3b d3                 cmp     edx, ebx
  004297ED:  f3 ab                 rep stosd dword ptr es:[edi], eax
  004297EF:  75 04                 jne     0x4297f5
  004297F1:  89 54 24 14           mov     dword ptr [esp + 0x14], edx
  004297F5:  8b 7c 24 14           mov     edi, dword ptr [esp + 0x14]
  004297F9:  8d 94 34 b4 00 00 00  lea     edx, [esp + esi + 0xb4]
  00429800:  8b cf                 mov     ecx, edi
  00429802:  8d 44 24 34           lea     eax, [esp + 0x34]
  00429806:  2b ce                 sub     ecx, esi
  00429808:  41                    inc     ecx
  00429809:  51                    push    ecx
  0042980A:  52                    push    edx
  0042980B:  50                    push    eax
  0042980C:  e8 74 6a 17 00        call    0x5a0285
  00429811:  83 c4 0c              add     esp, 0xc
  00429814:  47                    inc     edi
  00429815:  89 7c 24 1c           mov     dword ptr [esp + 0x1c], edi
  00429819:  8d 7c 24 34           lea     edi, [esp + 0x34]
  0042981D:  83 c9 ff              or      ecx, 0xffffffff
  00429820:  33 c0                 xor     eax, eax
  00429822:  33 f6                 xor     esi, esi
  00429824:  f2 ae                 repne scasb al, byte ptr es:[edi]
  00429826:  f7 d1                 not     ecx
  00429828:  49                    dec     ecx
  00429829:  89 74 24 20           mov     dword ptr [esp + 0x20], esi
  0042982D:  89 74 24 24           mov     dword ptr [esp + 0x24], esi
  00429831:  89 74 24 28           mov     dword ptr [esp + 0x28], esi
  00429835:  8d 5c 0c 34           lea     ebx, [esp + ecx + 0x34]
  00429839:  8d 4c 24 34           lea     ecx, [esp + 0x34]
  0042983D:  8b fb                 mov     edi, ebx
  0042983F:  2b f9                 sub     edi, ecx
  00429841:  8d 6f 01              lea     ebp, [edi + 1]
  00429844:  83 fd fe              cmp     ebp, -2
  00429847:  77 1f                 ja      0x429868
  00429849:  85 ed                 test    ebp, ebp
  0042984B:  74 0d                 je      0x42985a
  0042984D:  6a 00                 push    0
  0042984F:  55                    push    ebp
  00429850:  e8 7b 79 ff ff        call    0x4211d0
  00429855:  83 c4 08              add     esp, 8
  00429858:  8b f0                 mov     esi, eax
  0042985A:  03 ee                 add     ebp, esi
  0042985C:  89 74 24 20           mov     dword ptr [esp + 0x20], esi
  00429860:  89 74 24 24           mov     dword ptr [esp + 0x24], esi
  00429864:  89 6c 24 28           mov     dword ptr [esp + 0x28], ebp
  00429868:  8d 54 24 34           lea     edx, [esp + 0x34]
  0042986C:  57                    push    edi
  0042986D:  52                    push    edx
  0042986E:  56                    push    esi
  0042986F:  e8 dc 66 17 00        call    0x59ff50
  00429874:  8b 4c 24 38           mov     ecx, dword ptr [esp + 0x38]
  00429878:  8d 44 24 40           lea     eax, [esp + 0x40]
  0042987C:  2b f0                 sub     esi, eax
  0042987E:  83 c4 0c              add     esp, 0xc
  00429881:  03 f3                 add     esi, ebx
  00429883:  89 74 24 24           mov     dword ptr [esp + 0x24], esi
  00429887:  c6 06 00              mov     byte ptr [esi], 0
  0042988A:  8b b1 28 01 00 00     mov     esi, dword ptr [ecx + 0x128]
  00429890:  8b 7e 04              mov     edi, dword ptr [esi + 4]
  00429893:  8b 46 08              mov     eax, dword ptr [esi + 8]
  00429896:  3b f8                 cmp     edi, eax
  00429898:  74 33                 je      0x4298cd
  0042989A:  33 db                 xor     ebx, ebx
  0042989C:  3b fb                 cmp     edi, ebx
  0042989E:  74 27                 je      0x4298c7
  004298A0:  8d 54 24 33           lea     edx, [esp + 0x33]
  004298A4:  8d 4c 24 20           lea     ecx, [esp + 0x20]
  004298A8:  52                    push    edx
  004298A9:  e8 32 34 17 00        call    0x59cce0
  004298AE:  89 1f                 mov     dword ptr [edi], ebx
  004298B0:  89 5f 04              mov     dword ptr [edi + 4], ebx
  004298B3:  89 5f 08              mov     dword ptr [edi + 8], ebx
  004298B6:  8b 44 24 24           mov     eax, dword ptr [esp + 0x24]
  004298BA:  8b 4c 24 20           mov     ecx, dword ptr [esp + 0x20]
  004298BE:  50                    push    eax
  004298BF:  51                    push    ecx
  004298C0:  8b cf                 mov     ecx, edi
  004298C2:  e8 c9 00 00 00        call    0x429990
  004298C7:  83 46 04 0c           add     dword ptr [esi + 4], 0xc
  004298CB:  eb 0d                 jmp     0x4298da
  004298CD:  8d 54 24 20           lea     edx, [esp + 0x20]
  004298D1:  8b ce                 mov     ecx, esi
  004298D3:  52                    push    edx
  004298D4:  57                    push    edi
  004298D5:  e8 76 01 00 00        call    0x429a50
  004298DA:  8b 74 24 28           mov     esi, dword ptr [esp + 0x28]
  004298DE:  8b 44 24 20           mov     eax, dword ptr [esp + 0x20]
  004298E2:  2b f0                 sub     esi, eax
  004298E4:  8b d8                 mov     ebx, eax
  004298E6:  85 c0                 test    eax, eax
  004298E8:  74 44                 je      0x42992e
  004298EA:  85 f6                 test    esi, esi
  004298EC:  74 40                 je      0x42992e
  004298EE:  8b 0d d0 2e 5e 00     mov     ecx, dword ptr [0x5e2ed0]
  004298F4:  81 fe 00 01 00 00     cmp     esi, 0x100
  004298FA:  8d 79 28              lea     edi, [ecx + 0x28]
  004298FD:  76 0b                 jbe     0x42990a
  004298FF:  50                    push    eax
  00429900:  e8 cb 38 17 00        call    0x59d1d0
  00429905:  83 c4 04              add     esp, 4
  00429908:  eb 24                 jmp     0x42992e
  0042990A:  8b 17                 mov     edx, dword ptr [edi]
  0042990C:  52                    push    edx
  0042990D:  e8 5e 6f 10 00        call    0x530870
  00429912:  8d 46 ff              lea     eax, [esi - 1]
  00429915:  c1 e8 03              shr     eax, 3
  00429918:  8b 4c 87 0c           mov     ecx, dword ptr [edi + eax*4 + 0xc]
  0042991C:  89 4b 04              mov     dword ptr [ebx + 4], ecx
  0042991F:  89 5c 87 0c           mov     dword ptr [edi + eax*4 + 0xc], ebx
  00429923:  8b 17                 mov     edx, dword ptr [edi]
  00429925:  52                    push    edx
  00429926:  e8 55 6f 10 00        call    0x530880
  0042992B:  83 c4 08              add     esp, 8
  0042992E:  8b 5c 24 18           mov     ebx, dword ptr [esp + 0x18]
  00429932:  8b 74 24 1c           mov     esi, dword ptr [esp + 0x1c]
  00429936:  8b 54 24 10           mov     edx, dword ptr [esp + 0x10]
  0042993A:  42                    inc     edx
  0042993B:  3b d3                 cmp     edx, ebx
  0042993D:  89 54 24 10           mov     dword ptr [esp + 0x10], edx
  00429941:  0f 8c 63 fe ff ff     jl      0x4297aa
  00429947:  8b 6c 24 2c           mov     ebp, dword ptr [esp + 0x2c]
  0042994B:  8b 84 24 38 03 00 00  mov     eax, dword ptr [esp + 0x338]
  00429952:  8b cd                 mov     ecx, ebp
  00429954:  50                    push    eax
  00429955:  e8 86 14 ff ff        call    0x41ade0
  0042995A:  5f                    pop     edi
  0042995B:  5e                    pop     esi
  0042995C:  5d                    pop     ebp
  0042995D:  5b                    pop     ebx
  0042995E:  81 c4 24 03 00 00     add     esp, 0x324
  00429964:  c2 04 00              ret     4
  00429967:  90                    nop     
  00429968:  90                    nop     
  00429969:  90                    nop     
  0042996A:  90                    nop     
  0042996B:  90                    nop     
  0042996C:  90                    nop     
  0042996D:  90                    nop     
  0042996E:  90                    nop     
  0042996F:  90                    nop     

; Function: HUD_sub_0042AB23
; Address:  0x0042AB23 - 0x0042AE40 (797 bytes)
; Module:   hud.c
; Target:   Porsche.exe (MSVC 6.0 / Win32 PE)
.intel_syntax noprefix
_HUD_sub_0042AB23:
  0042AB23:  02 74 0e 03           add     dh, byte ptr [esi + ecx + 3]
  0042AB27:  c0 85 c0 89 44 24 1c  rol     byte ptr [ebp + 0x244489c0], 0x1c
  0042AB2E:  75 10                 jne     0x42ab40
  0042AB30:  33 db                 xor     ebx, ebx
  0042AB32:  eb 20                 jmp     0x42ab54
  0042AB34:  c7 44 24 1c 01 00 00 00  mov     dword ptr [esp + 0x1c], 1
  0042AB3C:  8b 44 24 1c           mov     eax, dword ptr [esp + 0x1c]
  0042AB40:  8d 14 85 00 00 00 00  lea     edx, [eax*4]
  0042AB47:  6a 00                 push    0
  0042AB49:  52                    push    edx
  0042AB4A:  e8 81 66 ff ff        call    0x4211d0
  0042AB4F:  83 c4 08              add     esp, 8
  0042AB52:  8b d8                 mov     ebx, eax
  0042AB54:  8b 4c 24 2c           mov     ecx, dword ptr [esp + 0x2c]
  0042AB58:  8b 06                 mov     eax, dword ptr [esi]
  0042AB5A:  51                    push    ecx
  0042AB5B:  53                    push    ebx
  0042AB5C:  55                    push    ebp
  0042AB5D:  50                    push    eax
  0042AB5E:  e8 dd b1 04 00        call    0x475d40
  0042AB63:  8d 54 24 38           lea     edx, [esp + 0x38]
  0042AB67:  8b f8                 mov     edi, eax
  0042AB69:  52                    push    edx
  0042AB6A:  57                    push    edi
  0042AB6B:  e8 10 54 0d 00        call    0x4fff80
  0042AB70:  8b 4c 24 44           mov     ecx, dword ptr [esp + 0x44]
  0042AB74:  8b 46 04              mov     eax, dword ptr [esi + 4]
  0042AB77:  83 c7 04              add     edi, 4
  0042AB7A:  51                    push    ecx
  0042AB7B:  57                    push    edi
  0042AB7C:  50                    push    eax
  0042AB7D:  55                    push    ebp
  0042AB7E:  e8 bd b1 04 00        call    0x475d40
  0042AB83:  8b 0e                 mov     ecx, dword ptr [esi]
  0042AB85:  8b 56 04              mov     edx, dword ptr [esi + 4]
  0042AB88:  8b f8                 mov     edi, eax
  0042AB8A:  8b 46 08              mov     eax, dword ptr [esi + 8]
  0042AB8D:  2b c1                 sub     eax, ecx
  0042AB8F:  83 c4 28              add     esp, 0x28
  0042AB92:  89 54 24 2c           mov     dword ptr [esp + 0x2c], edx
  0042AB96:  89 4c 24 2c           mov     dword ptr [esp + 0x2c], ecx
  0042AB9A:  c1 f8 02              sar     eax, 2
  0042AB9D:  74 0f                 je      0x42abae
  0042AB9F:  c1 e0 02              shl     eax, 2
  0042ABA2:  6a 00                 push    0
  0042ABA4:  50                    push    eax
  0042ABA5:  51                    push    ecx
  0042ABA6:  e8 25 8c ff ff        call    0x4237d0
  0042ABAB:  83 c4 0c              add     esp, 0xc
  0042ABAE:  8b 4c 24 1c           mov     ecx, dword ptr [esp + 0x1c]
  0042ABB2:  89 1e                 mov     dword ptr [esi], ebx
  0042ABB4:  89 7e 04              mov     dword ptr [esi + 4], edi
  0042ABB7:  8d 14 8b              lea     edx, [ebx + ecx*4]
  0042ABBA:  8b 5c 24 20           mov     ebx, dword ptr [esp + 0x20]
  0042ABBE:  89 56 08              mov     dword ptr [esi + 8], edx
  0042ABC1:  8b 44 24 14           mov     eax, dword ptr [esp + 0x14]
  0042ABC5:  8b 8b 54 02 00 00     mov     ecx, dword ptr [ebx + 0x254]
  0042ABCB:  40                    inc     eax
  0042ABCC:  3b c1                 cmp     eax, ecx
  0042ABCE:  89 44 24 14           mov     dword ptr [esp + 0x14], eax
  0042ABD2:  0f 8c 38 fd ff ff     jl      0x42a910
  0042ABD8:  e8 e3 5c ff ff        call    0x4208c0
  0042ABDD:  6a 34                 push    0x34
  0042ABDF:  8b e8                 mov     ebp, eax
  0042ABE1:  89 54 24 44           mov     dword ptr [esp + 0x44], edx
  0042ABE5:  33 f6                 xor     esi, esi
  0042ABE7:  33 ff                 xor     edi, edi
  0042ABE9:  e8 a2 28 17 00        call    0x59d490
  0042ABEE:  83 c4 04              add     esp, 4
  0042ABF1:  89 44 24 28           mov     dword ptr [esp + 0x28], eax
  0042ABF5:  85 c0                 test    eax, eax
  0042ABF7:  74 27                 je      0x42ac20
  0042ABF9:  8b 44 24 40           mov     eax, dword ptr [esp + 0x40]
  0042ABFD:  57                    push    edi
  0042ABFE:  57                    push    edi
  0042ABFF:  50                    push    eax
  0042AC00:  55                    push    ebp
  0042AC01:  57                    push    edi
  0042AC02:  56                    push    esi
  0042AC03:  e8 88 58 ff ff        call    0x420490
  0042AC08:  50                    push    eax
  0042AC09:  e8 a2 58 ff ff        call    0x4204b0
  0042AC0E:  50                    push    eax
  0042AC0F:  e8 cc 59 ff ff        call    0x4205e0
  0042AC14:  8b 4c 24 48           mov     ecx, dword ptr [esp + 0x48]
  0042AC18:  50                    push    eax
  0042AC19:  e8 02 63 00 00        call    0x430f20
  0042AC1E:  eb 02                 jmp     0x42ac22
  0042AC20:  33 c0                 xor     eax, eax
  0042AC22:  6a 34                 push    0x34
  0042AC24:  89 83 0c 01 00 00     mov     dword ptr [ebx + 0x10c], eax
  0042AC2A:  e8 61 28 17 00        call    0x59d490
  0042AC2F:  83 c4 04              add     esp, 4
  0042AC32:  89 44 24 28           mov     dword ptr [esp + 0x28], eax
  0042AC36:  85 c0                 test    eax, eax
  0042AC38:  74 29                 je      0x42ac63
  0042AC3A:  8b 4c 24 40           mov     ecx, dword ptr [esp + 0x40]
  0042AC3E:  6a 00                 push    0
  0042AC40:  6a 01                 push    1
  0042AC42:  51                    push    ecx
  0042AC43:  55                    push    ebp
  0042AC44:  57                    push    edi
  0042AC45:  56                    push    esi
  0042AC46:  e8 45 58 ff ff        call    0x420490
  0042AC4B:  50                    push    eax
  0042AC4C:  e8 9f 58 ff ff        call    0x4204f0
  0042AC51:  50                    push    eax
  0042AC52:  e8 a9 59 ff ff        call    0x420600
  0042AC57:  8b 4c 24 48           mov     ecx, dword ptr [esp + 0x48]
  0042AC5B:  50                    push    eax
  0042AC5C:  e8 bf 62 00 00        call    0x430f20
  0042AC61:  eb 02                 jmp     0x42ac65
  0042AC63:  33 c0                 xor     eax, eax
  0042AC65:  6a 34                 push    0x34
  0042AC67:  89 83 18 01 00 00     mov     dword ptr [ebx + 0x118], eax
  0042AC6D:  e8 1e 28 17 00        call    0x59d490
  0042AC72:  83 c4 04              add     esp, 4
  0042AC75:  89 44 24 28           mov     dword ptr [esp + 0x28], eax
  0042AC79:  85 c0                 test    eax, eax
  0042AC7B:  74 29                 je      0x42aca6
  0042AC7D:  8b 54 24 40           mov     edx, dword ptr [esp + 0x40]
  0042AC81:  6a 00                 push    0
  0042AC83:  6a 00                 push    0
  0042AC85:  52                    push    edx
  0042AC86:  55                    push    ebp
  0042AC87:  57                    push    edi
  0042AC88:  56                    push    esi
  0042AC89:  e8 02 58 ff ff        call    0x420490
  0042AC8E:  50                    push    eax
  0042AC8F:  e8 5c 58 ff ff        call    0x4204f0
  0042AC94:  50                    push    eax
  0042AC95:  e8 46 59 ff ff        call    0x4205e0
  0042AC9A:  8b 4c 24 48           mov     ecx, dword ptr [esp + 0x48]
  0042AC9E:  50                    push    eax
  0042AC9F:  e8 7c 62 00 00        call    0x430f20
  0042ACA4:  eb 02                 jmp     0x42aca8
  0042ACA6:  33 c0                 xor     eax, eax
  0042ACA8:  6a 34                 push    0x34
  0042ACAA:  89 83 10 01 00 00     mov     dword ptr [ebx + 0x110], eax
  0042ACB0:  e8 db 27 17 00        call    0x59d490
  0042ACB5:  83 c4 04              add     esp, 4
  0042ACB8:  89 44 24 28           mov     dword ptr [esp + 0x28], eax
  0042ACBC:  85 c0                 test    eax, eax
  0042ACBE:  74 29                 je      0x42ace9
  0042ACC0:  8b 44 24 40           mov     eax, dword ptr [esp + 0x40]
  0042ACC4:  6a 00                 push    0
  0042ACC6:  6a 00                 push    0
  0042ACC8:  50                    push    eax
  0042ACC9:  55                    push    ebp
  0042ACCA:  57                    push    edi
  0042ACCB:  56                    push    esi
  0042ACCC:  e8 bf 57 ff ff        call    0x420490
  0042ACD1:  50                    push    eax
  0042ACD2:  e8 d9 57 ff ff        call    0x4204b0
  0042ACD7:  50                    push    eax
  0042ACD8:  e8 23 59 ff ff        call    0x420600
  0042ACDD:  8b 4c 24 48           mov     ecx, dword ptr [esp + 0x48]
  0042ACE1:  50                    push    eax
  0042ACE2:  e8 39 62 00 00        call    0x430f20
  0042ACE7:  eb 02                 jmp     0x42aceb
  0042ACE9:  33 c0                 xor     eax, eax
  0042ACEB:  68 0c 01 00 00        push    0x10c
  0042ACF0:  89 83 14 01 00 00     mov     dword ptr [ebx + 0x114], eax
  0042ACF6:  e8 95 27 17 00        call    0x59d490
  0042ACFB:  83 c4 04              add     esp, 4
  0042ACFE:  85 c0                 test    eax, eax
  0042AD00:  74 28                 je      0x42ad2a
  0042AD02:  8b 0d 7c 0d 5b 00     mov     ecx, dword ptr [0x5b0d7c]
  0042AD08:  8b 15 78 0d 5b 00     mov     edx, dword ptr [0x5b0d78]
  0042AD0E:  6a 00                 push    0
  0042AD10:  6a 00                 push    0
  0042AD12:  6a 01                 push    1
  0042AD14:  6a 00                 push    0
  0042AD16:  51                    push    ecx
  0042AD17:  52                    push    edx
  0042AD18:  57                    push    edi
  0042AD19:  56                    push    esi
  0042AD1A:  6a 00                 push    0
  0042AD1C:  68 c4 ad 5c 00        push    0x5cadc4
  0042AD21:  8b c8                 mov     ecx, eax
  0042AD23:  e8 c8 80 ff ff        call    0x422df0
  0042AD28:  eb 02                 jmp     0x42ad2c
  0042AD2A:  33 c0                 xor     eax, eax
  0042AD2C:  89 83 50 02 00 00     mov     dword ptr [ebx + 0x250], eax
  0042AD32:  e8 49 5e ff ff        call    0x420b80
  0042AD37:  52                    push    edx
  0042AD38:  50                    push    eax
  0042AD39:  8b cb                 mov     ecx, ebx
  0042AD3B:  e8 70 09 00 00        call    0x42b6b0
  0042AD40:  a1 c8 69 5e 00        mov     eax, dword ptr [0x5e69c8]
  0042AD45:  c7 44 24 14 00 00 00 00  mov     dword ptr [esp + 0x14], 0
  0042AD4D:  85 c0                 test    eax, eax
  0042AD4F:  0f 8e d4 00 00 00     jle     0x42ae29
  0042AD55:  c7 44 24 18 0c 6d 5e 00  mov     dword ptr [esp + 0x18], 0x5e6d0c
  0042AD5D:  8d ab 83 01 00 00     lea     ebp, [ebx + 0x183]
  0042AD63:  8b 44 24 18           mov     eax, dword ptr [esp + 0x18]
  0042AD67:  c6 44 24 13 00        mov     byte ptr [esp + 0x13], 0
  0042AD6C:  8b 08                 mov     ecx, dword ptr [eax]
  0042AD6E:  33 c0                 xor     eax, eax
  0042AD70:  8b b9 58 05 00 00     mov     edi, dword ptr [ecx + 0x558]
  0042AD76:  83 c9 ff              or      ecx, 0xffffffff
  0042AD79:  81 c7 7c 01 00 00     add     edi, 0x17c
  0042AD7F:  f2 ae                 repne scasb al, byte ptr es:[edi]
  0042AD81:  f7 d1                 not     ecx
  0042AD83:  49                    dec     ecx
  0042AD84:  8b f1                 mov     esi, ecx
  0042AD86:  85 f6                 test    esi, esi
  0042AD88:  7e 6c                 jle     0x42adf6
  0042AD8A:  8b 54 24 18           mov     edx, dword ptr [esp + 0x18]
  0042AD8E:  56                    push    esi
  0042AD8F:  8b 02                 mov     eax, dword ptr [edx]
  0042AD91:  8b 88 58 05 00 00     mov     ecx, dword ptr [eax + 0x558]
  0042AD97:  81 c1 7c 01 00 00     add     ecx, 0x17c
  0042AD9D:  51                    push    ecx
  0042AD9E:  55                    push    ebp
  0042AD9F:  e8 e1 54 17 00        call    0x5a0285
  0042ADA4:  83 c4 0c              add     esp, 0xc
  0042ADA7:  8d 54 24 2c           lea     edx, [esp + 0x2c]
  0042ADAB:  8d 44 24 28           lea     eax, [esp + 0x28]
  0042ADAF:  c6 04 2e 00           mov     byte ptr [esi + ebp], 0
  0042ADB3:  52                    push    edx
  0042ADB4:  50                    push    eax
  0042ADB5:  8b 83 04 01 00 00     mov     eax, dword ptr [ebx + 0x104]
  0042ADBB:  8d 4c 24 2c           lea     ecx, [esp + 0x2c]
  0042ADBF:  51                    push    ecx
  0042ADC0:  8d 54 24 2c           lea     edx, [esp + 0x2c]
  0042ADC4:  8b 08                 mov     ecx, dword ptr [eax]
  0042ADC6:  52                    push    edx
  0042ADC7:  55                    push    ebp
  0042ADC8:  8b 09                 mov     ecx, dword ptr [ecx]
  0042ADCA:  e8 81 66 00 00        call    0x431450
  0042ADCF:  d9 44 24 28           fld     dword ptr [esp + 0x28]
  0042ADD3:  d8 1d 94 0d 5b 00     fcomp   dword ptr [0x5b0d94]
  0042ADD9:  df e0                 fnstsw  ax
  0042ADDB:  f6 c4 41              test    ah, 0x41
  0042ADDE:  74 07                 je      0x42ade7
  0042ADE0:  c6 44 24 13 01        mov     byte ptr [esp + 0x13], 1
  0042ADE5:  eb 01                 jmp     0x42ade8
  0042ADE7:  4e                    dec     esi
  0042ADE8:  85 f6                 test    esi, esi
  0042ADEA:  74 0a                 je      0x42adf6
  0042ADEC:  8a 44 24 13           mov     al, byte ptr [esp + 0x13]
  0042ADF0:  84 c0                 test    al, al
  0042ADF2:  74 96                 je      0x42ad8a
  0042ADF4:  eb 0e                 jmp     0x42ae04
  0042ADF6:  68 c0 ad 5c 00        push    0x5cadc0
  0042ADFB:  55                    push    ebp
  0042ADFC:  e8 ce 46 17 00        call    0x59f4cf
  0042AE01:  83 c4 08              add     esp, 8
  0042AE04:  8b 44 24 14           mov     eax, dword ptr [esp + 0x14]
  0042AE08:  8b 74 24 18           mov     esi, dword ptr [esp + 0x18]
  0042AE0C:  8b 0d c8 69 5e 00     mov     ecx, dword ptr [0x5e69c8]
  0042AE12:  40                    inc     eax
  0042AE13:  83 c6 04              add     esi, 4
  0042AE16:  83 c5 19              add     ebp, 0x19
  0042AE19:  3b c1                 cmp     eax, ecx
  0042AE1B:  89 44 24 14           mov     dword ptr [esp + 0x14], eax
  0042AE1F:  89 74 24 18           mov     dword ptr [esp + 0x18], esi
  0042AE23:  0f 8c 3a ff ff ff     jl      0x42ad63
  0042AE29:  5f                    pop     edi
  0042AE2A:  5e                    pop     esi
  0042AE2B:  8b c3                 mov     eax, ebx
  0042AE2D:  5d                    pop     ebp
  0042AE2E:  5b                    pop     ebx
  0042AE2F:  83 c4 3c              add     esp, 0x3c
  0042AE32:  c3                    ret     
  0042AE33:  90                    nop     
  0042AE34:  90                    nop     
  0042AE35:  90                    nop     
  0042AE36:  90                    nop     
  0042AE37:  90                    nop     
  0042AE38:  90                    nop     
  0042AE39:  90                    nop     
  0042AE3A:  90                    nop     
  0042AE3B:  90                    nop     
  0042AE3C:  90                    nop     
  0042AE3D:  90                    nop     
  0042AE3E:  90                    nop     
  0042AE3F:  90                    nop     

; Function: HUD_sub_0042B37E
; Address:  0x0042B37E - 0x0042B5B6 (568 bytes)
; Module:   hud.c
; Target:   Porsche.exe (MSVC 6.0 / Win32 PE)
.intel_syntax noprefix
_HUD_sub_0042B37E:
  0042B37E:  c1 e8 1f              shr     eax, 0x1f
  0042B381:  03 d0                 add     edx, eax
  0042B383:  57                    push    edi
  0042B384:  52                    push    edx
  0042B385:  e8 32 4b 17 00        call    0x59febc
  0042B38A:  eb 25                 jmp     0x42b3b1
  0042B38C:  8b b8 54 0b 00 00     mov     edi, dword ptr [eax + 0xb54]
  0042B392:  2b 7d dc              sub     edi, dword ptr [ebp - 0x24]
  0042B395:  83 fa 03              cmp     edx, 3
  0042B398:  74 2c                 je      0x42b3c6
  0042B39A:  83 f9 02              cmp     ecx, 2
  0042B39D:  75 54                 jne     0x42b3f3
  0042B39F:  8b 7d fc              mov     edi, dword ptr [ebp - 4]
  0042B3A2:  8b 80 24 0b 00 00     mov     eax, dword ptr [eax + 0xb24]
  0042B3A8:  6a 00                 push    0
  0042B3AA:  57                    push    edi
  0042B3AB:  50                    push    eax
  0042B3AC:  e8 ef a5 00 00        call    0x4359a0
  0042B3B1:  83 c4 0c              add     esp, 0xc
  0042B3B4:  68 00 00 80 3f        push    0x3f800000
  0042B3B9:  68 00 00 80 3f        push    0x3f800000
  0042B3BE:  6a 00                 push    0
  0042B3C0:  57                    push    edi
  0042B3C1:  e9 5b 01 00 00        jmp     0x42b521
  0042B3C6:  8b 45 f8              mov     eax, dword ptr [ebp - 8]
  0042B3C9:  50                    push    eax
  0042B3CA:  e8 81 23 06 00        call    0x48d750
  0042B3CF:  83 c4 04              add     esp, 4
  0042B3D2:  85 c0                 test    eax, eax
  0042B3D4:  7e 1d                 jle     0x42b3f3
  0042B3D6:  8b 4d f8              mov     ecx, dword ptr [ebp - 8]
  0042B3D9:  51                    push    ecx
  0042B3DA:  e8 f1 22 06 00        call    0x48d6d0
  0042B3DF:  8b 7d fc              mov     edi, dword ptr [ebp - 4]
  0042B3E2:  6a 00                 push    0
  0042B3E4:  57                    push    edi
  0042B3E5:  50                    push    eax
  0042B3E6:  e8 b5 a5 00 00        call    0x4359a0
  0042B3EB:  83 c4 10              add     esp, 0x10
  0042B3EE:  e9 01 01 00 00        jmp     0x42b4f4
  0042B3F3:  a1 b4 5c 65 00        mov     eax, dword ptr [0x655cb4]
  0042B3F8:  83 f8 01              cmp     eax, 1
  0042B3FB:  75 54                 jne     0x42b451
  0042B3FD:  85 ff                 test    edi, edi
  0042B3FF:  74 2f                 je      0x42b430
  0042B401:  8b 4d fc              mov     ecx, dword ptr [ebp - 4]
  0042B404:  6a 0a                 push    0xa
  0042B406:  51                    push    ecx
  0042B407:  57                    push    edi
  0042B408:  e8 af 4a 17 00        call    0x59febc
  0042B40D:  8b 83 08 01 00 00     mov     eax, dword ptr [ebx + 0x108]
  0042B413:  8b 55 fc              mov     edx, dword ptr [ebp - 4]
  0042B416:  83 c4 0c              add     esp, 0xc
  0042B419:  8b 08                 mov     ecx, dword ptr [eax]
  0042B41B:  68 00 00 80 3f        push    0x3f800000
  0042B420:  68 00 00 80 3f        push    0x3f800000
  0042B425:  8b 0c b1              mov     ecx, dword ptr [ecx + esi*4]
  0042B428:  6a 00                 push    0
  0042B42A:  52                    push    edx
  0042B42B:  e9 fc 00 00 00        jmp     0x42b52c
  0042B430:  8b 93 08 01 00 00     mov     edx, dword ptr [ebx + 0x108]
  0042B436:  68 00 00 80 3f        push    0x3f800000
  0042B43B:  68 00 00 80 3f        push    0x3f800000
  0042B440:  6a 00                 push    0
  0042B442:  8b 02                 mov     eax, dword ptr [edx]
  0042B444:  68 e4 ad 5c 00        push    0x5cade4
  0042B449:  8b 0c b0              mov     ecx, dword ptr [eax + esi*4]
  0042B44C:  e9 db 00 00 00        jmp     0x42b52c
  0042B451:  83 f8 02              cmp     eax, 2
  0042B454:  0f 85 d7 00 00 00     jne     0x42b531
  0042B45A:  8b 0d fc 52 65 00     mov     ecx, dword ptr [0x6552fc]
  0042B460:  85 ff                 test    edi, edi
  0042B462:  8b 14 8d 0c 6d 5e 00  mov     edx, dword ptr [ecx*4 + 0x5e6d0c]
  0042B469:  8b 4d f4              mov     ecx, dword ptr [ebp - 0xc]
  0042B46C:  8b 82 5c 03 00 00     mov     eax, dword ptr [edx + 0x35c]
  0042B472:  8b 11                 mov     edx, dword ptr [ecx]
  0042B474:  89 45 f0              mov     dword ptr [ebp - 0x10], eax
  0042B477:  8b 82 5c 03 00 00     mov     eax, dword ptr [edx + 0x35c]
  0042B47D:  89 45 ec              mov     dword ptr [ebp - 0x14], eax
  0042B480:  7e 1c                 jle     0x42b49e
  0042B482:  d9 45 ec              fld     dword ptr [ebp - 0x14]
  0042B485:  d8 0d e0 03 5b 00     fmul    dword ptr [0x5b03e0]
  0042B48B:  d9 45 f0              fld     dword ptr [ebp - 0x10]
  0042B48E:  d8 d9                 fcomp   st(1)
  0042B490:  df e0                 fnstsw  ax
  0042B492:  f6 c4 41              test    ah, 0x41
  0042B495:  75 21                 jne     0x42b4b8
  0042B497:  dd d8                 fstp    st(0)
  0042B499:  d9 45 f0              fld     dword ptr [ebp - 0x10]
  0042B49C:  eb 1a                 jmp     0x42b4b8
  0042B49E:  d9 45 f0              fld     dword ptr [ebp - 0x10]
  0042B4A1:  d8 0d e0 03 5b 00     fmul    dword ptr [0x5b03e0]
  0042B4A7:  d9 45 ec              fld     dword ptr [ebp - 0x14]
  0042B4AA:  d8 d9                 fcomp   st(1)
  0042B4AC:  df e0                 fnstsw  ax
  0042B4AE:  f6 c4 41              test    ah, 0x41
  0042B4B1:  75 05                 jne     0x42b4b8
  0042B4B3:  dd d8                 fstp    st(0)
  0042B4B5:  d9 45 ec              fld     dword ptr [ebp - 0x14]
  0042B4B8:  d9 45 f0              fld     dword ptr [ebp - 0x10]
  0042B4BB:  d8 1d e8 0d 5b 00     fcomp   dword ptr [0x5b0de8]
  0042B4C1:  df e0                 fnstsw  ax
  0042B4C3:  f6 c4 41              test    ah, 0x41
  0042B4C6:  75 46                 jne     0x42b50e
  0042B4C8:  85 ff                 test    edi, edi
  0042B4CA:  74 42                 je      0x42b50e
  0042B4CC:  c1 e7 06              shl     edi, 6
  0042B4CF:  89 7d e0              mov     dword ptr [ebp - 0x20], edi
  0042B4D2:  db 45 e0              fild    dword ptr [ebp - 0x20]
  0042B4D5:  d8 f1                 fdiv    st(1)
  0042B4D7:  d9 5d e0              fstp    dword ptr [ebp - 0x20]
  0042B4DA:  dd d8                 fstp    st(0)
  0042B4DC:  d9 45 e0              fld     dword ptr [ebp - 0x20]
  0042B4DF:  db 5d d8              fistp   dword ptr [ebp - 0x28]
  0042B4E2:  8b 7d fc              mov     edi, dword ptr [ebp - 4]
  0042B4E5:  8b 4d d8              mov     ecx, dword ptr [ebp - 0x28]
  0042B4E8:  6a 01                 push    1
  0042B4EA:  57                    push    edi
  0042B4EB:  51                    push    ecx
  0042B4EC:  e8 af a4 00 00        call    0x4359a0
  0042B4F1:  83 c4 0c              add     esp, 0xc
  0042B4F4:  8b 93 08 01 00 00     mov     edx, dword ptr [ebx + 0x108]
  0042B4FA:  68 00 00 80 3f        push    0x3f800000
  0042B4FF:  68 00 00 80 3f        push    0x3f800000
  0042B504:  6a 00                 push    0
  0042B506:  8b 02                 mov     eax, dword ptr [edx]
  0042B508:  57                    push    edi
  0042B509:  8b 0c b0              mov     ecx, dword ptr [eax + esi*4]
  0042B50C:  eb 1e                 jmp     0x42b52c
  0042B50E:  68 00 00 80 3f        push    0x3f800000
  0042B513:  68 00 00 80 3f        push    0x3f800000
  0042B518:  6a 00                 push    0
  0042B51A:  68 e4 ad 5c 00        push    0x5cade4
  0042B51F:  dd d8                 fstp    st(0)
  0042B521:  8b 8b 08 01 00 00     mov     ecx, dword ptr [ebx + 0x108]
  0042B527:  8b 11                 mov     edx, dword ptr [ecx]
  0042B529:  8b 0c b2              mov     ecx, dword ptr [edx + esi*4]
  0042B52C:  e8 cf 5d 00 00        call    0x431300
  0042B531:  83 3d c8 52 65 00 03  cmp     dword ptr [0x6552c8], 3
  0042B538:  75 5f                 jne     0x42b599
  0042B53A:  8b 45 f8              mov     eax, dword ptr [ebp - 8]
  0042B53D:  50                    push    eax
  0042B53E:  e8 3d 49 06 00        call    0x48fe80
  0042B543:  8b 04 85 80 0d 5b 00  mov     eax, dword ptr [eax*4 + 0x5b0d80]
  0042B54A:  8b 8b 50 02 00 00     mov     ecx, dword ptr [ebx + 0x250]
  0042B550:  83 c4 04              add     esp, 4
  0042B553:  50                    push    eax
  0042B554:  50                    push    eax
  0042B555:  50                    push    eax
  0042B556:  50                    push    eax
  0042B557:  e8 14 88 ff ff        call    0x423d70
  0042B55C:  8b 8b 08 01 00 00     mov     ecx, dword ptr [ebx + 0x108]
  0042B562:  8b 11                 mov     edx, dword ptr [ecx]
  0042B564:  8d 4d c0              lea     ecx, [ebp - 0x40]
  0042B567:  51                    push    ecx
  0042B568:  8b 34 b2              mov     esi, dword ptr [edx + esi*4]
  0042B56B:  8b ce                 mov     ecx, esi
  0042B56D:  8b 06                 mov     eax, dword ptr [esi]
  0042B56F:  ff 50 08              call    dword ptr [eax + 8]
  0042B572:  8b d0                 mov     edx, eax
  0042B574:  6a 00                 push    0
  0042B576:  8b 02                 mov     eax, dword ptr [edx]
  0042B578:  83 c0 06              add     eax, 6
  0042B57B:  8b 4a 04              mov     ecx, dword ptr [edx + 4]
  0042B57E:  83 c1 04              add     ecx, 4
  0042B581:  51                    push    ecx
  0042B582:  8b 8b 50 02 00 00     mov     ecx, dword ptr [ebx + 0x250]
  0042B588:  50                    push    eax
  0042B589:  e8 62 85 ff ff        call    0x423af0
  0042B58E:  8b 8b 50 02 00 00     mov     ecx, dword ptr [ebx + 0x250]
  0042B594:  8b 01                 mov     eax, dword ptr [ecx]
  0042B596:  ff 50 04              call    dword ptr [eax + 4]
  0042B599:  8b 45 f8              mov     eax, dword ptr [ebp - 8]
  0042B59C:  8b 7d e8              mov     edi, dword ptr [ebp - 0x18]
  0042B59F:  8b 75 f4              mov     esi, dword ptr [ebp - 0xc]
  0042B5A2:  8b 55 fc              mov     edx, dword ptr [ebp - 4]
  0042B5A5:  8b 0d c8 69 5e 00     mov     ecx, dword ptr [0x5e69c8]
  0042B5AB:  40                    inc     eax
  0042B5AC:  83 c7 19              add     edi, 0x19
  0042B5AF:  83 c6 04              add     esi, 4
  0042B5B2:  83 c2 0c              add     edx, 0xc

; Function: HUD_sub_0042B72D
; Address:  0x0042B72D - 0x0042BABC (911 bytes)
; Module:   hud.c
; Target:   Porsche.exe (MSVC 6.0 / Win32 PE)
.intel_syntax noprefix
_HUD_sub_0042B72D:
  0042B72D:  89 44 24 38           mov     dword ptr [esp + 0x38], eax
  0042B731:  e8 8a 4e ff ff        call    0x4205c0
  0042B736:  8b 4c 24 44           mov     ecx, dword ptr [esp + 0x44]
  0042B73A:  8b 6c 24 6c           mov     ebp, dword ptr [esp + 0x6c]
  0042B73E:  0f af cd              imul    ecx, ebp
  0042B741:  8b d3                 mov     edx, ebx
  0042B743:  03 ca                 add     ecx, edx
  0042B745:  03 c1                 add     eax, ecx
  0042B747:  8b 8e 04 01 00 00     mov     ecx, dword ptr [esi + 0x104]
  0042B74D:  50                    push    eax
  0042B74E:  8b 44 24 3c           mov     eax, dword ptr [esp + 0x3c]
  0042B752:  8b 11                 mov     edx, dword ptr [ecx]
  0042B754:  50                    push    eax
  0042B755:  8b 0c aa              mov     ecx, dword ptr [edx + ebp*4]
  0042B758:  8b 11                 mov     edx, dword ptr [ecx]
  0042B75A:  ff 52 0c              call    dword ptr [edx + 0xc]
  0042B75D:  e8 5e 51 ff ff        call    0x4208c0
  0042B762:  89 44 24 50           mov     dword ptr [esp + 0x50], eax
  0042B766:  89 54 24 54           mov     dword ptr [esp + 0x54], edx
  0042B76A:  89 7c 24 30           mov     dword ptr [esp + 0x30], edi
  0042B76E:  e8 2d 4e ff ff        call    0x4205a0
  0042B773:  8b 54 24 50           mov     edx, dword ptr [esp + 0x50]
  0042B777:  8b c8                 mov     ecx, eax
  0042B779:  8d 04 17              lea     eax, [edi + edx]
  0042B77C:  2b c1                 sub     eax, ecx
  0042B77E:  83 e8 08              sub     eax, 8
  0042B781:  89 44 24 30           mov     dword ptr [esp + 0x30], eax
  0042B785:  e8 36 4e ff ff        call    0x4205c0
  0042B78A:  8b 4c 24 54           mov     ecx, dword ptr [esp + 0x54]
  0042B78E:  8b d3                 mov     edx, ebx
  0042B790:  0f af cd              imul    ecx, ebp
  0042B793:  03 ca                 add     ecx, edx
  0042B795:  03 c1                 add     eax, ecx
  0042B797:  8b 8e 08 01 00 00     mov     ecx, dword ptr [esi + 0x108]
  0042B79D:  50                    push    eax
  0042B79E:  8b 44 24 34           mov     eax, dword ptr [esp + 0x34]
  0042B7A2:  8b 11                 mov     edx, dword ptr [ecx]
  0042B7A4:  50                    push    eax
  0042B7A5:  8b 0c aa              mov     ecx, dword ptr [edx + ebp*4]
  0042B7A8:  8b 11                 mov     edx, dword ptr [ecx]
  0042B7AA:  ff 52 0c              call    dword ptr [edx + 0xc]
  0042B7AD:  8b 86 54 02 00 00     mov     eax, dword ptr [esi + 0x254]
  0042B7B3:  45                    inc     ebp
  0042B7B4:  3b e8                 cmp     ebp, eax
  0042B7B6:  89 6c 24 6c           mov     dword ptr [esp + 0x6c], ebp
  0042B7BA:  0f 8c 37 ff ff ff     jl      0x42b6f7
  0042B7C0:  8d 4c 24 58           lea     ecx, [esp + 0x58]
  0042B7C4:  51                    push    ecx
  0042B7C5:  8b ce                 mov     ecx, esi
  0042B7C7:  e8 c4 90 00 00        call    0x434890
  0042B7CC:  8b 10                 mov     edx, dword ptr [eax]
  0042B7CE:  89 7c 24 50           mov     dword ptr [esp + 0x50], edi
  0042B7D2:  89 54 24 6c           mov     dword ptr [esp + 0x6c], edx
  0042B7D6:  89 5c 24 54           mov     dword ptr [esp + 0x54], ebx
  0042B7DA:  8b 68 04              mov     ebp, dword ptr [eax + 4]
  0042B7DD:  e8 be 4d ff ff        call    0x4205a0
  0042B7E2:  03 c7                 add     eax, edi
  0042B7E4:  8d 4c 24 30           lea     ecx, [esp + 0x30]
  0042B7E8:  89 44 24 50           mov     dword ptr [esp + 0x50], eax
  0042B7EC:  8d 44 24 10           lea     eax, [esp + 0x10]
  0042B7F0:  50                    push    eax
  0042B7F1:  8d 54 24 30           lea     edx, [esp + 0x30]
  0042B7F5:  51                    push    ecx
  0042B7F6:  8b 8e 0c 01 00 00     mov     ecx, dword ptr [esi + 0x10c]
  0042B7FC:  8d 44 24 30           lea     eax, [esp + 0x30]
  0042B800:  52                    push    edx
  0042B801:  50                    push    eax
  0042B802:  68 d0 ad 5c 00        push    0x5cadd0
  0042B807:  e8 44 5c 00 00        call    0x431450
  0042B80C:  e8 af 4d ff ff        call    0x4205c0
  0042B811:  89 44 24 6c           mov     dword ptr [esp + 0x6c], eax
  0042B815:  db 44 24 6c           fild    dword ptr [esp + 0x6c]
  0042B819:  d8 44 24 10           fadd    dword ptr [esp + 0x10]
  0042B81D:  e8 86 3c 17 00        call    0x59f4a8
  0042B822:  8b 8e 0c 01 00 00     mov     ecx, dword ptr [esi + 0x10c]
  0042B828:  2b e8                 sub     ebp, eax
  0042B82A:  8b c3                 mov     eax, ebx
  0042B82C:  8b 11                 mov     edx, dword ptr [ecx]
  0042B82E:  03 c5                 add     eax, ebp
  0042B830:  50                    push    eax
  0042B831:  8b 44 24 54           mov     eax, dword ptr [esp + 0x54]
  0042B835:  50                    push    eax
  0042B836:  ff 52 0c              call    dword ptr [edx + 0xc]
  0042B839:  8d 4c 24 58           lea     ecx, [esp + 0x58]
  0042B83D:  51                    push    ecx
  0042B83E:  8b ce                 mov     ecx, esi
  0042B840:  e8 4b 90 00 00        call    0x434890
  0042B845:  8b 28                 mov     ebp, dword ptr [eax]
  0042B847:  8d 4c 24 6c           lea     ecx, [esp + 0x6c]
  0042B84B:  89 7c 24 50           mov     dword ptr [esp + 0x50], edi
  0042B84F:  89 5c 24 54           mov     dword ptr [esp + 0x54], ebx
  0042B853:  8b 50 04              mov     edx, dword ptr [eax + 4]
  0042B856:  8d 44 24 28           lea     eax, [esp + 0x28]
  0042B85A:  89 54 24 4c           mov     dword ptr [esp + 0x4c], edx
  0042B85E:  50                    push    eax
  0042B85F:  8d 54 24 24           lea     edx, [esp + 0x24]
  0042B863:  51                    push    ecx
  0042B864:  8b 8e 10 01 00 00     mov     ecx, dword ptr [esi + 0x110]
  0042B86A:  8d 44 24 2c           lea     eax, [esp + 0x2c]
  0042B86E:  52                    push    edx
  0042B86F:  50                    push    eax
  0042B870:  68 dc ad 5c 00        push    0x5caddc
  0042B875:  e8 d6 5b 00 00        call    0x431450
  0042B87A:  db 44 24 18           fild    dword ptr [esp + 0x18]
  0042B87E:  d9 5c 24 10           fstp    dword ptr [esp + 0x10]
  0042B882:  e8 19 4d ff ff        call    0x4205a0
  0042B887:  2b e8                 sub     ebp, eax
  0042B889:  89 6c 24 18           mov     dword ptr [esp + 0x18], ebp
  0042B88D:  db 44 24 18           fild    dword ptr [esp + 0x18]
  0042B891:  d8 64 24 6c           fsub    dword ptr [esp + 0x6c]
  0042B895:  d8 44 24 10           fadd    dword ptr [esp + 0x10]
  0042B899:  e8 0a 3c 17 00        call    0x59f4a8
  0042B89E:  8d 4c 24 30           lea     ecx, [esp + 0x30]
  0042B8A2:  89 44 24 50           mov     dword ptr [esp + 0x50], eax
  0042B8A6:  8d 54 24 6c           lea     edx, [esp + 0x6c]
  0042B8AA:  51                    push    ecx
  0042B8AB:  8d 44 24 24           lea     eax, [esp + 0x24]
  0042B8AF:  52                    push    edx
  0042B8B0:  8d 4c 24 2c           lea     ecx, [esp + 0x2c]
  0042B8B4:  50                    push    eax
  0042B8B5:  51                    push    ecx
  0042B8B6:  8b 8e 14 01 00 00     mov     ecx, dword ptr [esi + 0x114]
  0042B8BC:  68 38 ac 5c 00        push    0x5cac38
  0042B8C1:  e8 8a 5b 00 00        call    0x431450
  0042B8C6:  db 44 24 50           fild    dword ptr [esp + 0x50]
  0042B8CA:  d8 64 24 6c           fsub    dword ptr [esp + 0x6c]
  0042B8CE:  e8 d5 3b 17 00        call    0x59f4a8
  0042B8D3:  8b e8                 mov     ebp, eax
  0042B8D5:  83 ed 03              sub     ebp, 3
  0042B8D8:  e8 e3 4c ff ff        call    0x4205c0
  0042B8DD:  89 44 24 18           mov     dword ptr [esp + 0x18], eax
  0042B8E1:  db 44 24 18           fild    dword ptr [esp + 0x18]
  0042B8E5:  d8 44 24 28           fadd    dword ptr [esp + 0x28]
  0042B8E9:  e8 ba 3b 17 00        call    0x59f4a8
  0042B8EE:  8b 4c 24 4c           mov     ecx, dword ptr [esp + 0x4c]
  0042B8F2:  2b c8                 sub     ecx, eax
  0042B8F4:  8b c3                 mov     eax, ebx
  0042B8F6:  03 c1                 add     eax, ecx
  0042B8F8:  8b 8e 10 01 00 00     mov     ecx, dword ptr [esi + 0x110]
  0042B8FE:  50                    push    eax
  0042B8FF:  55                    push    ebp
  0042B900:  8b 11                 mov     edx, dword ptr [ecx]
  0042B902:  ff 52 0c              call    dword ptr [edx + 0xc]
  0042B905:  8d 44 24 30           lea     eax, [esp + 0x30]
  0042B909:  8d 4c 24 2c           lea     ecx, [esp + 0x2c]
  0042B90D:  50                    push    eax
  0042B90E:  8d 54 24 3c           lea     edx, [esp + 0x3c]
  0042B912:  51                    push    ecx
  0042B913:  8b 8e 10 01 00 00     mov     ecx, dword ptr [esi + 0x110]
  0042B919:  8d 44 24 48           lea     eax, [esp + 0x48]
  0042B91D:  52                    push    edx
  0042B91E:  50                    push    eax
  0042B91F:  68 dc ad 5c 00        push    0x5caddc
  0042B924:  e8 27 5b 00 00        call    0x431450
  0042B929:  8d 4c 24 60           lea     ecx, [esp + 0x60]
  0042B92D:  51                    push    ecx
  0042B92E:  8b ce                 mov     ecx, esi
  0042B930:  e8 5b 8f 00 00        call    0x434890
  0042B935:  8b 28                 mov     ebp, dword ptr [eax]
  0042B937:  8d 4c 24 6c           lea     ecx, [esp + 0x6c]
  0042B93B:  89 7c 24 50           mov     dword ptr [esp + 0x50], edi
  0042B93F:  89 5c 24 54           mov     dword ptr [esp + 0x54], ebx
  0042B943:  8b 50 04              mov     edx, dword ptr [eax + 4]
  0042B946:  8d 44 24 18           lea     eax, [esp + 0x18]
  0042B94A:  89 54 24 5c           mov     dword ptr [esp + 0x5c], edx
  0042B94E:  50                    push    eax
  0042B94F:  8d 54 24 28           lea     edx, [esp + 0x28]
  0042B953:  51                    push    ecx
  0042B954:  8b 8e 10 01 00 00     mov     ecx, dword ptr [esi + 0x110]
  0042B95A:  8d 44 24 28           lea     eax, [esp + 0x28]
  0042B95E:  52                    push    edx
  0042B95F:  50                    push    eax
  0042B960:  68 dc ad 5c 00        push    0x5caddc
  0042B965:  e8 e6 5a 00 00        call    0x431450
  0042B96A:  e8 31 4c ff ff        call    0x4205a0
  0042B96F:  2b e8                 sub     ebp, eax
  0042B971:  89 6c 24 28           mov     dword ptr [esp + 0x28], ebp
  0042B975:  db 44 24 28           fild    dword ptr [esp + 0x28]
  0042B979:  d8 64 24 6c           fsub    dword ptr [esp + 0x6c]
  0042B97D:  d8 44 24 10           fadd    dword ptr [esp + 0x10]
  0042B981:  e8 22 3b 17 00        call    0x59f4a8
  0042B986:  8d 4c 24 48           lea     ecx, [esp + 0x48]
  0042B98A:  89 44 24 50           mov     dword ptr [esp + 0x50], eax
  0042B98E:  8d 54 24 6c           lea     edx, [esp + 0x6c]
  0042B992:  51                    push    ecx
  0042B993:  8d 44 24 28           lea     eax, [esp + 0x28]
  0042B997:  52                    push    edx
  0042B998:  8d 4c 24 28           lea     ecx, [esp + 0x28]
  0042B99C:  50                    push    eax
  0042B99D:  51                    push    ecx
  0042B99E:  8b 8e 14 01 00 00     mov     ecx, dword ptr [esi + 0x114]
  0042B9A4:  68 38 ac 5c 00        push    0x5cac38
  0042B9A9:  e8 a2 5a 00 00        call    0x431450
  0042B9AE:  db 44 24 50           fild    dword ptr [esp + 0x50]
  0042B9B2:  d8 64 24 6c           fsub    dword ptr [esp + 0x6c]
  0042B9B6:  e8 ed 3a 17 00        call    0x59f4a8
  0042B9BB:  8b e8                 mov     ebp, eax
  0042B9BD:  83 ed 03              sub     ebp, 3
  0042B9C0:  89 6c 24 50           mov     dword ptr [esp + 0x50], ebp
  0042B9C4:  e8 f7 4b ff ff        call    0x4205c0
  0042B9C9:  89 44 24 28           mov     dword ptr [esp + 0x28], eax
  0042B9CD:  db 44 24 28           fild    dword ptr [esp + 0x28]
  0042B9D1:  d8 44 24 18           fadd    dword ptr [esp + 0x18]
  0042B9D5:  e8 ce 3a 17 00        call    0x59f4a8
  0042B9DA:  8b 4c 24 5c           mov     ecx, dword ptr [esp + 0x5c]
  0042B9DE:  2b c8                 sub     ecx, eax
  0042B9E0:  8b c3                 mov     eax, ebx
  0042B9E2:  03 c1                 add     eax, ecx
  0042B9E4:  db 44 24 50           fild    dword ptr [esp + 0x50]
  0042B9E8:  89 6c 24 10           mov     dword ptr [esp + 0x10], ebp
  0042B9EC:  89 44 24 14           mov     dword ptr [esp + 0x14], eax
  0042B9F0:  d8 44 24 2c           fadd    dword ptr [esp + 0x2c]
  0042B9F4:  e8 af 3a 17 00        call    0x59f4a8
  0042B9F9:  8d 54 24 58           lea     edx, [esp + 0x58]
  0042B9FD:  8b ce                 mov     ecx, esi
  0042B9FF:  52                    push    edx
  0042BA00:  89 44 24 14           mov     dword ptr [esp + 0x14], eax
  0042BA04:  e8 87 8e 00 00        call    0x434890
  0042BA09:  8b 08                 mov     ecx, dword ptr [eax]
  0042BA0B:  89 4c 24 50           mov     dword ptr [esp + 0x50], ecx
  0042BA0F:  8b 68 04              mov     ebp, dword ptr [eax + 4]
  0042BA12:  e8 a9 4b ff ff        call    0x4205c0
  0042BA17:  89 44 24 28           mov     dword ptr [esp + 0x28], eax
  0042BA1B:  db 44 24 28           fild    dword ptr [esp + 0x28]
  0042BA1F:  d8 44 24 30           fadd    dword ptr [esp + 0x30]
  0042BA23:  e8 80 3a 17 00        call    0x59f4a8
  0042BA28:  8b 8e 14 01 00 00     mov     ecx, dword ptr [esi + 0x114]
  0042BA2E:  2b e8                 sub     ebp, eax
  0042BA30:  8b 44 24 10           mov     eax, dword ptr [esp + 0x10]
  0042BA34:  03 eb                 add     ebp, ebx
  0042BA36:  8b 11                 mov     edx, dword ptr [ecx]
  0042BA38:  55                    push    ebp
  0042BA39:  50                    push    eax
  0042BA3A:  ff 52 0c              call    dword ptr [edx + 0xc]
  0042BA3D:  8d 4c 24 30           lea     ecx, [esp + 0x30]
  0042BA41:  8d 54 24 48           lea     edx, [esp + 0x48]
  0042BA45:  51                    push    ecx
  0042BA46:  8d 44 24 44           lea     eax, [esp + 0x44]
  0042BA4A:  52                    push    edx
  0042BA4B:  8d 4c 24 40           lea     ecx, [esp + 0x40]
  0042BA4F:  50                    push    eax
  0042BA50:  51                    push    ecx
  0042BA51:  8b 8e 0c 01 00 00     mov     ecx, dword ptr [esi + 0x10c]
  0042BA57:  68 d0 aa 5c 00        push    0x5caad0
  0042BA5C:  e8 ef 59 00 00        call    0x431450
  0042BA61:  e8 5a 4e ff ff        call    0x4208c0
  0042BA66:  89 7c 24 50           mov     dword ptr [esp + 0x50], edi
  0042BA6A:  89 5c 24 54           mov     dword ptr [esp + 0x54], ebx
  0042BA6E:  e8 6d 4e ff ff        call    0x4208e0
  0042BA73:  8b d8                 mov     ebx, eax
  0042BA75:  89 54 24 70           mov     dword ptr [esp + 0x70], edx
  0042BA79:  e8 22 4b ff ff        call    0x4205a0
  0042BA7E:  8b e8                 mov     ebp, eax
  0042BA80:  e8 1b 4b ff ff        call    0x4205a0
  0042BA85:  8b d5                 mov     edx, ebp
  0042BA87:  8b e8                 mov     ebp, eax
  0042BA89:  03 da                 add     ebx, edx
  0042BA8B:  03 eb                 add     ebp, ebx
  0042BA8D:  03 ef                 add     ebp, edi
  0042BA8F:  e8 2c 4b ff ff        call    0x4205c0
  0042BA94:  8b 4c 24 54           mov     ecx, dword ptr [esp + 0x54]
  0042BA98:  89 6c 24 50           mov     dword ptr [esp + 0x50], ebp
  0042BA9C:  03 c8                 add     ecx, eax
  0042BA9E:  89 4c 24 54           mov     dword ptr [esp + 0x54], ecx
  0042BAA2:  e8 f9 4a ff ff        call    0x4205a0
  0042BAA7:  8b d8                 mov     ebx, eax
  0042BAA9:  03 df                 add     ebx, edi
  0042BAAB:  89 5c 24 50           mov     dword ptr [esp + 0x50], ebx
  0042BAAF:  e8 2c 4e ff ff        call    0x4208e0
  0042BAB4:  89 44 24 6c           mov     dword ptr [esp + 0x6c], eax
  0042BAB8:  8b c2                 mov     eax, edx

; Function: HUD_sub_00431450
; Address:  0x00431450 - 0x004314A0 (80 bytes)
; Module:   hud.c
; Target:   Porsche.exe (MSVC 6.0 / Win32 PE)
.intel_syntax noprefix
_HUD_sub_00431450:
  00431450:  8b 44 24 10           mov     eax, dword ptr [esp + 0x10]
  00431454:  8b 54 24 08           mov     edx, dword ptr [esp + 8]
  00431458:  56                    push    esi
  00431459:  57                    push    edi
  0043145A:  8b 7c 24 1c           mov     edi, dword ptr [esp + 0x1c]
  0043145E:  8b f1                 mov     esi, ecx
  00431460:  8b 4c 24 14           mov     ecx, dword ptr [esp + 0x14]
  00431464:  57                    push    edi
  00431465:  50                    push    eax
  00431466:  8b 44 24 14           mov     eax, dword ptr [esp + 0x14]
  0043146A:  51                    push    ecx
  0043146B:  8b 4e 14              mov     ecx, dword ptr [esi + 0x14]
  0043146E:  52                    push    edx
  0043146F:  50                    push    eax
  00431470:  8b 49 04              mov     ecx, dword ptr [ecx + 4]
  00431473:  e8 b8 3a 10 00        call    0x534f30
  00431478:  8d 54 24 1c           lea     edx, [esp + 0x1c]
  0043147C:  57                    push    edi
  0043147D:  52                    push    edx
  0043147E:  8b 56 14              mov     edx, dword ptr [esi + 0x14]
  00431481:  8d 44 24 20           lea     eax, [esp + 0x20]
  00431485:  8d 4c 24 1c           lea     ecx, [esp + 0x1c]
  00431489:  50                    push    eax
  0043148A:  51                    push    ecx
  0043148B:  8b 4a 04              mov     ecx, dword ptr [edx + 4]
  0043148E:  68 d4 b0 5c 00        push    0x5cb0d4
  00431493:  e8 98 3a 10 00        call    0x534f30
  00431498:  5f                    pop     edi
  00431499:  5e                    pop     esi
  0043149A:  c2 14 00              ret     0x14
  0043149D:  90                    nop     
  0043149E:  90                    nop     
  0043149F:  90                    nop     

; Function: HUD_sub_004321B0
; Address:  0x004321B0 - 0x00432430 (640 bytes)
; Module:   hud.c
; Target:   Porsche.exe (MSVC 6.0 / Win32 PE)
.intel_syntax noprefix
_HUD_sub_004321B0:
  004321B0:  83 ec 0c              sub     esp, 0xc
  004321B3:  53                    push    ebx
  004321B4:  55                    push    ebp
  004321B5:  56                    push    esi
  004321B6:  57                    push    edi
  004321B7:  8b f1                 mov     esi, ecx
  004321B9:  e8 72 e7 fe ff        call    0x420930
  004321BE:  8b f8                 mov     edi, eax
  004321C0:  8b ea                 mov     ebp, edx
  004321C2:  e8 e9 e9 fe ff        call    0x420bb0
  004321C7:  33 db                 xor     ebx, ebx
  004321C9:  8b ce                 mov     ecx, esi
  004321CB:  53                    push    ebx
  004321CC:  6a 01                 push    1
  004321CE:  53                    push    ebx
  004321CF:  6a 01                 push    1
  004321D1:  53                    push    ebx
  004321D2:  55                    push    ebp
  004321D3:  57                    push    edi
  004321D4:  52                    push    edx
  004321D5:  50                    push    eax
  004321D6:  e8 75 20 00 00        call    0x434250
  004321DB:  8b ce                 mov     ecx, esi
  004321DD:  89 9e c8 00 00 00     mov     dword ptr [esi + 0xc8], ebx
  004321E3:  88 9e 08 01 00 00     mov     byte ptr [esi + 0x108], bl
  004321E9:  88 9e 09 01 00 00     mov     byte ptr [esi + 0x109], bl
  004321EF:  88 9e 4a 01 00 00     mov     byte ptr [esi + 0x14a], bl
  004321F5:  c7 06 38 12 5b 00     mov     dword ptr [esi], 0x5b1238
  004321FB:  e8 f0 02 00 00        call    0x4324f0
  00432200:  b8 c4 b3 60 00        mov     eax, 0x60b3c4
  00432205:  b9 fc 00 00 00        mov     ecx, 0xfc
  0043220A:  89 58 f8              mov     dword ptr [eax - 8], ebx
  0043220D:  c7 00 00 00 80 3f     mov     dword ptr [eax], 0x3f800000
  00432213:  83 c0 10              add     eax, 0x10
  00432216:  49                    dec     ecx
  00432217:  75 f1                 jne     0x43220a
  00432219:  6a 14                 push    0x14
  0043221B:  e8 70 b2 16 00        call    0x59d490
  00432220:  83 c4 04              add     esp, 4
  00432223:  3b c3                 cmp     eax, ebx
  00432225:  89 44 24 10           mov     dword ptr [esp + 0x10], eax
  00432229:  74 1d                 je      0x432248
  0043222B:  e8 00 e7 fe ff        call    0x420930
  00432230:  8b f8                 mov     edi, eax
  00432232:  8b ea                 mov     ebp, edx
  00432234:  e8 77 e9 fe ff        call    0x420bb0
  00432239:  8b 4c 24 10           mov     ecx, dword ptr [esp + 0x10]
  0043223D:  55                    push    ebp
  0043223E:  57                    push    edi
  0043223F:  52                    push    edx
  00432240:  50                    push    eax
  00432241:  e8 5a a6 ff ff        call    0x42c8a0
  00432246:  eb 02                 jmp     0x43224a
  00432248:  33 c0                 xor     eax, eax
  0043224A:  89 86 c4 00 00 00     mov     dword ptr [esi + 0xc4], eax
  00432250:  e8 fb e1 fe ff        call    0x420450
  00432255:  89 86 cc 00 00 00     mov     dword ptr [esi + 0xcc], eax
  0043225B:  e8 f0 e1 fe ff        call    0x420450
  00432260:  6a 34                 push    0x34
  00432262:  89 86 d0 00 00 00     mov     dword ptr [esi + 0xd0], eax
  00432268:  e8 23 b2 16 00        call    0x59d490
  0043226D:  8b f8                 mov     edi, eax
  0043226F:  83 c4 04              add     esp, 4
  00432272:  3b fb                 cmp     edi, ebx
  00432274:  74 3a                 je      0x4322b0
  00432276:  e8 b5 e6 fe ff        call    0x420930
  0043227B:  8b e8                 mov     ebp, eax
  0043227D:  89 54 24 18           mov     dword ptr [esp + 0x18], edx
  00432281:  e8 2a e9 fe ff        call    0x420bb0
  00432286:  8b 4c 24 18           mov     ecx, dword ptr [esp + 0x18]
  0043228A:  53                    push    ebx
  0043228B:  53                    push    ebx
  0043228C:  51                    push    ecx
  0043228D:  55                    push    ebp
  0043228E:  52                    push    edx
  0043228F:  50                    push    eax
  00432290:  e8 fb e1 fe ff        call    0x420490
  00432295:  50                    push    eax
  00432296:  e8 55 e2 fe ff        call    0x4204f0
  0043229B:  50                    push    eax
  0043229C:  e8 7f e3 fe ff        call    0x420620
  004322A1:  50                    push    eax
  004322A2:  8b cf                 mov     ecx, edi
  004322A4:  e8 77 ec ff ff        call    0x430f20
  004322A9:  a3 b4 b3 60 00        mov     dword ptr [0x60b3b4], eax
  004322AE:  eb 06                 jmp     0x4322b6
  004322B0:  89 1d b4 b3 60 00     mov     dword ptr [0x60b3b4], ebx
  004322B6:  e8 75 e6 fe ff        call    0x420930
  004322BB:  6a 34                 push    0x34
  004322BD:  8b e8                 mov     ebp, eax
  004322BF:  89 54 24 1c           mov     dword ptr [esp + 0x1c], edx
  004322C3:  33 ff                 xor     edi, edi
  004322C5:  e8 c6 b1 16 00        call    0x59d490
  004322CA:  83 c4 04              add     esp, 4
  004322CD:  89 44 24 10           mov     dword ptr [esp + 0x10], eax
  004322D1:  85 c0                 test    eax, eax
  004322D3:  74 27                 je      0x4322fc
  004322D5:  8b 54 24 18           mov     edx, dword ptr [esp + 0x18]
  004322D9:  57                    push    edi
  004322DA:  57                    push    edi
  004322DB:  52                    push    edx
  004322DC:  55                    push    ebp
  004322DD:  53                    push    ebx
  004322DE:  57                    push    edi
  004322DF:  e8 ac e1 fe ff        call    0x420490
  004322E4:  50                    push    eax
  004322E5:  e8 c6 e1 fe ff        call    0x4204b0
  004322EA:  50                    push    eax
  004322EB:  e8 f0 e2 fe ff        call    0x4205e0
  004322F0:  8b 4c 24 30           mov     ecx, dword ptr [esp + 0x30]
  004322F4:  50                    push    eax
  004322F5:  e8 26 ec ff ff        call    0x430f20
  004322FA:  eb 02                 jmp     0x4322fe
  004322FC:  33 c0                 xor     eax, eax
  004322FE:  6a 34                 push    0x34
  00432300:  89 86 d4 00 00 00     mov     dword ptr [esi + 0xd4], eax
  00432306:  e8 85 b1 16 00        call    0x59d490
  0043230B:  83 c4 04              add     esp, 4
  0043230E:  89 44 24 10           mov     dword ptr [esp + 0x10], eax
  00432312:  85 c0                 test    eax, eax
  00432314:  74 29                 je      0x43233f
  00432316:  8b 44 24 18           mov     eax, dword ptr [esp + 0x18]
  0043231A:  6a 00                 push    0
  0043231C:  6a 00                 push    0
  0043231E:  50                    push    eax
  0043231F:  55                    push    ebp
  00432320:  53                    push    ebx
  00432321:  57                    push    edi
  00432322:  e8 69 e1 fe ff        call    0x420490
  00432327:  50                    push    eax
  00432328:  e8 c3 e1 fe ff        call    0x4204f0
  0043232D:  50                    push    eax
  0043232E:  e8 ad e2 fe ff        call    0x4205e0
  00432333:  8b 4c 24 30           mov     ecx, dword ptr [esp + 0x30]
  00432337:  50                    push    eax
  00432338:  e8 e3 eb ff ff        call    0x430f20
  0043233D:  eb 02                 jmp     0x432341
  0043233F:  33 c0                 xor     eax, eax
  00432341:  6a 34                 push    0x34
  00432343:  89 86 d8 00 00 00     mov     dword ptr [esi + 0xd8], eax
  00432349:  e8 42 b1 16 00        call    0x59d490
  0043234E:  83 c4 04              add     esp, 4
  00432351:  89 44 24 10           mov     dword ptr [esp + 0x10], eax
  00432355:  85 c0                 test    eax, eax
  00432357:  74 29                 je      0x432382
  00432359:  8b 4c 24 18           mov     ecx, dword ptr [esp + 0x18]
  0043235D:  6a 00                 push    0
  0043235F:  6a 00                 push    0
  00432361:  51                    push    ecx
  00432362:  55                    push    ebp
  00432363:  53                    push    ebx
  00432364:  57                    push    edi
  00432365:  e8 26 e1 fe ff        call    0x420490
  0043236A:  50                    push    eax
  0043236B:  e8 40 e1 fe ff        call    0x4204b0
  00432370:  50                    push    eax
  00432371:  e8 6a e2 fe ff        call    0x4205e0
  00432376:  8b 4c 24 30           mov     ecx, dword ptr [esp + 0x30]
  0043237A:  50                    push    eax
  0043237B:  e8 a0 eb ff ff        call    0x430f20
  00432380:  eb 02                 jmp     0x432384
  00432382:  33 c0                 xor     eax, eax
  00432384:  bd 09 00 00 00        mov     ebp, 9
  00432389:  68 0c 01 00 00        push    0x10c
  0043238E:  89 86 dc 00 00 00     mov     dword ptr [esi + 0xdc], eax
  00432394:  89 6c 24 1c           mov     dword ptr [esp + 0x1c], ebp
  00432398:  e8 f3 b0 16 00        call    0x59d490
  0043239D:  83 c4 04              add     esp, 4
  004323A0:  85 c0                 test    eax, eax
  004323A2:  74 1e                 je      0x4323c2
  004323A4:  6a 00                 push    0
  004323A6:  6a 00                 push    0
  004323A8:  6a 01                 push    1
  004323AA:  8b d5                 mov     edx, ebp
  004323AC:  6a 01                 push    1
  004323AE:  52                    push    edx
  004323AF:  55                    push    ebp
  004323B0:  53                    push    ebx
  004323B1:  57                    push    edi
  004323B2:  6a 00                 push    0
  004323B4:  68 98 b1 5c 00        push    0x5cb198
  004323B9:  8b c8                 mov     ecx, eax
  004323BB:  e8 30 0a ff ff        call    0x422df0
  004323C0:  eb 02                 jmp     0x4323c4
  004323C2:  33 c0                 xor     eax, eax
  004323C4:  68 0c 01 00 00        push    0x10c
  004323C9:  89 86 e0 00 00 00     mov     dword ptr [esi + 0xe0], eax
  004323CF:  bd 1c 00 00 00        mov     ebp, 0x1c
  004323D4:  e8 b7 b0 16 00        call    0x59d490
  004323D9:  83 c4 04              add     esp, 4
  004323DC:  85 c0                 test    eax, eax
  004323DE:  74 21                 je      0x432401
  004323E0:  6a 00                 push    0
  004323E2:  6a 00                 push    0
  004323E4:  6a 01                 push    1
  004323E6:  b9 3f 00 00 00        mov     ecx, 0x3f
  004323EB:  6a 01                 push    1
  004323ED:  51                    push    ecx
  004323EE:  55                    push    ebp
  004323EF:  53                    push    ebx
  004323F0:  57                    push    edi
  004323F1:  6a 00                 push    0
  004323F3:  68 98 b1 5c 00        push    0x5cb198
  004323F8:  8b c8                 mov     ecx, eax
  004323FA:  e8 f1 09 ff ff        call    0x422df0
  004323FF:  eb 02                 jmp     0x432403
  00432401:  33 c0                 xor     eax, eax
  00432403:  89 86 e4 00 00 00     mov     dword ptr [esi + 0xe4], eax
  00432409:  e8 a2 e7 fe ff        call    0x420bb0
  0043240E:  52                    push    edx
  0043240F:  50                    push    eax
  00432410:  8b ce                 mov     ecx, esi
  00432412:  e8 29 07 00 00        call    0x432b40
  00432417:  8b c6                 mov     eax, esi
  00432419:  5f                    pop     edi
  0043241A:  5e                    pop     esi
  0043241B:  5d                    pop     ebp
  0043241C:  5b                    pop     ebx
  0043241D:  83 c4 0c              add     esp, 0xc
  00432420:  c3                    ret     
  00432421:  90                    nop     
  00432422:  90                    nop     
  00432423:  90                    nop     
  00432424:  90                    nop     
  00432425:  90                    nop     
  00432426:  90                    nop     
  00432427:  90                    nop     
  00432428:  90                    nop     
  00432429:  90                    nop     
  0043242A:  90                    nop     
  0043242B:  90                    nop     
  0043242C:  90                    nop     
  0043242D:  90                    nop     
  0043242E:  90                    nop     
  0043242F:  90                    nop     

; Function: HUD_sub_00432EBD
; Address:  0x00432EBD - 0x00433215 (856 bytes)
; Module:   hud.c
; Target:   Porsche.exe (MSVC 6.0 / Win32 PE)
.intel_syntax noprefix
_HUD_sub_00432EBD:
  00432EBD:  00 00                 add     byte ptr [eax], al
  00432EBF:  d9 94 24 88 00 00 00  fst     dword ptr [esp + 0x88]
  00432EC6:  d9 9c 24 98 00 00 00  fstp    dword ptr [esp + 0x98]
  00432ECD:  c7 44 24 7c 00 00 00 40  mov     dword ptr [esp + 0x7c], 0x40000000
  00432ED5:  c7 84 24 80 00 00 00 00 00 80 3f  mov     dword ptr [esp + 0x80], 0x3f800000
  00432EE0:  c7 84 24 8c 00 00 00 00 00 00 40  mov     dword ptr [esp + 0x8c], 0x40000000
  00432EEB:  c7 84 24 90 00 00 00 00 00 80 3f  mov     dword ptr [esp + 0x90], 0x3f800000
  00432EF6:  c7 84 24 94 00 00 00 00 00 00 00  mov     dword ptr [esp + 0x94], 0
  00432F01:  c7 84 24 9c 00 00 00 00 00 00 40  mov     dword ptr [esp + 0x9c], 0x40000000
  00432F0C:  c7 84 24 a0 00 00 00 00 00 80 3f  mov     dword ptr [esp + 0xa0], 0x3f800000
  00432F17:  e8 64 34 03 00        call    0x466380
  00432F1C:  83 c4 08              add     esp, 8
  00432F1F:  e8 4c d5 fe ff        call    0x420470
  00432F24:  8b c8                 mov     ecx, eax
  00432F26:  8b c6                 mov     eax, esi
  00432F28:  99                    cdq     
  00432F29:  f7 f9                 idiv    ecx
  00432F2B:  8b 15 64 76 61 00     mov     edx, dword ptr [0x617664]
  00432F31:  89 54 24 10           mov     dword ptr [esp + 0x10], edx
  00432F35:  8b f8                 mov     edi, eax
  00432F37:  e8 34 d5 fe ff        call    0x420470
  00432F3C:  0f af 44 24 10        imul    eax, dword ptr [esp + 0x10]
  00432F41:  99                    cdq     
  00432F42:  f7 fe                 idiv    esi
  00432F44:  83 ff 01              cmp     edi, 1
  00432F47:  8b f0                 mov     esi, eax
  00432F49:  7e 68                 jle     0x432fb3
  00432F4B:  8d ab cc 00 00 00     lea     ebp, [ebx + 0xcc]
  00432F51:  89 74 24 10           mov     dword ptr [esp + 0x10], esi
  00432F55:  4f                    dec     edi
  00432F56:  db 44 24 10           fild    dword ptr [esp + 0x10]
  00432F5A:  8d 44 24 30           lea     eax, [esp + 0x30]
  00432F5E:  55                    push    ebp
  00432F5F:  50                    push    eax
  00432F60:  c7 44 24 3c 00 00 00 00  mov     dword ptr [esp + 0x3c], 0
  00432F68:  d9 54 24 38           fst     dword ptr [esp + 0x38]
  00432F6C:  d9 5c 24 48           fstp    dword ptr [esp + 0x48]
  00432F70:  db 05 68 76 61 00     fild    dword ptr [0x617668]
  00432F76:  c7 44 24 40 00 00 00 00  mov     dword ptr [esp + 0x40], 0
  00432F7E:  c7 44 24 44 00 00 80 3f  mov     dword ptr [esp + 0x44], 0x3f800000
  00432F86:  c7 44 24 50 00 00 00 00  mov     dword ptr [esp + 0x50], 0
  00432F8E:  c7 44 24 54 00 00 80 3f  mov     dword ptr [esp + 0x54], 0x3f800000
  00432F96:  d9 5c 24 4c           fstp    dword ptr [esp + 0x4c]
  00432F9A:  e8 91 33 03 00        call    0x466330
  00432F9F:  8b 4c 24 18           mov     ecx, dword ptr [esp + 0x18]
  00432FA3:  83 c4 08              add     esp, 8
  00432FA6:  03 ce                 add     ecx, esi
  00432FA8:  4f                    dec     edi
  00432FA9:  89 4c 24 10           mov     dword ptr [esp + 0x10], ecx
  00432FAD:  75 a7                 jne     0x432f56
  00432FAF:  8b 6c 24 18           mov     ebp, dword ptr [esp + 0x18]
  00432FB3:  e8 b8 d4 fe ff        call    0x420470
  00432FB8:  8b c8                 mov     ecx, eax
  00432FBA:  8b c5                 mov     eax, ebp
  00432FBC:  99                    cdq     
  00432FBD:  f7 f9                 idiv    ecx
  00432FBF:  8b 35 68 76 61 00     mov     esi, dword ptr [0x617668]
  00432FC5:  8b f8                 mov     edi, eax
  00432FC7:  e8 a4 d4 fe ff        call    0x420470
  00432FCC:  0f af c6              imul    eax, esi
  00432FCF:  99                    cdq     
  00432FD0:  f7 fd                 idiv    ebp
  00432FD2:  83 ff 01              cmp     edi, 1
  00432FD5:  8b f0                 mov     esi, eax
  00432FD7:  7e 64                 jle     0x43303d
  00432FD9:  8d ab cc 00 00 00     lea     ebp, [ebx + 0xcc]
  00432FDF:  89 74 24 10           mov     dword ptr [esp + 0x10], esi
  00432FE3:  4f                    dec     edi
  00432FE4:  db 44 24 10           fild    dword ptr [esp + 0x10]
  00432FE8:  8d 54 24 30           lea     edx, [esp + 0x30]
  00432FEC:  55                    push    ebp
  00432FED:  52                    push    edx
  00432FEE:  c7 44 24 38 00 00 00 00  mov     dword ptr [esp + 0x38], 0
  00432FF6:  d9 54 24 3c           fst     dword ptr [esp + 0x3c]
  00432FFA:  db 05 64 76 61 00     fild    dword ptr [0x617664]
  00433000:  c7 44 24 40 00 00 00 00  mov     dword ptr [esp + 0x40], 0
  00433008:  c7 44 24 44 00 00 80 3f  mov     dword ptr [esp + 0x44], 0x3f800000
  00433010:  c7 44 24 50 00 00 00 00  mov     dword ptr [esp + 0x50], 0
  00433018:  c7 44 24 54 00 00 80 3f  mov     dword ptr [esp + 0x54], 0x3f800000
  00433020:  d9 5c 24 48           fstp    dword ptr [esp + 0x48]
  00433024:  d9 5c 24 4c           fstp    dword ptr [esp + 0x4c]
  00433028:  e8 03 33 03 00        call    0x466330
  0043302D:  8b 4c 24 18           mov     ecx, dword ptr [esp + 0x18]
  00433031:  83 c4 08              add     esp, 8
  00433034:  03 ce                 add     ecx, esi
  00433036:  4f                    dec     edi
  00433037:  89 4c 24 10           mov     dword ptr [esp + 0x10], ecx
  0043303B:  75 a7                 jne     0x432fe4
  0043303D:  e8 6e db fe ff        call    0x420bb0
  00433042:  39 05 80 dc 60 00     cmp     dword ptr [0x60dc80], eax
  00433048:  0f 85 c3 02 00 00     jne     0x433311
  0043304E:  39 15 84 dc 60 00     cmp     dword ptr [0x60dc84], edx
  00433054:  0f 85 b7 02 00 00     jne     0x433311
  0043305A:  8b 0d b4 b3 60 00     mov     ecx, dword ptr [0x60b3b4]
  00433060:  8d 54 24 1c           lea     edx, [esp + 0x1c]
  00433064:  52                    push    edx
  00433065:  8b 01                 mov     eax, dword ptr [ecx]
  00433067:  ff 50 08              call    dword ptr [eax + 8]
  0043306A:  8b 30                 mov     esi, dword ptr [eax]
  0043306C:  8b 78 04              mov     edi, dword ptr [eax + 4]
  0043306F:  8a 83 08 01 00 00     mov     al, byte ptr [ebx + 0x108]
  00433075:  84 c0                 test    al, al
  00433077:  74 4d                 je      0x4330c6
  00433079:  a1 fc 52 65 00        mov     eax, dword ptr [0x6552fc]
  0043307E:  8d ab 0a 01 00 00     lea     ebp, [ebx + 0x10a]
  00433084:  8b 0c 85 14 6a 5e 00  mov     ecx, dword ptr [eax*4 + 0x5e6a14]
  0043308B:  0f bf 51 08           movsx   edx, word ptr [ecx + 8]
  0043308F:  52                    push    edx
  00433090:  68 b0 b1 5c 00        push    0x5cb1b0
  00433095:  55                    push    ebp
  00433096:  e8 34 c4 16 00        call    0x59f4cf
  0043309B:  8b 0d b4 b3 60 00     mov     ecx, dword ptr [0x60b3b4]
  004330A1:  83 c4 0c              add     esp, 0xc
  004330A4:  8d 47 9c              lea     eax, [edi - 0x64]
  004330A7:  8b 11                 mov     edx, dword ptr [ecx]
  004330A9:  50                    push    eax
  004330AA:  56                    push    esi
  004330AB:  ff 52 0c              call    dword ptr [edx + 0xc]
  004330AE:  8b 0d b4 b3 60 00     mov     ecx, dword ptr [0x60b3b4]
  004330B4:  68 00 00 80 3f        push    0x3f800000
  004330B9:  68 00 00 80 3f        push    0x3f800000
  004330BE:  6a 01                 push    1
  004330C0:  55                    push    ebp
  004330C1:  e8 3a e2 ff ff        call    0x431300
  004330C6:  8a 83 09 01 00 00     mov     al, byte ptr [ebx + 0x109]
  004330CC:  84 c0                 test    al, al
  004330CE:  0f 84 82 00 00 00     je      0x433156
  004330D4:  a1 fc 52 65 00        mov     eax, dword ptr [0x6552fc]
  004330D9:  83 ec 08              sub     esp, 8
  004330DC:  83 ec 08              sub     esp, 8
  004330DF:  8d ab 2a 01 00 00     lea     ebp, [ebx + 0x12a]
  004330E5:  8b 0c 85 14 6a 5e 00  mov     ecx, dword ptr [eax*4 + 0x5e6a14]
  004330EC:  83 ec 08              sub     esp, 8
  004330EF:  81 c1 30 03 00 00     add     ecx, 0x330
  004330F5:  8b 11                 mov     edx, dword ptr [ecx]
  004330F7:  89 54 24 34           mov     dword ptr [esp + 0x34], edx
  004330FB:  8b 41 04              mov     eax, dword ptr [ecx + 4]
  004330FE:  89 44 24 38           mov     dword ptr [esp + 0x38], eax
  00433102:  8b 49 08              mov     ecx, dword ptr [ecx + 8]
  00433105:  89 4c 24 3c           mov     dword ptr [esp + 0x3c], ecx
  00433109:  d9 44 24 3c           fld     dword ptr [esp + 0x3c]
  0043310D:  dd 5c 24 10           fstp    qword ptr [esp + 0x10]
  00433111:  d9 44 24 38           fld     dword ptr [esp + 0x38]
  00433115:  dd 5c 24 08           fstp    qword ptr [esp + 8]
  00433119:  d9 44 24 34           fld     dword ptr [esp + 0x34]
  0043311D:  dd 1c 24              fstp    qword ptr [esp]
  00433120:  68 a0 b1 5c 00        push    0x5cb1a0
  00433125:  55                    push    ebp
  00433126:  e8 a4 c3 16 00        call    0x59f4cf
  0043312B:  8b 0d b4 b3 60 00     mov     ecx, dword ptr [0x60b3b4]
  00433131:  83 c4 20              add     esp, 0x20
  00433134:  8d 47 ce              lea     eax, [edi - 0x32]
  00433137:  8b 11                 mov     edx, dword ptr [ecx]
  00433139:  50                    push    eax
  0043313A:  56                    push    esi
  0043313B:  ff 52 0c              call    dword ptr [edx + 0xc]
  0043313E:  8b 0d b4 b3 60 00     mov     ecx, dword ptr [0x60b3b4]
  00433144:  68 00 00 80 3f        push    0x3f800000
  00433149:  68 00 00 80 3f        push    0x3f800000
  0043314E:  6a 01                 push    1
  00433150:  55                    push    ebp
  00433151:  e8 aa e1 ff ff        call    0x431300
  00433156:  8b 0d b4 b3 60 00     mov     ecx, dword ptr [0x60b3b4]
  0043315C:  57                    push    edi
  0043315D:  56                    push    esi
  0043315E:  8b 01                 mov     eax, dword ptr [ecx]
  00433160:  ff 50 0c              call    dword ptr [eax + 0xc]
  00433163:  a1 74 53 65 00        mov     eax, dword ptr [0x655374]
  00433168:  85 c0                 test    eax, eax
  0043316A:  0f 85 a1 01 00 00     jne     0x433311
  00433170:  68 00 00 80 3f        push    0x3f800000
  00433175:  68 00 00 80 3f        push    0x3f800000
  0043317A:  6a 01                 push    1
  0043317C:  6a 13                 push    0x13
  0043317E:  e8 dd af fe ff        call    0x41e160
  00433183:  50                    push    eax
  00433184:  e8 d7 21 10 00        call    0x535360
  00433189:  8b 8b d4 00 00 00     mov     ecx, dword ptr [ebx + 0xd4]
  0043318F:  83 c4 08              add     esp, 8
  00433192:  50                    push    eax
  00433193:  e8 68 e1 ff ff        call    0x431300
  00433198:  8b 0d d0 52 65 00     mov     ecx, dword ptr [0x6552d0]
  0043319E:  8d b3 fc 00 00 00     lea     esi, [ebx + 0xfc]
  004331A4:  6a 0a                 push    0xa
  004331A6:  56                    push    esi
  004331A7:  51                    push    ecx
  004331A8:  e8 0f cd 16 00        call    0x59febc
  004331AD:  8b 8b dc 00 00 00     mov     ecx, dword ptr [ebx + 0xdc]
  004331B3:  83 c4 0c              add     esp, 0xc
  004331B6:  8d 44 24 1c           lea     eax, [esp + 0x1c]
  004331BA:  8b 11                 mov     edx, dword ptr [ecx]
  004331BC:  50                    push    eax
  004331BD:  ff 52 08              call    dword ptr [edx + 8]
  004331C0:  8b 78 04              mov     edi, dword ptr [eax + 4]
  004331C3:  8b 08                 mov     ecx, dword ptr [eax]
  004331C5:  8b d7                 mov     edx, edi
  004331C7:  89 4c 24 28           mov     dword ptr [esp + 0x28], ecx
  004331CB:  8b e9                 mov     ebp, ecx
  004331CD:  8d 44 24 58           lea     eax, [esp + 0x58]
  004331D1:  89 54 24 20           mov     dword ptr [esp + 0x20], edx
  004331D5:  8d 4c 24 10           lea     ecx, [esp + 0x10]
  004331D9:  50                    push    eax
  004331DA:  8d 54 24 58           lea     edx, [esp + 0x58]
  004331DE:  51                    push    ecx
  004331DF:  8b 8b dc 00 00 00     mov     ecx, dword ptr [ebx + 0xdc]
  004331E5:  8d 44 24 58           lea     eax, [esp + 0x58]
  004331E9:  52                    push    edx
  004331EA:  50                    push    eax
  004331EB:  56                    push    esi
  004331EC:  89 7c 24 40           mov     dword ptr [esp + 0x40], edi
  004331F0:  e8 5b e2 ff ff        call    0x431450
  004331F5:  e8 56 d7 fe ff        call    0x420950
  004331FA:  db 44 24 28           fild    dword ptr [esp + 0x28]
  004331FE:  d9 44 24 10           fld     dword ptr [esp + 0x10]
  00433202:  89 44 24 14           mov     dword ptr [esp + 0x14], eax
  00433206:  89 54 24 18           mov     dword ptr [esp + 0x18], edx
  0043320A:  d8 74 24 14           fdiv    dword ptr [esp + 0x14]
  0043320E:  de e9                 fsubp   st(1)
  00433210:  e8 93 c2 16 00        call    0x59f4a8