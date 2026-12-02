; Module: nfsnet.c
; Total Matched Functions: 6
; Target: Porsche.exe

; Function: sub_0048CF80
; Address:  0x0048CF80 - 0x0048D375 (1013 bytes)
; Module:   nfsnet.c
; Target:   Porsche.exe (MSVC 6.0 / Win32 PE)
.intel_syntax noprefix
_sub_0048CF80:
  0048CF80:  a1 50 6b 62 00        mov     eax, dword ptr [0x626b50]
  0048CF85:  53                    push    ebx
  0048CF86:  56                    push    esi
  0048CF87:  33 db                 xor     ebx, ebx
  0048CF89:  8b f1                 mov     esi, ecx
  0048CF8B:  53                    push    ebx
  0048CF8C:  8b 88 dc 00 00 00     mov     ecx, dword ptr [eax + 0xdc]
  0048CF92:  53                    push    ebx
  0048CF93:  68 00 00 00 80        push    0x80000000
  0048CF98:  51                    push    ecx
  0048CF99:  8b 4e 0c              mov     ecx, dword ptr [esi + 0xc]
  0048CF9C:  68 bd 00 00 00        push    0xbd
  0048CFA1:  e8 8a fb ff ff        call    0x48cb30
  0048CFA6:  68 7c e7 5c 00        push    0x5ce77c
  0048CFAB:  6a 05                 push    5
  0048CFAD:  e8 ce 02 0d 00        call    0x55d280
  0048CFB2:  83 c4 08              add     esp, 8
  0048CFB5:  6a ff                 push    -1
  0048CFB7:  e8 f4 72 01 00        call    0x4a42b0
  0048CFBC:  a1 50 6b 62 00        mov     eax, dword ptr [0x626b50]
  0048CFC1:  83 c4 04              add     esp, 4
  0048CFC4:  3b c3                 cmp     eax, ebx
  0048CFC6:  74 6d                 je      0x48d035
  0048CFC8:  8b 48 08              mov     ecx, dword ptr [eax + 8]
  0048CFCB:  3b cb                 cmp     ecx, ebx
  0048CFCD:  74 66                 je      0x48d035
  0048CFCF:  38 98 bf 00 00 00     cmp     byte ptr [eax + 0xbf], bl
  0048CFD5:  75 0c                 jne     0x48cfe3
  0048CFD7:  38 98 c5 00 00 00     cmp     byte ptr [eax + 0xc5], bl
  0048CFDD:  0f 85 ef 01 00 00     jne     0x48d1d2
  0048CFE3:  3b cb                 cmp     ecx, ebx
  0048CFE5:  74 4e                 je      0x48d035
  0048CFE7:  38 98 bf 00 00 00     cmp     byte ptr [eax + 0xbf], bl
  0048CFED:  75 46                 jne     0x48d035
  0048CFEF:  38 98 be 00 00 00     cmp     byte ptr [eax + 0xbe], bl
  0048CFF5:  74 3e                 je      0x48d035
  0048CFF7:  39 98 dc 00 00 00     cmp     dword ptr [eax + 0xdc], ebx
  0048CFFD:  7c 36                 jl      0x48d035
  0048CFFF:  e8 8c 15 0d 00        call    0x55e590
  0048D004:  83 f8 1b              cmp     eax, 0x1b
  0048D007:  74 2c                 je      0x48d035
  0048D009:  6a 01                 push    1
  0048D00B:  e8 60 0d 0d 00        call    0x55dd70
  0048D010:  53                    push    ebx
  0048D011:  e8 8a 7c 0a 00        call    0x534ca0
  0048D016:  66 0f b6 86 e5 00 00 00  movzx   ax, byte ptr [esi + 0xe5]
  0048D01E:  66 8b 96 e6 00 00 00  mov     dx, word ptr [esi + 0xe6]
  0048D025:  83 c4 08              add     esp, 8
  0048D028:  23 d0                 and     edx, eax
  0048D02A:  66 3b d0              cmp     dx, ax
  0048D02D:  0f 84 87 00 00 00     je      0x48d0ba
  0048D033:  eb 80                 jmp     0x48cfb5
  0048D035:  68 38 e7 5c 00        push    0x5ce738
  0048D03A:  6a 05                 push    5
  0048D03C:  e8 3f 02 0d 00        call    0x55d280
  0048D041:  a1 50 6b 62 00        mov     eax, dword ptr [0x626b50]
  0048D046:  83 c4 08              add     esp, 8
  0048D049:  3b c3                 cmp     eax, ebx
  0048D04B:  0f 84 81 01 00 00     je      0x48d1d2
  0048D051:  39 58 08              cmp     dword ptr [eax + 8], ebx
  0048D054:  0f 84 78 01 00 00     je      0x48d1d2
  0048D05A:  38 98 bf 00 00 00     cmp     byte ptr [eax + 0xbf], bl
  0048D060:  0f 85 6c 01 00 00     jne     0x48d1d2
  0048D066:  38 98 be 00 00 00     cmp     byte ptr [eax + 0xbe], bl
  0048D06C:  0f 84 60 01 00 00     je      0x48d1d2
  0048D072:  39 98 dc 00 00 00     cmp     dword ptr [eax + 0xdc], ebx
  0048D078:  0f 8c 54 01 00 00     jl      0x48d1d2
  0048D07E:  38 98 c5 00 00 00     cmp     byte ptr [eax + 0xc5], bl
  0048D084:  0f 85 48 01 00 00     jne     0x48d1d2
  0048D08A:  c6 80 c5 00 00 00 01  mov     byte ptr [eax + 0xc5], 1
  0048D091:  a1 50 6b 62 00        mov     eax, dword ptr [0x626b50]
  0048D096:  6a ff                 push    -1
  0048D098:  6a fe                 push    -2
  0048D09A:  c6 80 bc 00 00 00 01  mov     byte ptr [eax + 0xbc], 1
  0048D0A1:  8b 0d 50 6b 62 00     mov     ecx, dword ptr [0x626b50]
  0048D0A7:  88 99 c4 00 00 00     mov     byte ptr [ecx + 0xc4], bl
  0048D0AD:  e8 0e 09 00 00        call    0x48d9c0
  0048D0B2:  83 c4 08              add     esp, 8
  0048D0B5:  32 c0                 xor     al, al
  0048D0B7:  5e                    pop     esi
  0048D0B8:  5b                    pop     ebx
  0048D0B9:  c3                    ret     
  0048D0BA:  8b 15 50 6b 62 00     mov     edx, dword ptr [0x626b50]
  0048D0C0:  8b 4e 0c              mov     ecx, dword ptr [esi + 0xc]
  0048D0C3:  53                    push    ebx
  0048D0C4:  53                    push    ebx
  0048D0C5:  8b 82 dc 00 00 00     mov     eax, dword ptr [edx + 0xdc]
  0048D0CB:  68 00 00 00 80        push    0x80000000
  0048D0D0:  83 c0 08              add     eax, 8
  0048D0D3:  50                    push    eax
  0048D0D4:  68 bd 00 00 00        push    0xbd
  0048D0D9:  e8 52 fa ff ff        call    0x48cb30
  0048D0DE:  68 68 e7 5c 00        push    0x5ce768
  0048D0E3:  6a 05                 push    5
  0048D0E5:  e8 96 01 0d 00        call    0x55d280
  0048D0EA:  83 c4 08              add     esp, 8
  0048D0ED:  6a ff                 push    -1
  0048D0EF:  e8 bc 71 01 00        call    0x4a42b0
  0048D0F4:  a1 50 6b 62 00        mov     eax, dword ptr [0x626b50]
  0048D0F9:  83 c4 04              add     esp, 4
  0048D0FC:  3b c3                 cmp     eax, ebx
  0048D0FE:  74 6a                 je      0x48d16a
  0048D100:  8b 48 08              mov     ecx, dword ptr [eax + 8]
  0048D103:  3b cb                 cmp     ecx, ebx
  0048D105:  74 63                 je      0x48d16a
  0048D107:  38 98 bf 00 00 00     cmp     byte ptr [eax + 0xbf], bl
  0048D10D:  75 0c                 jne     0x48d11b
  0048D10F:  38 98 c5 00 00 00     cmp     byte ptr [eax + 0xc5], bl
  0048D115:  0f 85 b7 00 00 00     jne     0x48d1d2
  0048D11B:  3b cb                 cmp     ecx, ebx
  0048D11D:  74 4b                 je      0x48d16a
  0048D11F:  38 98 bf 00 00 00     cmp     byte ptr [eax + 0xbf], bl
  0048D125:  75 43                 jne     0x48d16a
  0048D127:  38 98 be 00 00 00     cmp     byte ptr [eax + 0xbe], bl
  0048D12D:  74 3b                 je      0x48d16a
  0048D12F:  39 98 dc 00 00 00     cmp     dword ptr [eax + 0xdc], ebx
  0048D135:  7c 33                 jl      0x48d16a
  0048D137:  e8 54 14 0d 00        call    0x55e590
  0048D13C:  83 f8 1b              cmp     eax, 0x1b
  0048D13F:  74 29                 je      0x48d16a
  0048D141:  6a 01                 push    1
  0048D143:  e8 28 0c 0d 00        call    0x55dd70
  0048D148:  53                    push    ebx
  0048D149:  e8 52 7b 0a 00        call    0x534ca0
  0048D14E:  66 0f b6 86 e5 00 00 00  movzx   ax, byte ptr [esi + 0xe5]
  0048D156:  33 c9                 xor     ecx, ecx
  0048D158:  83 c4 08              add     esp, 8
  0048D15B:  8a 8e e7 00 00 00     mov     cl, byte ptr [esi + 0xe7]
  0048D161:  23 c8                 and     ecx, eax
  0048D163:  66 3b c8              cmp     cx, ax
  0048D166:  74 6f                 je      0x48d1d7
  0048D168:  eb 83                 jmp     0x48d0ed
  0048D16A:  68 38 e7 5c 00        push    0x5ce738
  0048D16F:  6a 05                 push    5
  0048D171:  e8 0a 01 0d 00        call    0x55d280
  0048D176:  a1 50 6b 62 00        mov     eax, dword ptr [0x626b50]
  0048D17B:  83 c4 08              add     esp, 8
  0048D17E:  3b c3                 cmp     eax, ebx
  0048D180:  74 50                 je      0x48d1d2
  0048D182:  39 58 08              cmp     dword ptr [eax + 8], ebx
  0048D185:  74 4b                 je      0x48d1d2
  0048D187:  38 98 bf 00 00 00     cmp     byte ptr [eax + 0xbf], bl
  0048D18D:  75 43                 jne     0x48d1d2
  0048D18F:  38 98 be 00 00 00     cmp     byte ptr [eax + 0xbe], bl
  0048D195:  74 3b                 je      0x48d1d2
  0048D197:  39 98 dc 00 00 00     cmp     dword ptr [eax + 0xdc], ebx
  0048D19D:  7c 33                 jl      0x48d1d2
  0048D19F:  38 98 c5 00 00 00     cmp     byte ptr [eax + 0xc5], bl
  0048D1A5:  75 2b                 jne     0x48d1d2
  0048D1A7:  c6 80 c5 00 00 00 01  mov     byte ptr [eax + 0xc5], 1
  0048D1AE:  8b 15 50 6b 62 00     mov     edx, dword ptr [0x626b50]
  0048D1B4:  6a ff                 push    -1
  0048D1B6:  6a fe                 push    -2
  0048D1B8:  c6 82 bc 00 00 00 01  mov     byte ptr [edx + 0xbc], 1
  0048D1BF:  a1 50 6b 62 00        mov     eax, dword ptr [0x626b50]
  0048D1C4:  88 98 c4 00 00 00     mov     byte ptr [eax + 0xc4], bl
  0048D1CA:  e8 f1 07 00 00        call    0x48d9c0
  0048D1CF:  83 c4 08              add     esp, 8
  0048D1D2:  5e                    pop     esi
  0048D1D3:  32 c0                 xor     al, al
  0048D1D5:  5b                    pop     ebx
  0048D1D6:  c3                    ret     
  0048D1D7:  8b 0d 50 6b 62 00     mov     ecx, dword ptr [0x626b50]
  0048D1DD:  53                    push    ebx
  0048D1DE:  53                    push    ebx
  0048D1DF:  68 00 00 00 80        push    0x80000000
  0048D1E4:  8b 91 dc 00 00 00     mov     edx, dword ptr [ecx + 0xdc]
  0048D1EA:  8b 4e 0c              mov     ecx, dword ptr [esi + 0xc]
  0048D1ED:  52                    push    edx
  0048D1EE:  68 bd 00 00 00        push    0xbd
  0048D1F3:  e8 38 f9 ff ff        call    0x48cb30
  0048D1F8:  68 54 e7 5c 00        push    0x5ce754
  0048D1FD:  6a 05                 push    5
  0048D1FF:  e8 7c 00 0d 00        call    0x55d280
  0048D204:  83 c4 08              add     esp, 8
  0048D207:  6a ff                 push    -1
  0048D209:  e8 a2 70 01 00        call    0x4a42b0
  0048D20E:  a1 50 6b 62 00        mov     eax, dword ptr [0x626b50]
  0048D213:  83 c4 04              add     esp, 4
  0048D216:  3b c3                 cmp     eax, ebx
  0048D218:  74 67                 je      0x48d281
  0048D21A:  8b 48 08              mov     ecx, dword ptr [eax + 8]
  0048D21D:  3b cb                 cmp     ecx, ebx
  0048D21F:  74 60                 je      0x48d281
  0048D221:  38 98 bf 00 00 00     cmp     byte ptr [eax + 0xbf], bl
  0048D227:  75 0c                 jne     0x48d235
  0048D229:  38 98 c5 00 00 00     cmp     byte ptr [eax + 0xc5], bl
  0048D22F:  0f 85 95 02 00 00     jne     0x48d4ca
  0048D235:  3b cb                 cmp     ecx, ebx
  0048D237:  74 48                 je      0x48d281
  0048D239:  38 98 bf 00 00 00     cmp     byte ptr [eax + 0xbf], bl
  0048D23F:  75 40                 jne     0x48d281
  0048D241:  38 98 be 00 00 00     cmp     byte ptr [eax + 0xbe], bl
  0048D247:  74 38                 je      0x48d281
  0048D249:  39 98 dc 00 00 00     cmp     dword ptr [eax + 0xdc], ebx
  0048D24F:  7c 30                 jl      0x48d281
  0048D251:  e8 3a 13 0d 00        call    0x55e590
  0048D256:  83 f8 1b              cmp     eax, 0x1b
  0048D259:  74 26                 je      0x48d281
  0048D25B:  6a 01                 push    1
  0048D25D:  e8 0e 0b 0d 00        call    0x55dd70
  0048D262:  53                    push    ebx
  0048D263:  e8 38 7a 0a 00        call    0x534ca0
  0048D268:  8a 86 e5 00 00 00     mov     al, byte ptr [esi + 0xe5]
  0048D26E:  8a 8e e6 00 00 00     mov     cl, byte ptr [esi + 0xe6]
  0048D274:  83 c4 08              add     esp, 8
  0048D277:  84 c1                 test    cl, al
  0048D279:  0f 84 dc 00 00 00     je      0x48d35b
  0048D27F:  eb 86                 jmp     0x48d207
  0048D281:  68 38 e7 5c 00        push    0x5ce738
  0048D286:  6a 05                 push    5
  0048D288:  e8 f3 ff 0c 00        call    0x55d280
  0048D28D:  a1 50 6b 62 00        mov     eax, dword ptr [0x626b50]
  0048D292:  83 c4 08              add     esp, 8
  0048D295:  3b c3                 cmp     eax, ebx
  0048D297:  0f 84 2d 02 00 00     je      0x48d4ca
  0048D29D:  39 58 08              cmp     dword ptr [eax + 8], ebx
  0048D2A0:  0f 84 24 02 00 00     je      0x48d4ca
  0048D2A6:  38 98 bf 00 00 00     cmp     byte ptr [eax + 0xbf], bl
  0048D2AC:  0f 85 18 02 00 00     jne     0x48d4ca
  0048D2B2:  38 98 be 00 00 00     cmp     byte ptr [eax + 0xbe], bl
  0048D2B8:  0f 84 0c 02 00 00     je      0x48d4ca
  0048D2BE:  39 98 dc 00 00 00     cmp     dword ptr [eax + 0xdc], ebx
  0048D2C4:  0f 8c 00 02 00 00     jl      0x48d4ca
  0048D2CA:  38 98 c5 00 00 00     cmp     byte ptr [eax + 0xc5], bl
  0048D2D0:  0f 85 f4 01 00 00     jne     0x48d4ca
  0048D2D6:  c6 80 c5 00 00 00 01  mov     byte ptr [eax + 0xc5], 1
  0048D2DD:  8b 0d 50 6b 62 00     mov     ecx, dword ptr [0x626b50]
  0048D2E3:  c6 81 bc 00 00 00 01  mov     byte ptr [ecx + 0xbc], 1
  0048D2EA:  8b 15 50 6b 62 00     mov     edx, dword ptr [0x626b50]
  0048D2F0:  88 9a c4 00 00 00     mov     byte ptr [edx + 0xc4], bl
  0048D2F6:  a1 50 6b 62 00        mov     eax, dword ptr [0x626b50]
  0048D2FB:  3b c3                 cmp     eax, ebx
  0048D2FD:  0f 84 c7 01 00 00     je      0x48d4ca
  0048D303:  39 58 08              cmp     dword ptr [eax + 8], ebx
  0048D306:  0f 84 be 01 00 00     je      0x48d4ca
  0048D30C:  38 98 bf 00 00 00     cmp     byte ptr [eax + 0xbf], bl
  0048D312:  0f 85 b2 01 00 00     jne     0x48d4ca
  0048D318:  8b 70 10              mov     esi, dword ptr [eax + 0x10]
  0048D31B:  8b 06                 mov     eax, dword ptr [esi]
  0048D31D:  50                    push    eax
  0048D31E:  e8 4d 35 0a 00        call    0x530870
  0048D323:  8b 0d 50 6b 62 00     mov     ecx, dword ptr [0x626b50]
  0048D329:  83 c4 04              add     esp, 4
  0048D32C:  8b 49 0c              mov     ecx, dword ptr [ecx + 0xc]
  0048D32F:  53                    push    ebx
  0048D330:  6a ff                 push    -1
  0048D332:  6a fe                 push    -2
  0048D334:  68 b7 00 00 00        push    0xb7
  0048D339:  e8 a2 01 00 00        call    0x48d4e0
  0048D33E:  8b 15 50 6b 62 00     mov     edx, dword ptr [0x626b50]
  0048D344:  c6 82 bd 00 00 00 01  mov     byte ptr [edx + 0xbd], 1
  0048D34B:  8b 06                 mov     eax, dword ptr [esi]
  0048D34D:  50                    push    eax
  0048D34E:  e8 2d 35 0a 00        call    0x530880
  0048D353:  83 c4 04              add     esp, 4
  0048D356:  32 c0                 xor     al, al
  0048D358:  5e                    pop     esi
  0048D359:  5b                    pop     ebx
  0048D35A:  c3                    ret     
  0048D35B:  8b 0d 50 6b 62 00     mov     ecx, dword ptr [0x626b50]
  0048D361:  53                    push    ebx
  0048D362:  53                    push    ebx
  0048D363:  68 00 00 00 80        push    0x80000000
  0048D368:  8b 91 dc 00 00 00     mov     edx, dword ptr [ecx + 0xdc]
  0048D36E:  8b 4e 0c              mov     ecx, dword ptr [esi + 0xc]
  0048D371:  83 c2 08              add     edx, 8
  0048D374:  52                    push    edx

; Function: sub_0048D9C0
; Address:  0x0048D9C0 - 0x0048DA30 (112 bytes)
; Module:   nfsnet.c
; Target:   Porsche.exe (MSVC 6.0 / Win32 PE)
.intel_syntax noprefix
_sub_0048D9C0:
  0048D9C0:  a1 50 6b 62 00        mov     eax, dword ptr [0x626b50]
  0048D9C5:  85 c0                 test    eax, eax
  0048D9C7:  74 59                 je      0x48da22
  0048D9C9:  8b 48 08              mov     ecx, dword ptr [eax + 8]
  0048D9CC:  85 c9                 test    ecx, ecx
  0048D9CE:  74 52                 je      0x48da22
  0048D9D0:  8a 88 bf 00 00 00     mov     cl, byte ptr [eax + 0xbf]
  0048D9D6:  84 c9                 test    cl, cl
  0048D9D8:  75 48                 jne     0x48da22
  0048D9DA:  56                    push    esi
  0048D9DB:  8b 70 10              mov     esi, dword ptr [eax + 0x10]
  0048D9DE:  8b 06                 mov     eax, dword ptr [esi]
  0048D9E0:  50                    push    eax
  0048D9E1:  e8 8a 2e 0a 00        call    0x530870
  0048D9E6:  8b 4c 24 10           mov     ecx, dword ptr [esp + 0x10]
  0048D9EA:  8b 54 24 0c           mov     edx, dword ptr [esp + 0xc]
  0048D9EE:  a1 50 6b 62 00        mov     eax, dword ptr [0x626b50]
  0048D9F3:  83 c4 04              add     esp, 4
  0048D9F6:  6a 00                 push    0
  0048D9F8:  6a 00                 push    0
  0048D9FA:  51                    push    ecx
  0048D9FB:  8b 48 0c              mov     ecx, dword ptr [eax + 0xc]
  0048D9FE:  52                    push    edx
  0048D9FF:  68 b7 00 00 00        push    0xb7
  0048DA04:  e8 27 f1 ff ff        call    0x48cb30
  0048DA09:  8b 0d 50 6b 62 00     mov     ecx, dword ptr [0x626b50]
  0048DA0F:  c6 81 bd 00 00 00 01  mov     byte ptr [ecx + 0xbd], 1
  0048DA16:  8b 16                 mov     edx, dword ptr [esi]
  0048DA18:  52                    push    edx
  0048DA19:  e8 62 2e 0a 00        call    0x530880
  0048DA1E:  83 c4 04              add     esp, 4
  0048DA21:  5e                    pop     esi
  0048DA22:  c3                    ret     
  0048DA23:  90                    nop     
  0048DA24:  90                    nop     
  0048DA25:  90                    nop     
  0048DA26:  90                    nop     
  0048DA27:  90                    nop     
  0048DA28:  90                    nop     
  0048DA29:  90                    nop     
  0048DA2A:  90                    nop     
  0048DA2B:  90                    nop     
  0048DA2C:  90                    nop     
  0048DA2D:  90                    nop     
  0048DA2E:  90                    nop     
  0048DA2F:  90                    nop     

; Function: sub_0048DA30
; Address:  0x0048DA30 - 0x0048DB10 (224 bytes)
; Module:   nfsnet.c
; Target:   Porsche.exe (MSVC 6.0 / Win32 PE)
.intel_syntax noprefix
_sub_0048DA30:
  0048DA30:  a1 50 6b 62 00        mov     eax, dword ptr [0x626b50]
  0048DA35:  85 c0                 test    eax, eax
  0048DA37:  0f 84 cc 00 00 00     je      0x48db09
  0048DA3D:  8b 48 08              mov     ecx, dword ptr [eax + 8]
  0048DA40:  85 c9                 test    ecx, ecx
  0048DA42:  0f 84 c1 00 00 00     je      0x48db09
  0048DA48:  8a 88 bf 00 00 00     mov     cl, byte ptr [eax + 0xbf]
  0048DA4E:  84 c9                 test    cl, cl
  0048DA50:  0f 85 b3 00 00 00     jne     0x48db09
  0048DA56:  8a 88 bd 00 00 00     mov     cl, byte ptr [eax + 0xbd]
  0048DA5C:  56                    push    esi
  0048DA5D:  84 c9                 test    cl, cl
  0048DA5F:  75 46                 jne     0x48daa7
  0048DA61:  8b 70 10              mov     esi, dword ptr [eax + 0x10]
  0048DA64:  8b 06                 mov     eax, dword ptr [esi]
  0048DA66:  50                    push    eax
  0048DA67:  e8 04 2e 0a 00        call    0x530870
  0048DA6C:  8b 0d 50 6b 62 00     mov     ecx, dword ptr [0x626b50]
  0048DA72:  83 c4 04              add     esp, 4
  0048DA75:  8b 49 0c              mov     ecx, dword ptr [ecx + 0xc]
  0048DA78:  6a 00                 push    0
  0048DA7A:  6a 00                 push    0
  0048DA7C:  6a ff                 push    -1
  0048DA7E:  6a ff                 push    -1
  0048DA80:  68 b7 00 00 00        push    0xb7
  0048DA85:  e8 a6 f0 ff ff        call    0x48cb30
  0048DA8A:  8b 15 50 6b 62 00     mov     edx, dword ptr [0x626b50]
  0048DA90:  c6 82 bd 00 00 00 01  mov     byte ptr [edx + 0xbd], 1
  0048DA97:  8b 06                 mov     eax, dword ptr [esi]
  0048DA99:  50                    push    eax
  0048DA9A:  e8 e1 2d 0a 00        call    0x530880
  0048DA9F:  a1 50 6b 62 00        mov     eax, dword ptr [0x626b50]
  0048DAA4:  83 c4 04              add     esp, 4
  0048DAA7:  85 c0                 test    eax, eax
  0048DAA9:  74 56                 je      0x48db01
  0048DAAB:  8b 48 08              mov     ecx, dword ptr [eax + 8]
  0048DAAE:  85 c9                 test    ecx, ecx
  0048DAB0:  74 4f                 je      0x48db01
  0048DAB2:  8a 88 bf 00 00 00     mov     cl, byte ptr [eax + 0xbf]
  0048DAB8:  84 c9                 test    cl, cl
  0048DABA:  75 45                 jne     0x48db01
  0048DABC:  8b 70 10              mov     esi, dword ptr [eax + 0x10]
  0048DABF:  8b 0e                 mov     ecx, dword ptr [esi]
  0048DAC1:  51                    push    ecx
  0048DAC2:  e8 a9 2d 0a 00        call    0x530870
  0048DAC7:  8b 15 50 6b 62 00     mov     edx, dword ptr [0x626b50]
  0048DACD:  83 c4 04              add     esp, 4
  0048DAD0:  8b 4a 0c              mov     ecx, dword ptr [edx + 0xc]
  0048DAD3:  6a 00                 push    0
  0048DAD5:  6a 00                 push    0
  0048DAD7:  6a ff                 push    -1
  0048DAD9:  6a fe                 push    -2
  0048DADB:  68 b7 00 00 00        push    0xb7
  0048DAE0:  e8 4b f0 ff ff        call    0x48cb30
  0048DAE5:  a1 50 6b 62 00        mov     eax, dword ptr [0x626b50]
  0048DAEA:  c6 80 bd 00 00 00 01  mov     byte ptr [eax + 0xbd], 1
  0048DAF1:  8b 0e                 mov     ecx, dword ptr [esi]
  0048DAF3:  51                    push    ecx
  0048DAF4:  e8 87 2d 0a 00        call    0x530880
  0048DAF9:  a1 50 6b 62 00        mov     eax, dword ptr [0x626b50]
  0048DAFE:  83 c4 04              add     esp, 4
  0048DB01:  c6 80 bc 00 00 00 01  mov     byte ptr [eax + 0xbc], 1
  0048DB08:  5e                    pop     esi
  0048DB09:  c3                    ret     
  0048DB0A:  90                    nop     
  0048DB0B:  90                    nop     
  0048DB0C:  90                    nop     
  0048DB0D:  90                    nop     
  0048DB0E:  90                    nop     
  0048DB0F:  90                    nop     

; Function: sub_0048DC10
; Address:  0x0048DC10 - 0x0048E04D (1085 bytes)
; Module:   nfsnet.c
; Target:   Porsche.exe (MSVC 6.0 / Win32 PE)
.intel_syntax noprefix
_sub_0048DC10:
  0048DC10:  81 ec 88 00 00 00     sub     esp, 0x88
  0048DC16:  53                    push    ebx
  0048DC17:  55                    push    ebp
  0048DC18:  8b e9                 mov     ebp, ecx
  0048DC1A:  33 db                 xor     ebx, ebx
  0048DC1C:  8b 0d 50 6b 62 00     mov     ecx, dword ptr [0x626b50]
  0048DC22:  8b 45 28              mov     eax, dword ptr [ebp + 0x28]
  0048DC25:  3b cb                 cmp     ecx, ebx
  0048DC27:  0f 84 ba 04 00 00     je      0x48e0e7
  0048DC2D:  3b c3                 cmp     eax, ebx
  0048DC2F:  75 0a                 jne     0x48dc3b
  0048DC31:  39 19                 cmp     dword ptr [ecx], ebx
  0048DC33:  0f 84 ae 04 00 00     je      0x48e0e7
  0048DC39:  eb 2a                 jmp     0x48dc65
  0048DC3B:  83 f8 01              cmp     eax, 1
  0048DC3E:  75 0b                 jne     0x48dc4b
  0048DC40:  39 59 04              cmp     dword ptr [ecx + 4], ebx
  0048DC43:  0f 84 9e 04 00 00     je      0x48e0e7
  0048DC49:  eb 1a                 jmp     0x48dc65
  0048DC4B:  83 f8 02              cmp     eax, 2
  0048DC4E:  0f 85 93 04 00 00     jne     0x48e0e7
  0048DC54:  53                    push    ebx
  0048DC55:  e8 46 f5 0c 00        call    0x55d1a0
  0048DC5A:  83 c4 04              add     esp, 4
  0048DC5D:  85 c0                 test    eax, eax
  0048DC5F:  0f 84 82 04 00 00     je      0x48e0e7
  0048DC65:  8b cd                 mov     ecx, ebp
  0048DC67:  e8 d4 fe ff ff        call    0x48db40
  0048DC6C:  8b 84 24 94 00 00 00  mov     eax, dword ptr [esp + 0x94]
  0048DC73:  6a 34                 push    0x34
  0048DC75:  3b c3                 cmp     eax, ebx
  0048DC77:  75 30                 jne     0x48dca9
  0048DC79:  8d 44 24 60           lea     eax, [esp + 0x60]
  0048DC7D:  53                    push    ebx
  0048DC7E:  50                    push    eax
  0048DC7F:  e8 dc cb 0a 00        call    0x53a860
  0048DC84:  6a 1f                 push    0x1f
  0048DC86:  8d 4c 24 6c           lea     ecx, [esp + 0x6c]
  0048DC8A:  68 b4 e6 5c 00        push    0x5ce6b4
  0048DC8F:  51                    push    ecx
  0048DC90:  e8 1b 31 11 00        call    0x5a0db0
  0048DC95:  83 c4 18              add     esp, 0x18
  0048DC98:  88 5c 24 7b           mov     byte ptr [esp + 0x7b], bl
  0048DC9C:  c7 84 24 8c 00 00 00 08 00 00 00  mov     dword ptr [esp + 0x8c], 8
  0048DCA7:  eb 0e                 jmp     0x48dcb7
  0048DCA9:  8d 54 24 60           lea     edx, [esp + 0x60]
  0048DCAD:  50                    push    eax
  0048DCAE:  52                    push    edx
  0048DCAF:  e8 ec 2c 0a 00        call    0x5309a0
  0048DCB4:  83 c4 0c              add     esp, 0xc
  0048DCB7:  56                    push    esi
  0048DCB8:  57                    push    edi
  0048DCB9:  8d 7c 24 64           lea     edi, [esp + 0x64]
  0048DCBD:  83 c9 ff              or      ecx, 0xffffffff
  0048DCC0:  33 c0                 xor     eax, eax
  0048DCC2:  f2 ae                 repne scasb al, byte ptr es:[edi]
  0048DCC4:  f7 d1                 not     ecx
  0048DCC6:  49                    dec     ecx
  0048DCC7:  75 24                 jne     0x48dced
  0048DCC9:  bf a4 e7 5c 00        mov     edi, 0x5ce7a4
  0048DCCE:  83 c9 ff              or      ecx, 0xffffffff
  0048DCD1:  f2 ae                 repne scasb al, byte ptr es:[edi]
  0048DCD3:  f7 d1                 not     ecx
  0048DCD5:  2b f9                 sub     edi, ecx
  0048DCD7:  8d 54 24 64           lea     edx, [esp + 0x64]
  0048DCDB:  8b c1                 mov     eax, ecx
  0048DCDD:  8b f7                 mov     esi, edi
  0048DCDF:  8b fa                 mov     edi, edx
  0048DCE1:  c1 e9 02              shr     ecx, 2
  0048DCE4:  f3 a5                 rep movsd dword ptr es:[edi], dword ptr [esi]
  0048DCE6:  8b c8                 mov     ecx, eax
  0048DCE8:  83 e1 03              and     ecx, 3
  0048DCEB:  f3 a4                 rep movsb byte ptr es:[edi], byte ptr [esi]
  0048DCED:  bf 6c e6 5c 00        mov     edi, 0x5ce66c
  0048DCF2:  83 c9 ff              or      ecx, 0xffffffff
  0048DCF5:  33 c0                 xor     eax, eax
  0048DCF7:  8d 54 24 64           lea     edx, [esp + 0x64]
  0048DCFB:  f2 ae                 repne scasb al, byte ptr es:[edi]
  0048DCFD:  f7 d1                 not     ecx
  0048DCFF:  2b f9                 sub     edi, ecx
  0048DD01:  8b f7                 mov     esi, edi
  0048DD03:  8b fa                 mov     edi, edx
  0048DD05:  8b d1                 mov     edx, ecx
  0048DD07:  83 c9 ff              or      ecx, 0xffffffff
  0048DD0A:  f2 ae                 repne scasb al, byte ptr es:[edi]
  0048DD0C:  8b ca                 mov     ecx, edx
  0048DD0E:  4f                    dec     edi
  0048DD0F:  c1 e9 02              shr     ecx, 2
  0048DD12:  f3 a5                 rep movsd dword ptr es:[edi], dword ptr [esi]
  0048DD14:  a1 50 6b 62 00        mov     eax, dword ptr [0x626b50]
  0048DD19:  8b ca                 mov     ecx, edx
  0048DD1B:  83 e1 03              and     ecx, 3
  0048DD1E:  3b c3                 cmp     eax, ebx
  0048DD20:  f3 a4                 rep movsb byte ptr es:[edi], byte ptr [esi]
  0048DD22:  8d 78 2c              lea     edi, [eax + 0x2c]
  0048DD25:  75 05                 jne     0x48dd2c
  0048DD27:  bf a0 e7 5c 00        mov     edi, 0x5ce7a0
  0048DD2C:  83 c9 ff              or      ecx, 0xffffffff
  0048DD2F:  33 c0                 xor     eax, eax
  0048DD31:  f2 ae                 repne scasb al, byte ptr es:[edi]
  0048DD33:  f7 d1                 not     ecx
  0048DD35:  2b f9                 sub     edi, ecx
  0048DD37:  8d 54 24 64           lea     edx, [esp + 0x64]
  0048DD3B:  8b f7                 mov     esi, edi
  0048DD3D:  8b fa                 mov     edi, edx
  0048DD3F:  8b d1                 mov     edx, ecx
  0048DD41:  83 c9 ff              or      ecx, 0xffffffff
  0048DD44:  f2 ae                 repne scasb al, byte ptr es:[edi]
  0048DD46:  8b ca                 mov     ecx, edx
  0048DD48:  4f                    dec     edi
  0048DD49:  c1 e9 02              shr     ecx, 2
  0048DD4C:  f3 a5                 rep movsd dword ptr es:[edi], dword ptr [esi]
  0048DD4E:  a1 50 6b 62 00        mov     eax, dword ptr [0x626b50]
  0048DD53:  8b ca                 mov     ecx, edx
  0048DD55:  83 e1 03              and     ecx, 3
  0048DD58:  3b c3                 cmp     eax, ebx
  0048DD5A:  f3 a4                 rep movsb byte ptr es:[edi], byte ptr [esi]
  0048DD5C:  74 75                 je      0x48ddd3
  0048DD5E:  39 58 08              cmp     dword ptr [eax + 8], ebx
  0048DD61:  74 70                 je      0x48ddd3
  0048DD63:  38 98 bf 00 00 00     cmp     byte ptr [eax + 0xbf], bl
  0048DD69:  75 68                 jne     0x48ddd3
  0048DD6B:  38 98 be 00 00 00     cmp     byte ptr [eax + 0xbe], bl
  0048DD71:  74 60                 je      0x48ddd3
  0048DD73:  39 98 dc 00 00 00     cmp     dword ptr [eax + 0xdc], ebx
  0048DD79:  7c 58                 jl      0x48ddd3
  0048DD7B:  6a 4c                 push    0x4c
  0048DD7D:  8d 44 24 1c           lea     eax, [esp + 0x1c]
  0048DD81:  53                    push    ebx
  0048DD82:  50                    push    eax
  0048DD83:  c6 44 24 20 b4        mov     byte ptr [esp + 0x20], 0xb4
  0048DD88:  88 5c 24 21           mov     byte ptr [esp + 0x21], bl
  0048DD8C:  88 5c 24 22           mov     byte ptr [esp + 0x22], bl
  0048DD90:  88 5c 24 23           mov     byte ptr [esp + 0x23], bl
  0048DD94:  e8 c7 ca 0a 00        call    0x53a860
  0048DD99:  8d 4c 24 70           lea     ecx, [esp + 0x70]
  0048DD9D:  6a 34                 push    0x34
  0048DD9F:  8d 54 24 3c           lea     edx, [esp + 0x3c]
  0048DDA3:  51                    push    ecx
  0048DDA4:  52                    push    edx
  0048DDA5:  e8 f6 2b 0a 00        call    0x5309a0
  0048DDAA:  8b 45 0c              mov     eax, dword ptr [ebp + 0xc]
  0048DDAD:  83 c4 18              add     esp, 0x18
  0048DDB0:  88 5c 24 63           mov     byte ptr [esp + 0x63], bl
  0048DDB4:  88 5c 24 62           mov     byte ptr [esp + 0x62], bl
  0048DDB8:  88 5c 24 61           mov     byte ptr [esp + 0x61], bl
  0048DDBC:  88 5c 24 60           mov     byte ptr [esp + 0x60], bl
  0048DDC0:  8b 08                 mov     ecx, dword ptr [eax]
  0048DDC2:  8d 54 24 14           lea     edx, [esp + 0x14]
  0048DDC6:  6a 50                 push    0x50
  0048DDC8:  52                    push    edx
  0048DDC9:  8b 01                 mov     eax, dword ptr [ecx]
  0048DDCB:  53                    push    ebx
  0048DDCC:  ff 10                 call    dword ptr [eax]
  0048DDCE:  e9 d7 02 00 00        jmp     0x48e0aa
  0048DDD3:  38 9d c1 00 00 00     cmp     byte ptr [ebp + 0xc1], bl
  0048DDD9:  0f 84 80 00 00 00     je      0x48de5f
  0048DDDF:  38 9d be 00 00 00     cmp     byte ptr [ebp + 0xbe], bl
  0048DDE5:  0f 84 db 00 00 00     je      0x48dec6
  0048DDEB:  8b 45 28              mov     eax, dword ptr [ebp + 0x28]
  0048DDEE:  3b c3                 cmp     eax, ebx
  0048DDF0:  75 1b                 jne     0x48de0d
  0048DDF2:  8b cd                 mov     ecx, ebp
  0048DDF4:  e8 27 0b 00 00        call    0x48e920
  0048DDF9:  8b 0d 50 6b 62 00     mov     ecx, dword ptr [0x626b50]
  0048DDFF:  3b cb                 cmp     ecx, ebx
  0048DE01:  74 5c                 je      0x48de5f
  0048DE03:  53                    push    ebx
  0048DE04:  53                    push    ebx
  0048DE05:  53                    push    ebx
  0048DE06:  e8 f5 02 00 00        call    0x48e100
  0048DE0B:  eb 52                 jmp     0x48de5f
  0048DE0D:  83 f8 02              cmp     eax, 2
  0048DE10:  75 1c                 jne     0x48de2e
  0048DE12:  8b cd                 mov     ecx, ebp
  0048DE14:  e8 07 0b 00 00        call    0x48e920
  0048DE19:  8b 0d 50 6b 62 00     mov     ecx, dword ptr [0x626b50]
  0048DE1F:  3b cb                 cmp     ecx, ebx
  0048DE21:  74 3c                 je      0x48de5f
  0048DE23:  53                    push    ebx
  0048DE24:  53                    push    ebx
  0048DE25:  6a 02                 push    2
  0048DE27:  e8 d4 02 00 00        call    0x48e100
  0048DE2C:  eb 31                 jmp     0x48de5f
  0048DE2E:  8a 85 c6 00 00 00     mov     al, byte ptr [ebp + 0xc6]
  0048DE34:  8b cd                 mov     ecx, ebp
  0048DE36:  3a c3                 cmp     al, bl
  0048DE38:  74 20                 je      0x48de5a
  0048DE3A:  e8 d1 fc ff ff        call    0x48db10
  0048DE3F:  8b 4d 0c              mov     ecx, dword ptr [ebp + 0xc]
  0048DE42:  53                    push    ebx
  0048DE43:  53                    push    ebx
  0048DE44:  68 00 00 00 80        push    0x80000000
  0048DE49:  68 00 00 00 80        push    0x80000000
  0048DE4E:  68 ba 00 00 00        push    0xba
  0048DE53:  e8 d8 ec ff ff        call    0x48cb30
  0048DE58:  eb 05                 jmp     0x48de5f
  0048DE5A:  e8 c1 0a 00 00        call    0x48e920
  0048DE5F:  38 9d be 00 00 00     cmp     byte ptr [ebp + 0xbe], bl
  0048DE65:  74 5f                 je      0x48dec6
  0048DE67:  6a 4c                 push    0x4c
  0048DE69:  8d 44 24 1c           lea     eax, [esp + 0x1c]
  0048DE6D:  53                    push    ebx
  0048DE6E:  50                    push    eax
  0048DE6F:  c6 44 24 20 b4        mov     byte ptr [esp + 0x20], 0xb4
  0048DE74:  88 5c 24 21           mov     byte ptr [esp + 0x21], bl
  0048DE78:  88 5c 24 22           mov     byte ptr [esp + 0x22], bl
  0048DE7C:  88 5c 24 23           mov     byte ptr [esp + 0x23], bl
  0048DE80:  e8 db c9 0a 00        call    0x53a860
  0048DE85:  8d 4c 24 70           lea     ecx, [esp + 0x70]
  0048DE89:  6a 34                 push    0x34
  0048DE8B:  8d 54 24 3c           lea     edx, [esp + 0x3c]
  0048DE8F:  51                    push    ecx
  0048DE90:  52                    push    edx
  0048DE91:  e8 0a 2b 0a 00        call    0x5309a0
  0048DE96:  8b 45 0c              mov     eax, dword ptr [ebp + 0xc]
  0048DE99:  83 c4 18              add     esp, 0x18
  0048DE9C:  88 5c 24 63           mov     byte ptr [esp + 0x63], bl
  0048DEA0:  88 5c 24 62           mov     byte ptr [esp + 0x62], bl
  0048DEA4:  88 5c 24 61           mov     byte ptr [esp + 0x61], bl
  0048DEA8:  88 5c 24 60           mov     byte ptr [esp + 0x60], bl
  0048DEAC:  8b 08                 mov     ecx, dword ptr [eax]
  0048DEAE:  8d 54 24 14           lea     edx, [esp + 0x14]
  0048DEB2:  6a 50                 push    0x50
  0048DEB4:  52                    push    edx
  0048DEB5:  8b 01                 mov     eax, dword ptr [ecx]
  0048DEB7:  53                    push    ebx
  0048DEB8:  ff 10                 call    dword ptr [eax]
  0048DEBA:  c6 85 c6 00 00 00 01  mov     byte ptr [ebp + 0xc6], 1
  0048DEC1:  e9 e4 01 00 00        jmp     0x48e0aa
  0048DEC6:  8b 45 28              mov     eax, dword ptr [ebp + 0x28]
  0048DEC9:  c7 45 24 02 00 00 00  mov     dword ptr [ebp + 0x24], 2
  0048DED0:  3b c3                 cmp     eax, ebx
  0048DED2:  0f 85 94 00 00 00     jne     0x48df6c
  0048DED8:  8b 45 00              mov     eax, dword ptr [ebp]
  0048DEDB:  89 44 24 10           mov     dword ptr [esp + 0x10], eax
  0048DEDF:  a0 28 e7 5c 00        mov     al, byte ptr [0x5ce728]
  0048DEE4:  3a c3                 cmp     al, bl
  0048DEE6:  0f 84 a8 00 00 00     je      0x48df94
  0048DEEC:  6a 34                 push    0x34
  0048DEEE:  8d 4c 24 18           lea     ecx, [esp + 0x18]
  0048DEF2:  53                    push    ebx
  0048DEF3:  51                    push    ecx
  0048DEF4:  88 1d 28 e7 5c 00     mov     byte ptr [0x5ce728], bl
  0048DEFA:  e8 61 c9 0a 00        call    0x53a860
  0048DEFF:  8b 84 24 a8 00 00 00  mov     eax, dword ptr [esp + 0xa8]
  0048DF06:  83 c4 0c              add     esp, 0xc
  0048DF09:  3b c3                 cmp     eax, ebx
  0048DF0B:  75 28                 jne     0x48df35
  0048DF0D:  bf b4 e6 5c 00        mov     edi, 0x5ce6b4
  0048DF12:  83 c9 ff              or      ecx, 0xffffffff
  0048DF15:  33 c0                 xor     eax, eax
  0048DF17:  8d 54 24 14           lea     edx, [esp + 0x14]
  0048DF1B:  f2 ae                 repne scasb al, byte ptr es:[edi]
  0048DF1D:  f7 d1                 not     ecx
  0048DF1F:  2b f9                 sub     edi, ecx
  0048DF21:  8b c1                 mov     eax, ecx
  0048DF23:  8b f7                 mov     esi, edi
  0048DF25:  8b fa                 mov     edi, edx
  0048DF27:  c1 e9 02              shr     ecx, 2
  0048DF2A:  f3 a5                 rep movsd dword ptr es:[edi], dword ptr [esi]
  0048DF2C:  8b c8                 mov     ecx, eax
  0048DF2E:  83 e1 03              and     ecx, 3
  0048DF31:  f3 a4                 rep movsb byte ptr es:[edi], byte ptr [esi]
  0048DF33:  eb 10                 jmp     0x48df45
  0048DF35:  6a 34                 push    0x34
  0048DF37:  8d 4c 24 18           lea     ecx, [esp + 0x18]
  0048DF3B:  50                    push    eax
  0048DF3C:  51                    push    ecx
  0048DF3D:  e8 5e 2a 0a 00        call    0x5309a0
  0048DF42:  83 c4 0c              add     esp, 0xc
  0048DF45:  8b 44 24 10           mov     eax, dword ptr [esp + 0x10]
  0048DF49:  53                    push    ebx
  0048DF4A:  53                    push    ebx
  0048DF4B:  8d 54 24 1c           lea     edx, [esp + 0x1c]
  0048DF4F:  53                    push    ebx
  0048DF50:  52                    push    edx
  0048DF51:  68 70 29 5b 00        push    0x5b2970
  0048DF56:  50                    push    eax
  0048DF57:  68 f0 1c 41 00        push    0x411cf0
  0048DF5C:  e8 1f b1 0c 00        call    0x559080
  0048DF61:  50                    push    eax
  0048DF62:  e8 49 c6 0c 00        call    0x55a5b0
  0048DF67:  83 c4 20              add     esp, 0x20
  0048DF6A:  eb 28                 jmp     0x48df94
  0048DF6C:  83 f8 01              cmp     eax, 1
  0048DF6F:  75 16                 jne     0x48df87
  0048DF71:  8b 4d 04              mov     ecx, dword ptr [ebp + 4]
  0048DF74:  8b 15 80 29 5b 00     mov     edx, dword ptr [0x5b2980]
  0048DF7A:  89 4c 24 10           mov     dword ptr [esp + 0x10], ecx
  0048DF7E:  89 94 24 a0 00 00 00  mov     dword ptr [esp + 0xa0], edx
  0048DF85:  eb 0d                 jmp     0x48df94
  0048DF87:  83 f8 02              cmp     eax, 2
  0048DF8A:  75 08                 jne     0x48df94
  0048DF8C:  c7 44 24 10 01 00 00 00  mov     dword ptr [esp + 0x10], 1
  0048DF94:  8b 75 28              mov     esi, dword ptr [ebp + 0x28]
  0048DF97:  8b cd                 mov     ecx, ebp
  0048DF99:  e8 82 09 00 00        call    0x48e920
  0048DF9E:  83 fe 01              cmp     esi, 1
  0048DFA1:  75 0c                 jne     0x48dfaf
  0048DFA3:  e8 e8 e7 ff ff        call    0x48c790
  0048DFA8:  c6 85 c7 00 00 00 01  mov     byte ptr [ebp + 0xc7], 1
  0048DFAF:  6a 14                 push    0x14
  0048DFB1:  e8 da f4 10 00        call    0x59d490
  0048DFB6:  83 c4 04              add     esp, 4
  0048DFB9:  3b c3                 cmp     eax, ebx
  0048DFBB:  74 36                 je      0x48dff3
  0048DFBD:  8b 0d 50 6b 62 00     mov     ecx, dword ptr [0x626b50]
  0048DFC3:  3b cb                 cmp     ecx, ebx
  0048DFC5:  8d 51 2c              lea     edx, [ecx + 0x2c]
  0048DFC8:  75 05                 jne     0x48dfcf
  0048DFCA:  ba a0 e7 5c 00        mov     edx, 0x5ce7a0
  0048DFCF:  53                    push    ebx
  0048DFD0:  68 30 6d 5e 00        push    0x5e6d30
  0048DFD5:  8d 8d a8 00 00 00     lea     ecx, [ebp + 0xa8]
  0048DFDB:  52                    push    edx
  0048DFDC:  51                    push    ecx
  0048DFDD:  68 9c e7 5c 00        push    0x5ce79c
  0048DFE2:  55                    push    ebp
  0048DFE3:  68 50 ed 48 00        push    0x48ed50
  0048DFE8:  6a 03                 push    3
  0048DFEA:  8b c8                 mov     ecx, eax
  0048DFEC:  e8 af cc ff ff        call    0x48aca0
  0048DFF1:  eb 02                 jmp     0x48dff5
  0048DFF3:  33 c0                 xor     eax, eax
  0048DFF5:  6a 08                 push    8
  0048DFF7:  89 45 08              mov     dword ptr [ebp + 8], eax
  0048DFFA:  e8 91 f4 10 00        call    0x59d490
  0048DFFF:  83 c4 04              add     esp, 4
  0048E002:  3b c3                 cmp     eax, ebx
  0048E004:  74 0a                 je      0x48e010
  0048E006:  8b 55 08              mov     edx, dword ptr [ebp + 8]
  0048E009:  89 58 04              mov     dword ptr [eax + 4], ebx
  0048E00C:  89 10                 mov     dword ptr [eax], edx
  0048E00E:  eb 02                 jmp     0x48e012
  0048E010:  33 c0                 xor     eax, eax
  0048E012:  8b 7c 24 10           mov     edi, dword ptr [esp + 0x10]
  0048E016:  8b 4d 18              mov     ecx, dword ptr [ebp + 0x18]
  0048E019:  89 45 0c              mov     dword ptr [ebp + 0xc], eax
  0048E01C:  8b 45 00              mov     eax, dword ptr [ebp]
  0048E01F:  3b f8                 cmp     edi, eax
  0048E021:  89 75 28              mov     dword ptr [ebp + 0x28], esi
  0048E024:  0f 94 c0              sete    al
  0048E027:  88 85 c1 00 00 00     mov     byte ptr [ebp + 0xc1], al
  0048E02D:  89 5d 24              mov     dword ptr [ebp + 0x24], ebx
  0048E030:  88 9d c0 00 00 00     mov     byte ptr [ebp + 0xc0], bl
  0048E036:  88 9d c6 00 00 00     mov     byte ptr [ebp + 0xc6], bl
  0048E03C:  88 9d bf 00 00 00     mov     byte ptr [ebp + 0xbf], bl
  0048E042:  89 9d e0 00 00 00     mov     dword ptr [ebp + 0xe0], ebx

; Function: sub_0048E100
; Address:  0x0048E100 - 0x0048E1A7 (167 bytes)
; Module:   nfsnet.c
; Target:   Porsche.exe (MSVC 6.0 / Win32 PE)
.intel_syntax noprefix
_sub_0048E100:
  0048E100:  51                    push    ecx
  0048E101:  a1 50 6b 62 00        mov     eax, dword ptr [0x626b50]
  0048E106:  53                    push    ebx
  0048E107:  33 db                 xor     ebx, ebx
  0048E109:  55                    push    ebp
  0048E10A:  56                    push    esi
  0048E10B:  3b c3                 cmp     eax, ebx
  0048E10D:  57                    push    edi
  0048E10E:  8b f1                 mov     esi, ecx
  0048E110:  0f 84 2f 05 00 00     je      0x48e645
  0048E116:  8b 7c 24 18           mov     edi, dword ptr [esp + 0x18]
  0048E11A:  3b fb                 cmp     edi, ebx
  0048E11C:  75 0f                 jne     0x48e12d
  0048E11E:  39 18                 cmp     dword ptr [eax], ebx
  0048E120:  0f 84 1f 05 00 00     je      0x48e645
  0048E126:  bd 01 00 00 00        mov     ebp, 1
  0048E12B:  eb 2e                 jmp     0x48e15b
  0048E12D:  bd 01 00 00 00        mov     ebp, 1
  0048E132:  3b fd                 cmp     edi, ebp
  0048E134:  75 0b                 jne     0x48e141
  0048E136:  39 58 04              cmp     dword ptr [eax + 4], ebx
  0048E139:  0f 84 06 05 00 00     je      0x48e645
  0048E13F:  eb 1a                 jmp     0x48e15b
  0048E141:  83 ff 02              cmp     edi, 2
  0048E144:  0f 85 fb 04 00 00     jne     0x48e645
  0048E14A:  53                    push    ebx
  0048E14B:  e8 50 f0 0c 00        call    0x55d1a0
  0048E150:  83 c4 04              add     esp, 4
  0048E153:  85 c0                 test    eax, eax
  0048E155:  0f 84 ea 04 00 00     je      0x48e645
  0048E15B:  8b ce                 mov     ecx, esi
  0048E15D:  e8 de f9 ff ff        call    0x48db40
  0048E162:  3b fb                 cmp     edi, ebx
  0048E164:  0f 85 47 01 00 00     jne     0x48e2b1
  0048E16A:  38 9e c1 00 00 00     cmp     byte ptr [esi + 0xc1], bl
  0048E170:  74 4d                 je      0x48e1bf
  0048E172:  38 9e 06 01 00 00     cmp     byte ptr [esi + 0x106], bl
  0048E178:  74 45                 je      0x48e1bf
  0048E17A:  8b 8e 5c 02 00 00     mov     ecx, dword ptr [esi + 0x25c]
  0048E180:  8b 01                 mov     eax, dword ptr [ecx]
  0048E182:  3b c1                 cmp     eax, ecx
  0048E184:  0f 84 bb 04 00 00     je      0x48e645
  0048E18A:  8b 54 24 1c           mov     edx, dword ptr [esp + 0x1c]
  0048E18E:  8b 78 08              mov     edi, dword ptr [eax + 8]
  0048E191:  39 97 b0 00 00 00     cmp     dword ptr [edi + 0xb0], edx
  0048E197:  74 0e                 je      0x48e1a7
  0048E199:  8b 00                 mov     eax, dword ptr [eax]
  0048E19B:  3b c1                 cmp     eax, ecx
  0048E19D:  75 ef                 jne     0x48e18e
  0048E19F:  5f                    pop     edi
  0048E1A0:  5e                    pop     esi
  0048E1A1:  5d                    pop     ebp
  0048E1A2:  5b                    pop     ebx
  0048E1A3:  59                    pop     ecx
  0048E1A4:  c2 0c 00              ret     0xc

; Function: sub_0048E650
; Address:  0x0048E650 - 0x0048E6F0 (160 bytes)
; Module:   nfsnet.c
; Target:   Porsche.exe (MSVC 6.0 / Win32 PE)
.intel_syntax noprefix
_sub_0048E650:
  0048E650:  56                    push    esi
  0048E651:  8b f1                 mov     esi, ecx
  0048E653:  8b 46 28              mov     eax, dword ptr [esi + 0x28]
  0048E656:  85 c0                 test    eax, eax
  0048E658:  75 1c                 jne     0x48e676
  0048E65A:  e8 c1 02 00 00        call    0x48e920
  0048E65F:  8b 0d 50 6b 62 00     mov     ecx, dword ptr [0x626b50]
  0048E665:  85 c9                 test    ecx, ecx
  0048E667:  74 7e                 je      0x48e6e7
  0048E669:  6a 00                 push    0
  0048E66B:  6a 00                 push    0
  0048E66D:  6a 00                 push    0
  0048E66F:  e8 8c fa ff ff        call    0x48e100
  0048E674:  5e                    pop     esi
  0048E675:  c3                    ret     
  0048E676:  83 f8 02              cmp     eax, 2
  0048E679:  75 1e                 jne     0x48e699
  0048E67B:  8b ce                 mov     ecx, esi
  0048E67D:  e8 9e 02 00 00        call    0x48e920
  0048E682:  8b 0d 50 6b 62 00     mov     ecx, dword ptr [0x626b50]
  0048E688:  85 c9                 test    ecx, ecx
  0048E68A:  74 5b                 je      0x48e6e7
  0048E68C:  6a 00                 push    0
  0048E68E:  6a 00                 push    0
  0048E690:  6a 02                 push    2
  0048E692:  e8 69 fa ff ff        call    0x48e100
  0048E697:  5e                    pop     esi
  0048E698:  c3                    ret     
  0048E699:  8a 86 c6 00 00 00     mov     al, byte ptr [esi + 0xc6]
  0048E69F:  84 c0                 test    al, al
  0048E6A1:  74 3d                 je      0x48e6e0
  0048E6A3:  57                    push    edi
  0048E6A4:  8b 7e 14              mov     edi, dword ptr [esi + 0x14]
  0048E6A7:  85 ff                 test    edi, edi
  0048E6A9:  74 17                 je      0x48e6c2
  0048E6AB:  8b cf                 mov     ecx, edi
  0048E6AD:  e8 9e 4c 00 00        call    0x493350
  0048E6B2:  57                    push    edi
  0048E6B3:  e8 38 ee 10 00        call    0x59d4f0
  0048E6B8:  83 c4 04              add     esp, 4
  0048E6BB:  c7 46 14 00 00 00 00  mov     dword ptr [esi + 0x14], 0
  0048E6C2:  8b 4e 0c              mov     ecx, dword ptr [esi + 0xc]
  0048E6C5:  6a 00                 push    0
  0048E6C7:  6a 00                 push    0
  0048E6C9:  68 00 00 00 80        push    0x80000000
  0048E6CE:  68 00 00 00 80        push    0x80000000
  0048E6D3:  68 ba 00 00 00        push    0xba
  0048E6D8:  e8 53 e4 ff ff        call    0x48cb30
  0048E6DD:  5f                    pop     edi
  0048E6DE:  5e                    pop     esi
  0048E6DF:  c3                    ret     
  0048E6E0:  8b ce                 mov     ecx, esi
  0048E6E2:  e8 39 02 00 00        call    0x48e920
  0048E6E7:  5e                    pop     esi
  0048E6E8:  c3                    ret     
  0048E6E9:  90                    nop     
  0048E6EA:  90                    nop     
  0048E6EB:  90                    nop     
  0048E6EC:  90                    nop     
  0048E6ED:  90                    nop     
  0048E6EE:  90                    nop     
  0048E6EF:  90                    nop     