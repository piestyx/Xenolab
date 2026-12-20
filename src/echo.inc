# Under the ice. echo_art(edi = message 1..3, esi = frame).
# Draw directly into the 320 x 251 receiver at logical position (22,49).
.equ echo_glass,fb+(49*640+22)*4
.section .rodata
echo_water:
.long 0x080d20,0x0a122a,0x0c1733,0x0e1c3d,0x102446,0x112c52,0x143463,0x143d69
.long 0x154574,0x164e7c,0x165885,0x15628d,0x146c94,0x17769a,0x1884a1,0x1b91a8
.long 0x28a1b2,0x31aeba,0x46bac1,0x55c6c6,0x62d1cd,0x73dcd6,0x87e4d8,0x96ecde
.long 0xa5f3df,0xb3f5de,0xc8f9e0,0xd5ffe5,0xe4ffe5,0xf8ffdf,0xfffbd2,0xfff6ca
echo_shafts: .byte 49,41,47,46,53,27,21,42,36,28,28,29,33,35,19,14
        .byte 21,29,58,55,48,46,36,23,20,12,25,29,29,9,29,43
echo_paint:
.long 0,0x060a19,0x0b1127,0x101835,0x16254a,0x22385d,0x29517b,0x337299
.long 0x4398a9,0x69bad1,0xb6fff0,0xffb353,0xfff8ad,0xc74d49,0x723457

# Trapezoids. Store half-width abscissae and interpolate both y endpoints.
.macro ice c,x,t,b,X,T,B
 .if (\c<1) || (\c>14) || (\t<0) || (\T<0)
 .error "invalid ice palette or depth"
 .endif
 .if (\x&1) || (\X&1) || (\x>=\X) || (\X>320) || (\x<0) || (\b>250) || (\B>250) || (\t>\b) || (\T>\B)
 .error "invalid ice face"
 .endif
 .byte \c,(\x)/2,(\X)/2,\t,\T,\b,\B
.endm
.macro cap c,x,y,X,Y
 ice \c,\x,0,\y,\X,0,\Y
.endm
.macro bank c,x,y,X,Y
 ice \c,\x,\y,250,\X,\Y,250
.endm
echo_shelf_faces:
 # Broken ceiling, opening above the pilot's window.
 cap 4,0,115,40,84
 cap 5,40,84,68,93
 cap 6,68,93,82,39
 cap 7,82,39,110,53
 cap 8,110,53,136,25
 cap 9,136,25,156,38
 cap 10,156,38,190,4
 cap 9,234,0,268,19
 cap 6,268,19,278,57
 cap 5,278,57,298,42
 cap 4,298,42,320,132
 cap 2,0,101,32,55
 cap 3,32,55,46,82
 cap 4,46,82,74,23
 cap 5,74,23,94,40
 cap 6,94,40,128,16
 cap 6,128,16,154,27
 cap 7,154,27,174,0
 cap 3,0,40,58,21
 cap 2,58,21,88,0
 cap 4,88,0,110,24
 cap 4,110,24,130,0
 cap 4,244,0,278,24
 cap 3,278,24,304,15
 cap 2,304,15,320,111
 ice 7,40,84,84,68,88,93
 ice 8,68,90,93,82,39,39
 ice 10,110,50,53,136,25,25
 ice 9,278,56,57,298,42,42
 ice 4,0,29,56,30,0,0
 ice 3,0,55,55,42,38,39
 ice 3,18,76,76,64,15,29
 ice 5,26,58,58,46,82,90
 ice 6,46,82,90,54,74,75
 ice 8,74,58,66,82,39,40
 ice 10,94,46,46,106,50,52
 ice 7,122,12,12,154,25,27
 ice 8,126,15,16,150,24,24
 ice 10,232,1,1,262,18,22
 ice 7,254,13,13,278,56,57
 ice 6,286,48,48,298,31,43
 ice 4,298,31,43,318,114,114

 # Deep ridges on the far shore.
 bank 6,70,142,90,173
 bank 5,90,173,114,159
 bank 6,114,159,158,194
 bank 5,158,194,196,165
 bank 4,196,165,206,168
 bank 5,206,168,228,146
 bank 3,228,146,248,159
 bank 4,248,159,278,112
 bank 3,278,112,320,149
 bank 3,0,144,58,172
 bank 3,76,156,112,187
 bank 4,112,187,126,182
 bank 3,126,182,172,202
 bank 4,172,202,194,174
 bank 3,194,174,230,189
 bank 2,230,189,282,127
 bank 2,282,127,320,97
 ice 5,250,160,164,282,127,127
 ice 6,266,133,134,278,112,112
 ice 5,282,126,127,320,92,97
 ice 7,32,175,185,70,143,158
 ice 6,70,143,158,92,175,177
 ice 6,32,185,194,70,158,205
 ice 5,70,158,205,92,175,201
 ice 7,50,172,193,64,164,165
 ice 5,116,161,164,150,188,189
 ice 6,152,189,189,194,166,170
 ice 7,192,167,169,204,168,170
 ice 5,240,174,184,266,148,149

 # Kestrel, seen in reverse. The cockpit is still lit.
 ice 2,88,73,76,100,71,87
 ice 3,100,71,87,138,98,128
 ice 6,100,71,74,138,98,99
 ice 8,88,73,73,100,71,72
 ice 11,94,74,77,96,75,79
 ice 4,112,112,112,144,69,111
 ice 3,144,69,111,158,67,106
 ice 5,158,67,106,178,97,104
 ice 8,116,103,105,144,69,70
 ice 10,144,69,69,158,67,68
 ice 7,112,110,110,126,90,95
 ice 5,128,104,109,148,90,92
 ice 6,144,82,94,154,76,81
 ice 4,170,99,101,180,84,100
 ice 5,180,84,100,186,83,99
 ice 3,186,83,99,196,97,97
 ice 1,92,117,127,112,113,134
 ice 1,112,113,134,200,91,123
 ice 2,200,91,123,224,88,116
 ice 2,224,88,116,256,100,101
 ice 6,112,113,116,200,91,93
 ice 8,200,91,93,224,88,90
 ice 7,224,88,90,256,100,100
 ice 4,170,106,116,218,97,105
 ice 3,218,97,105,256,101,101
 ice 7,198,98,105,208,96,103
 ice 11,212,95,102,222,94,100
 ice 12,222,94,100,232,98,99
 ice 9,226,108,108,250,102,102
 ice 12,176,103,104,182,102,103
 ice 11,186,101,102,190,100,101
 ice 11,192,100,101,194,100,101
 ice 5,196,110,111,240,105,105
 ice 3,84,108,112,162,111,134
 ice 4,162,111,134,190,107,122
 ice 5,84,108,109,162,111,115
 ice 6,162,111,115,190,107,108
 ice 1,98,143,145,162,115,134
 ice 2,162,115,134,184,111,123
 ice 6,98,143,143,162,115,116
 ice 4,120,136,136,164,119,122
 ice 3,120,136,136,164,122,128
 ice 7,106,139,140,126,130,130
 ice 5,96,89,89,104,78,83
 ice 7,86,108,108,148,111,111
 ice 3,222,93,93,224,99,100
 ice 2,74,128,128,94,119,125
 ice 2,132,123,131,142,121,126
 ice 14,84,108,109,88,108,112
 ice 14,98,143,145,104,140,144

 # The foreground falls away underneath the suit.
 bank 2,0,168,42,199
 bank 1,42,199,82,205
 bank 1,82,205,116,234
 bank 1,116,234,142,250
 bank 1,142,250,186,231
 bank 1,186,231,208,236
 bank 1,208,236,250,203
 bank 1,250,203,264,210
 bank 1,264,210,320,153
 ice 6,2,168,169,48,198,204
 ice 3,34,195,204,72,201,213
 ice 4,34,195,195,72,201,206
 ice 3,66,201,218,94,201,210
 ice 6,66,201,204,94,201,201
 ice 4,84,214,214,98,197,203
 ice 5,74,201,201,98,197,199
 ice 4,98,197,203,106,201,201
 ice 7,80,200,201,104,199,200
 ice 8,30,195,195,66,200,201
 ice 9,78,200,200,98,197,199
 ice 4,38,213,218,72,208,208
 ice 4,14,233,236,74,222,222
 ice 2,24,213,226,74,222,222
 ice 3,154,249,250,186,231,235
 ice 4,218,229,232,250,203,203
 ice 6,234,216,217,248,205,205
 ice 3,250,203,203,264,210,215
 ice 4,264,210,215,320,153,153
 ice 3,246,239,241,304,190,198
 ice 4,304,190,198,320,191,191
 .byte 0
.purgem ice
.purgem cap
.purgem bank

# Two-pixel pressure suit. Each nibble selects a paint above, zero is a cutout.
echo_suit:
 .quad 0x00000009aa000000,0x0000006555900000
 .quad 0x000004321ccb0000,0x00000311cbbd0000
 .quad 0x00000221bdd10000,0x0000035111100000
 .quad 0x00555125ba00000a,0x00442955549106b6
 .quad 0x00212574128ba910,0x0021134112241100
 .quad 0x0041115112800000,0x0031412245700000
 .quad 0x00111211db200000,0x0000133333500000
 .quad 0x0000124111500000,0x0000123101450000
 .quad 0x0000213000145000,0x0000115000124000
 .quad 0x0000123000145000,0x0001115300115600
 .quad 0x0001111100111100
echo_roots:
 .byte 216,0, 180,22, 207,47
 .byte 207,47, 233,72, 207,86
 .byte 207,86, 184,95, 187,112
 .byte 202,42, 188,28, 166,43
 .byte 166,43, 147,59, 174,67
 .byte 174,67, 186,68, 178,54
 .byte 198,16, 243,17, 247,41
 .byte 247,41, 251,49, 241,56
 .byte 206,86, 228,76, 242,91
 .byte 242,91, 246,97, 241,96
 .byte 245,34, 244,48, 226,46
 .byte 167,42, 164,27, 151,34
 .byte 185,35, 171,29, 182,15
 .byte 182,15, 191,9, 187,14
 .byte 0
echo_link:
 .byte 187,112, 197,136, 158,137
 .byte 158,137, 128,135, 131,161
 .byte 131,161, 134,190, 99,179
 .byte 99,179, 90,175, 85,172
 .byte 142,138, 131,151, 156,157
 .byte 156,157, 188,157, 184,177
 .byte 184,177, 182,189, 171,181
 .byte 131,161, 126,134, 104,153
 .byte 104,153, 99,161, 107,164
 .byte 129,173, 114,160, 120,157
 .byte 151,155, 168,154, 167,145
 .byte 179,162, 185,154, 193,155
 .byte 0
.pushsection .bss
lit_point: .skip 4
.popsection
echo_points:
 .byte 115,204, 138,198, 152,211, 183,210, 201,188, 223,196
.text
.global echo_art
.type echo_art,@function
echo_art:
 push rbx
 push rbp
 push r13
 push r14
 push r15
 mov r14d,edi
 mov r15d,esi
 mov edi,offset echo_glass
 mov ebx,517
 xor ebp,ebp
.Lecho_row:
 xor esi,esi
.Lecho_pixel:
 # The oblique light path and the broken shadow of each plate of ice.
 imul ebx,ebx,1664525
 add ebx,1013904223
 lea edx,[rbp+rsi*2]
 shr edx,1
 lea eax,[rdx-206]
 imul eax,eax
 shr eax,7
 add eax,ebp
 mov ecx,ebx
 shr ecx,29
 sub eax,ecx
 shr edx,2
 and edx,31
 movzx edx,byte ptr echo_shafts[rdx]
 add eax,edx
 mov ecx,300
 sub ecx,eax
 jns 1f
 xor ecx,ecx
1: shr ecx,3
 mov eax,31
 cmp ecx,eax
 cmova ecx,eax
 mov eax,[echo_water+rcx*4]
 stosd
 inc esi
 cmp esi,320
 jb .Lecho_pixel
 add edi,1280
 inc ebp
 cmp ebp,251
 jb .Lecho_row
 mov esi,offset echo_shelf_faces
 call .Lecho_faces
 # Each qword is one 16-pixel row. Expand on the fly.
 mov esi,offset echo_suit
 mov edi,offset echo_glass+159*2560+54*4
.Lecho_suit_row:
 lodsq
 mov ecx,16
1: rol rax,4
 mov edx,eax
 and edx,15
 jz 2f
 mov edx,[echo_paint+rdx*4]
 mov [rdi],edx
 mov [rdi+4],edx
 mov [rdi+2560],edx
 mov [rdi+2564],edx
2: add edi,8
 loop 1b
 add edi,5120-128
 cmp esi,offset echo_roots
 jb .Lecho_suit_row

 # Drifting ice crystals in the water column.
 mov ecx,500
.Lecho_snow:
 imul ebx,ebx,1664525
 add ebx,1013904223
 mov eax,ebx
 shr eax,23
 cmp eax,320
 jae 1f
 mov edx,r15d
 shr edx,2
 neg edx
 add edx,ebx
 and edx,255
 cmp edx,251
 jae 1f
 imul edx,edx,640
 add edx,eax
 lea edi,echo_glass[rdx*4]
 mov eax,ebx
 shr eax,10
 and eax,63
 imul eax,eax,0x010203
 movd xmm0,eax
 movd xmm1,[rdi]
 paddusb xmm0,xmm1
 movd [rdi],xmm0
1: loop .Lecho_snow
 mov edi,offset echo_glass+97*2560+220*4
 call .Lecho_lantern
 test r15b,32
 jz 1f
 mov edi,offset echo_glass+109*2560+85*4
 call .Lecho_lantern
1: cmp r14d,2
 jb .Lecho_return
 mov esi,offset echo_roots
 call .Lecho_growth
 cmp r14d,3
 jb .Lecho_return
 mov esi,offset echo_link
 call .Lecho_growth
 mov esi,offset echo_points
 mov ebx,6
2: movzx eax,byte ptr [rsi]
 movzx edi,byte ptr [rsi+1]
 imul edi,edi,640
 add edi,eax
 lea edi,echo_glass[rdi*4]
 call .Lecho_lantern
 # Follow the numbered pads from left to right, even when muted.
 mov eax,7
 sub eax,ebx
 cmp eax,[lit_point]
 jne 3f
 call .Lecho_lantern
 call .Lecho_lantern
3: add esi,2
 dec ebx
 jnz 2b
.Lecho_return:
 pop r15
 pop r14
 pop r13
 pop rbp
 pop rbx
 ret

.Lecho_faces:
 movzx eax,byte ptr [rsi]
 test eax,eax
 jz .Lecho_end
 mov r13d,[echo_paint+rax*4]
 movzx edi,byte ptr [rsi+1]
 add edi,edi
 movzx ecx,byte ptr [rsi+2]
 add ecx,ecx
 sub ecx,edi
 xor ebx,ebx
.Lecho_column:
 .irp p,3,5
 movzx r8d,byte ptr [rsi+\p]
 movzx eax,byte ptr [rsi+\p+1]
 sub eax,r8d
 imul eax,ebx
 cdq
 idiv ecx
 add eax,r8d
 .if \p == 3
 mov ebp,eax
 .endif
 .endr
 sub eax,ebp
 mov r9d,eax
 imul edx,ebp,640
 add edx,edi
 lea edx,echo_glass[rdx*4]
1: mov [rdx],r13d
 add edx,2560
 dec r9d
 jns 1b
 inc edi
 inc ebx
 cmp ebx,ecx
 jb .Lecho_column
 add esi,7
 jmp .Lecho_faces
.Lecho_end:
 ret

# Quadratic tendrils. In each triple, only the endpoints lie on the root.
.Lecho_growth:
 xor ebp,ebp
.Lecho_arc:
 mov ecx,64
 sub ecx,ebp
 mov r8d,ecx
 imul r8d,ecx
 imul ecx,ebp
 add ecx,ecx
 mov r9d,ebp
 imul r9d,ebp
 .irp pair,1,0
 movzx eax,byte ptr [rsi+\pair]
 imul eax,r8d
 movzx edx,byte ptr [rsi+\pair+2]
 imul edx,ecx
 add eax,edx
 movzx edx,byte ptr [rsi+\pair+4]
 imul edx,r9d
 add eax,edx
 shr eax,12
 .if \pair == 1
 mov ebx,eax
 imul edi,eax,640
 .endif
 .endr
 add edi,eax
 lea edi,echo_glass[rdi*4]
 mov dword ptr [rdi+2560],0x612644
 mov dword ptr [rdi+4],0x923746
 mov dword ptr [rdi],0xff6e38
 mov eax,r15d
 shr eax,1
 sub eax,ebp
 test al,63
 jnz 1f
 # The root enters at y=0. Allow a full halo before lighting it.
 cmp ebx,13
 jb 1f
 call .Lecho_lantern
1: inc ebp
 cmp ebp,64
 jbe .Lecho_arc
 add esi,6
 cmp byte ptr [rsi],0
 jne .Lecho_growth
 ret

# Add a warm falloff around each point of light, saturating the colour.
.Lecho_lantern:
 mov edx,-12
1: imul eax,edx,2560
 lea r8d,[rdi+rax-48]
 mov ecx,-12
2: mov eax,ecx
 imul eax,eax
 mov r9d,edx
 imul r9d,r9d
 add eax,r9d
 sub eax,144
 jns 3f
 imul eax,eax
 shr eax,10
 imul eax,eax,0x080301
 movd xmm0,eax
 movd xmm1,[r8]
 paddusb xmm0,xmm1
 movd [r8],xmm0
3: add r8d,4
 inc ecx
 cmp ecx,12
 jle 2b
 inc edx
 cmp edx,12
 jle 1b
 mov eax,0xffb143
 mov [rdi-4],eax
 mov [rdi+4],eax
 mov [rdi-2560],eax
 mov [rdi+2560],eax
 mov dword ptr [rdi],0xfffdeb
 ret
.size echo_art,.-echo_art
