/*
 * Kestrel down. Internal 320x251 picture, painted back to front.
 * signal_art(stage, frame) uses SysV AMD64. All pass registers are local.
 * The guard is off-camera sky for incoming trails, mountains and sparks.
 */
.intel_syntax noprefix
.equ step,448*4
.bss
.balign 64
.skip 64*step+64*4
scene: .skip 315*step-64*4
level: .skip 4
moment: .skip 4
.section .rodata
sky:
.long 0x060c21,0x080e23,0x0a1029,0x0d122d,0x0f1630
.long 0x121938,0x161c40,0x1a2046,0x21234c,0x272553
.long 0x302a59,0x392d60,0x473166,0x5a366b,0x753f6d
.long 0x984969,0xbd5a6a,0xe57869,0xfa9766,0xffb367
.long 0xffd882,0xffefd5
clouds:
.long 0x387899,0x2a668b,0x2d7293,0x4195aa
.long 0x469ca9,0x7ac1bd,0x92ccc3,0x5cabb7
.long 0x499faa,0x428aa5,0x4f93aa,0x427f9d
.long 0x325984,0x3f81a2,0x41859e,0x5298a6
rings:
.long 0x495a83,0x587497,0x6e9eb5,0x87b2c1
.long 0x90bbc0,0xa3cace,0x6f8ba5,0x537194
.long 0x3f4d76,0x425378,0x51638d,0x728ea7
.long 0x8caab9,0x98bdd1,0xafced4,0xc3dbda
.long 0x6e9ab1,0x547294,0x374066,0x233155
.long 0x5d7795,0xa0aada,0x9ebfce,0x54759c
.long 0x344c72,0x344c72,0x354270,0x334676
.long 0x384674,0x634f75,0x9e7b89,0x38537f
.text
.global signal_art
.type signal_art,@function
signal_art:
 push rbx
 push rbp
 push r12
 push r13
 push r14
 push r15
 mov [level],edi
 mov [moment],esi
 test edi,edi
 jz .Lnoise
 call panorama
 call stars
 call landscape
 call sparkle
 cmp dword ptr [level],3
 jb 1f
 call aurora
1:
 call wreck
 cmp dword ptr [level],2
 jb 2f
 call overgrowth
2:
 call scout
 jmp .Lcopy
.Lnoise:
 mov eax,esi
 shr eax,1
 mov edi,offset scene
 mov esi,251
3:
 mov ecx,320
4:
 imul eax,eax,1664525
 add eax,1013904223
 mov edx,eax
 shr edx,27
 imul edx,edx,0x010302
 add edx,0x04122a
 test esi,1
 jz 5f
 shr edx,1
 and edx,0x7f7f7f
5:
 mov [rdi],edx
 add rdi,4
 loop 4b
 add rdi,step-320*4
 dec esi
 jnz 3b
.Lcopy:
 lea rdi,[fb+(640*49+22)*4]
 mov esi,offset scene
 mov edx,251
6:
 mov ecx,160
 rep movsq
 add rsi,step-320*4
 add rdi,320*4
 dec edx
 jnz 6b
 pop r15
 pop r14
 pop r13
 pop r12
 pop rbp
 pop rbx
 ret
.size signal_art,.-signal_art

# The gas giant. A displaced disk casts shadow on the opposite limb.
# Latitude bends on the sphere; the same inclined equator carries rings.
panorama:
 mov ebx,0x1296dc1
 mov edx,offset scene
 xor esi,esi
.Lrow:
 lea r14d,[rsi-79]
 xor edi,edi
.Lpx:
 imul ebx,ebx,1664525
 add ebx,1013904223
 mov ebp,ebx
 shr ebp,29
 lea eax,[rsi+rbp]
 shr eax,3
 mov ecx,21
 cmp eax,ecx
 cmova eax,ecx
 mov r15d,[sky+rax*4]
 lea r13d,[rdi-99]
 imul r8d,r13d,9
 sar r8d,5
 add r8d,r14d
 mov r9d,r13d
 imul r9d,r9d
 mov r10d,r14d
 imul r10d,r10d
 add r10d,r9d
 cmp r10d,64*64
 ja .Lair
 mov r15d,0x87ded5
 cmp r10d,63*63
 ja .Lorbits
 mov r15d,0x54b3bd
 cmp r10d,62*62
 ja .Lorbits
 lea eax,[r13-20]
 lea ecx,[r14-24]
 imul eax,eax
 imul ecx,ecx
 add eax,ecx
 mov r15d,0x121a37
 cmp eax,58*58
 jb .Lorbits
 mov r15d,0x192546
 cmp eax,61*61
 jb .Lorbits
 mov r15d,0x254568
 cmp eax,64*64
 jb .Lorbits
 mov eax,64*64
 sub eax,r10d
 cvtsi2ss xmm0,eax
 sqrtss xmm0,xmm0
 cvttss2si eax,xmm0
 shr eax,1
 add eax,r8d
 shr ebp,2
 add eax,ebp
 sar eax,1
 and eax,15
 mov r15d,[clouds+rax*4]
 jmp .Lorbits
.Lair:
 cmp r10d,83*83
 ja .Lorbits
 mov eax,83*83
 sub eax,r10d
 imul eax,eax
 shr eax,17
 imul eax,eax,0x0101
 add r15d,eax
.Lorbits:
 test r8d,r8d
 jns .Lring
 cmp r10d,64*64
 jb .Ltransit
.Lring:
 mov ecx,r8d
 imul ecx,ecx
 imul ecx,ecx,22
 add ecx,r9d
 sub ecx,74*74
 cmp ecx,8192
 jae .Ltransit
 shr ecx,8
 mov r15d,[rings+rcx*4]
 test r8d,r8d
 jns .Ltransit
 and r15d,0xfefefe
 shr r15d,1
.Ltransit:
 # A little moon biting through the rim.
 lea eax,[rdi-51]
 lea ecx,[rsi-33]
 imul eax,eax
 imul ecx,ecx
 add eax,ecx
 cmp eax,22*22
 ja .Lstore
 mov r15d,0xfde5ae
 cmp eax,21*21
 ja .Lstore
 mov r15d,0x3c3c62
 cmp eax,20*20
 ja .Lstore
 mov r15d,0x14152e
 cmp eax,18*18
 ja .Lstore
 mov r15d,0x0c1024
.Lstore:
 mov [rdx],r15d
 add rdx,4
 inc edi
 cmp edi,320
 jb .Lpx
 add rdx,step-320*4
 inc esi
 cmp esi,251
 jb .Lrow
 ret

# Stars wink at staggered phases across a deep field.
stars:
 mov ebx,8312
 mov esi,290
.Lstars:
 imul ebx,ebx,1664525
 add ebx,1013904223
 mov edi,ebx
 shr edi,23
 cmp edi,319
 ja .Lskip_star
 mov ecx,ebx
 shr ecx,11
 and ecx,127
 lea eax,[rdi-99]
 lea edx,[rcx-79]
 imul eax,eax
 imul edx,edx
 add eax,edx
 cmp eax,66*66
 jb .Lskip_star
 lea eax,[rdi-51]
 lea edx,[rcx-33]
 imul eax,eax
 imul edx,edx
 add eax,edx
 cmp eax,24*24
 jb .Lskip_star
 imul edx,ecx,448
 add edx,edi
 lea rdx,[scene+rdx*4]
 mov eax,[moment]
 shr eax,2
 add eax,ebx
 and eax,31
 cmp eax,28
 jae .Lflare
 imul eax,eax,0x040405
 add eax,0x4b5171
 mov [rdx],eax
 jmp .Lskip_star
.Lflare:
 mov dword ptr [rdx],0xd8e9ff
 test bl,3
 jnz .Lskip_star
 mov dword ptr [rdx-step],0x899fbe
 mov dword ptr [rdx+step],0x7993b3
 mov dword ptr [rdx+4],0x899fbe
 mov dword ptr [rdx-4],0x7699ba
.Lskip_star:
 dec esi
 jnz .Lstars
 ret
.section .note.GNU-stack,"",@progbits

# A face lists the top and bottom of its two vertical edges. Zero area
# faces are drawn as fine edges. Signed 16.16 interpolation.
.macro face c,a,b,d,e,f,g
 .long \c
 .word \a,\b,\d,\e,\f,\g
.endm
.macro seam c,a,b,e,f
 face \c,\a,\b,\b,\e,\f,\f
.endm
.macro ridge c,a,b,e,f
 face \c,\a,\b,250,\e,\f,250
.endm
.section .rodata
ground:
 # Traces from the short exposure on the next reel.
 seam 0x474866,195,18,218,6
 seam 0x474866,218,6,239,10
 seam 0x474866,239,10,258,6
 seam 0x474866,258,6,283,21
 seam 0x474866,283,21,309,17
 seam 0x514b76,243,65,258,75
 seam 0x514b76,258,75,275,66
 seam 0x514b76,275,66,289,71
 seam 0x514b76,289,71,295,56
 ridge 0x946079,0,140,37,149
 ridge 0xa46c82,37,149,52,141
 ridge 0x945d7b,52,141,82,155
 ridge 0xaa6e80,82,155,110,143
 ridge 0xba8089,110,143,143,155
 ridge 0xb4727e,143,155,171,136
 ridge 0x9e6079,171,136,199,146
 ridge 0xa46786,199,146,225,128
 ridge 0x9f6583,225,128,256,151
 ridge 0xb07184,256,151,294,121
 ridge 0x9a6888,294,121,319,147
 face 0xffad91,86,154,158,110,143,143
 face 0xe98f82,153,149,156,171,136,136
 face 0xd68a83,210,138,151,225,128,128
 face 0xf69981,279,133,141,294,121,121
 # Ice spires and reflected light on the fault lines.
 ridge 0x493e68,0,113,21,136
 ridge 0x413963,21,136,24,132
 ridge 0x514270,24,132,58,164
 ridge 0x57436a,58,164,77,155
 ridge 0x4c3c64,77,155,82,157
 ridge 0x765173,82,157,96,152
 ridge 0x624969,96,152,108,161
 ridge 0x674d73,108,161,132,166
 ridge 0x593c61,132,166,149,145
 ridge 0x4e3b62,149,145,157,153
 ridge 0x583d63,157,153,167,134
 ridge 0x44365a,167,134,185,154
 ridge 0x62456a,185,154,197,151
 ridge 0x553d62,197,151,219,163
 ridge 0x59507a,219,163,265,151
 ridge 0x68527a,265,151,278,137
 ridge 0x4a446d,278,137,285,143
 ridge 0x544676,285,143,304,109
 ridge 0x332d57,304,109,315,128
 ridge 0x393456,315,128,319,116
 face 0xf79c91,0,113,113,13,127,137
 face 0xbc6d80,13,127,137,24,139,141
 face 0xffb68a,24,132,132,37,145,150
 face 0xba7081,37,145,150,67,171,171
 face 0xffbb99,135,162,168,149,145,145
 face 0xc07992,149,145,145,154,150,158
 face 0xffc593,149,168,174,167,134,134
 face 0xaa6b83,289,136,155,304,109,109
 face 0xfcb791,284,145,150,304,109,109
 face 0x7d618b,304,109,109,313,125,158
 # The plain.
 ridge 0x947393,0,174,99,166
 ridge 0x947393,99,166,193,171
 ridge 0x947393,193,171,319,162
 face 0xf59687,57,170,173,128,168,168
 face 0xd98685,114,170,172,189,171,175
 face 0x705682,31,176,176,132,177,180
 ridge 0x374977,0,181,184,174
 ridge 0x374977,184,174,319,178
 face 0x6073a3,69,178,179,141,176,176
 face 0x6073a3,22,182,184,142,180,180
 face 0xb0a0b6,46,180,180,103,180,181
 # Foreground ridges
 ridge 0x211e3e,0,148,25,161
 ridge 0x272445,25,161,46,178
 ridge 0x29294d,46,178,75,191
 ridge 0x342d58,75,191,166,199
 ridge 0x29254a,166,199,263,189
 ridge 0x272445,263,189,288,165
 ridge 0x241d41,288,165,319,138
 face 0x6a5f83,0,148,148,25,161,168
 face 0x443456,25,161,168,53,183,183
 face 0x9d778e,288,165,169,319,138,138
 face 0x786389,40,190,193,117,194,194
 face 0x5b547b,51,193,193,150,197,199
 .long -1
.text
landscape:
 mov esi,offset ground
paint:
 mov r15d,[rsi]
 cmp r15d,-1
 je .Lpainted
 movsx edi,word ptr [rsi+4]
 movsx ecx,word ptr [rsi+10]
 sub ecx,edi
 movsx r10d,word ptr [rsi+6]
 movsx r11d,word ptr [rsi+8]
 movsx eax,word ptr [rsi+12]
 sub eax,r10d
 shl eax,16
 cdq
 idiv ecx
 mov r8d,eax
 movsx eax,word ptr [rsi+14]
 sub eax,r11d
 shl eax,16
 cdq
 idiv ecx
 mov r9d,eax
 shl r10d,16
 shl r11d,16
 add r10d,0x8000
 add r11d,0x8000
.Lstrip:
 mov eax,r10d
 sar eax,16
 mov edx,r11d
 sar edx,16
 sub edx,eax
 imul eax,eax,448
 add eax,edi
 cdqe
 lea rax,[scene+rax*4]
.Lfill:
 mov [rax],r15d
 add rax,step
 dec edx
 jns .Lfill
 add r10d,r8d
 add r11d,r9d
 inc edi
 dec ecx
 jns .Lstrip
 add rsi,16
 jmp paint
.Lpainted:
 ret

.section .rodata
keel:
 # Far wing and the surviving half of the rudder.
 face 0x151529,164,160,162,214,167,186
 face 0x231f34,214,167,186,301,161,166
 seam 0xb79496,251,164,301,161
 face 0x0b1126,194,169,171,237,111,171
 face 0x0a1022,237,111,171,247,110,164
 face 0x0a1022,247,110,164,249,156,163
 face 0x867a8c,202,160,160,237,111,114
 face 0xbda59a,237,111,114,247,110,111
 face 0x3d3955,203,160,167,236,116,145
 face 0x272b4c,214,148,164,236,134,155
 face 0x1f2341,239,115,152,245,112,148
 face 0xe96b45,225,131,135,239,126,130
 face 0x121429,219,142,151,242,137,149
 face 0x8192a2,226,141,144,232,139,142
 # Twin exhaust bells.
 face 0x0c1223,231,155,182,262,147,179
 face 0x141831,262,147,162,266,149,162
 face 0x070e20,263,166,179,270,164,179
 face 0x28304f,251,151,158,265,148,153
 face 0x726079,255,152,152,265,147,148
 face 0x463758,253,169,174,268,165,167
 face 0x121328,258,151,162,260,149,162
 face 0x121328,260,169,177,262,166,177
 # Fuselage, open service hatches and thermal tiles.
 face 0x0a1122,109,199,203,131,180,209
 face 0x0a1122,131,180,209,159,171,211
 face 0x0b142a,159,171,210,235,151,189
 face 0x0c1426,235,151,189,251,151,182
 face 0x3c455f,124,190,194,143,175,192
 face 0x687087,143,175,192,159,170,184
 seam 0xc0c4c4,142,175,159,170
 face 0x75697b,159,170,180,233,151,158
 seam 0xffc49f,159,170,233,151
 face 0x414767,159,180,185,233,158,169
 face 0x2c3352,159,186,192,233,169,175
 face 0x4f5571,234,152,163,244,151,159
 face 0x151e38,234,163,182,247,159,177
 # Cockpit. One orange pane still has power.
 face 0x111a2e,129,186,191,139,179,187
 face 0x211f32,139,179,187,153,176,184
 face 0xffab63,132,186,189,139,181,186
 face 0x5dabb6,141,181,185,146,180,184
 face 0x2b5164,148,179,183,151,178,182
 face 0x6b5b70,118,194,196,157,186,187
 face 0x0b142a,155,173,192,158,173,193
 face 0x14192f,161,175,193,169,172,191
 face 0x293351,163,175,182,168,174,181
 face 0x702e32,171,169,180,174,169,179
 face 0xfb714a,171,168,174,173,167,173
 seam 0x26324e,183,166,187,181
 face 0x0e172c,192,164,180,216,158,174
 face 0x2d314a,194,167,172,214,161,166
 face 0x7e798b,193,163,165,216,157,159
 face 0x2c324e,218,160,173,222,158,170
 face 0x131b34,226,154,182,228,153,185
 # Split panel, near wing sheared off, aerials.
 face 0x121426,196,149,153,202,139,152
 face 0x151328,201,129,137,206,145,150
 face 0x101329,191,130,130,200,133,140
 face 0x101329,200,133,140,214,119,120
 seam 0xb77f7b,191,130,200,133
 seam 0x9d809c,200,133,214,119
 seam 0x151328,193,119,205,131
 face 0x0f1229,191,118,120,194,117,120
 face 0x0c1328,197,161,162,200,147,161
 face 0x101427,199,147,161,213,150,159
 face 0x41394b,201,148,151,213,150,150
 face 0x11162b,151,170,174,174,153,173
 seam 0xe99169,151,170,174,153
 face 0x191c36,174,153,173,181,159,169
 face 0x10132a,177,148,167,178,148,166
 face 0x171931,91,203,204,191,181,212
 face 0x0b1425,191,181,212,285,181,199
 face 0x485677,91,203,204,191,181,186
 face 0x312e49,191,181,186,285,181,182
 face 0x1f2841,111,201,202,181,186,200
 face 0x53627f,126,201,202,186,193,198
 seam 0xa68d93,91,203,191,181
 face 0x0c0f20,207,188,207,222,183,196
 face 0x38435f,239,184,189,281,183,184
 # Ridge of ice and ejecta.
 ridge 0x0b1125,0,180,35,198
 ridge 0x0b1125,35,198,52,190
 ridge 0x091022,52,190,68,196
 ridge 0x091022,68,196,121,208
 ridge 0x0b1125,121,208,149,202
 ridge 0x0b1125,149,202,186,207
 ridge 0x0b1125,186,207,201,201
 ridge 0x0b1125,201,201,242,193
 ridge 0x0b1125,242,193,258,207
 ridge 0x0b1125,258,207,272,185
 ridge 0x0b1125,272,185,289,193
 ridge 0x0b1125,289,193,319,172
 face 0x253052,0,180,180,36,197,204
 face 0x233054,36,198,203,52,190,190
 face 0x4b5576,52,190,190,83,201,204
 face 0x343b5d,118,209,214,149,202,202
 face 0x222e52,149,202,214,183,207,209
 face 0x343b5d,185,207,213,242,193,193
 face 0x47587a,256,209,219,272,185,185
 face 0x262d48,272,185,185,294,195,207
 face 0x47577d,289,193,198,319,172,172
 face 0x303e61,7,209,209,89,215,218
 face 0x192446,78,236,240,169,224,224
 face 0x1c294c,154,224,224,225,231,238
 face 0x394266,214,219,225,304,210,210
 face 0x1b294a,240,245,248,319,218,218
 .long -1
.text
wreck:
 mov esi,offset keel
 call paint
 mov ebx,0
1:
 imul eax,ebx,5
 mov ecx,ebx
 neg ecx
 imul ecx,ecx,448
 lea edx,[rax+rcx]
 movsxd rdx,edx
 mov dword ptr [scene+rdx*4+170*step+196*4],0xffc076
 mov dword ptr [scene+rdx*4+170*step+197*4],0xff883a
 inc ebx
 cmp ebx,4
 jb 1b
 test dword ptr [moment],32
 jz 2f
 mov dword ptr [scene+147*step+177*4],0xfff7a5
 mov dword ptr [scene+146*step+177*4],0xff3246
 mov edx,offset scene+147*step+177*4
 mov eax,0x852317
 call glimmer
2:
 mov edx,offset scene+185*step+136*4
 mov eax,0x642210
 jmp glimmer

# The pattern in the well, this time at landscape scale. Each quadratic
# arc carries one optional frond at its midpoint.
.section .rodata
ferns:
 .word 244,105,224,92,196,104,  -13,-4
 .word 196,104,183,112,193,119, 0,0
 .word 216,76,208,57,192,70,   -14,-8
 .word 192,70,183,84,196,87,   0,0
 .word 196,87,206,86,199,78,   0,0
 .word 253,114,268,90,283,82, 10,-9
 .word 283,82,305,74,307,95,  0,0
 .word 307,95,303,104,297,95, 0,0
.word 257,170,285,135,244,105, 43,-24
.word 244,105,222,91,215,72,  26,-27
.word 215,72,210,48,223,32,   29,-14
.word 223,32,236,16,254,16,   25,12
.word 254,16,281,15,289,34,   0,0
.word 289,34,298,52,282,61,   0,0
.word 282,61,265,67,262,51,   0,0
.word 262,51,262,38,274,39,   0,0
.word 274,39,282,42,276,49,   0,0
blossom:
.word -1
saplings:
.word 243,226,279,221,287,197, -14,-3
.word 287,197,297,173,317,166, 13,2
.word 287,197,280,174,271,176, 0,0
.word 41,242,56,217,43,203, 13,-4
.word 43,203,25,186,27,172, 12,-4
.word 40,213,32,197,20,209, 0,0
.word -1
veins:
.word 0,221,24,207,39,221, 0,0
.word 39,221,69,235,106,221, 0,0
.word 106,221,156,209,171,228, 0,0
.word 171,228,201,255,238,222, 0,0
.word 238,222,269,194,312,204, 0,0
.word 39,221,60,213,57,195, 0,0
.word 106,221,111,202,149,197, 0,0
.word 136,217,125,229,153,240, 0,0
.word 170,228,191,210,190,184, 0,0
.word 190,184,218,169,211,148, 0,0
.word 238,222,251,205,245,192, 0,0
.word 235,222,269,229,279,245, 0,0
.word 279,207,286,225,311,217, 0,0
.word -1
.text
aurora:
 mov esi,offset ferns
 xor ebx,ebx
 jmp spiral
overgrowth:
 mov esi,offset veins
 mov ebx,1
 call spiral
 mov esi,offset saplings
 xor ebx,ebx
spiral:
 movsx eax,word ptr [rsi]
 test eax,eax
 js .Lsprouted
 xor ebp,ebp
.Larc:
 mov ecx,64
 sub ecx,ebp
 mov r8d,ecx
 imul r8d,ecx
 imul ecx,ebp
 add ecx,ecx
 mov r9d,ebp
 imul r9d,ebp
 .irp pair,0,2
 movsx eax,word ptr [rsi+\pair]
 imul eax,r8d
 movsx edx,word ptr [rsi+\pair+4]
 imul edx,ecx
 add eax,edx
 movsx edx,word ptr [rsi+\pair+8]
 imul edx,r9d
 add eax,edx
 sar eax,12
 .if \pair==0
 mov r12d,eax
 .else
 mov r13d,eax
 .endif
 .endr
 imul eax,r13d,448
 add eax,r12d
 lea rdx,[scene+rax*4]
 test ebx,ebx
 jnz .Lcoral
 test ebp,15
 jnz 1f
 mov eax,0x00291f
 call glimmer
1:
 mov dword ptr [rdx+4],0x148e71
 mov dword ptr [rdx+step],0x148e71
 mov dword ptr [rdx-4],0x41d79c
 mov dword ptr [rdx],0xa9ffd1
 mov eax,[moment]
 shr eax,2
 add eax,r13d
 add eax,r12d
 test eax,7
 jnz 2f
 mov dword ptr [rdx-step-4],0xf7ffd1
2:
 cmp ebp,32
 jne .Lmorearc
 movsx r14d,word ptr [rsi+12]
 movsx r15d,word ptr [rsi+14]
 test r14d,r14d
 jz .Lmorearc
 call plume
 jmp .Lmorearc
.Lcoral:
 mov eax,[moment]
 shr eax,1
 add eax,r12d
 add eax,r13d
 and eax,31
 cmp eax,5
 ja 1f
 mov eax,0x0c0401
 call glimmer
1:
 mov dword ptr [rdx+step],0x892237
 mov dword ptr [rdx],0xfc6535
 cmp ebp,64
 jne .Lmorearc
 mov eax,0x552211
 call glimmer
 mov dword ptr [rdx],0xfff092
 mov dword ptr [rdx+4],0xffc642
 mov dword ptr [rdx-4],0xffac38
 mov dword ptr [rdx-step],0xfb661f
.Lmorearc:
 inc ebp
 cmp ebp,64
 jbe .Larc
 add esi,16
 jmp spiral
.Lsprouted:
 cmp rsi,offset blossom
 jne 1f
 mov edx,offset scene+49*step+276*4
 mov eax,0xb77524
 call glimmer
 mov dword ptr [rdx],0xffffee
 mov dword ptr [rdx-step],0xffffbb
 mov dword ptr [rdx+step],0xffca81
 mov dword ptr [rdx+4],0xffbe57
 mov dword ptr [rdx-4],0xffee92
1:
 ret

# Luminous rib and tapered leaf with hooked tip. Q6 parameter in edi.
plume:
 xor edi,edi
.Lleaf:
 mov eax,64
 sub eax,edi
 imul eax,edi
 mov r8d,eax
 shr r8d,8
 mov ecx,r14d
 imul ecx,edi
 sar ecx,6
 add ecx,r12d
 mov edx,r15d
 imul edx,edi
 sar eax,1
 sub edx,eax
 sar edx,6
 add edx,r13d
 imul edx,edx,448
 add edx,ecx
 lea rdx,[scene+rdx*4]
 test edi,15
 jnz 1f
 mov eax,0x093212
 call glimmer
1:
 mov ecx,r8d
 neg ecx
.Lpin:
 imul eax,ecx,step
 cdqe
 mov dword ptr [rdx+rax],0x2cbd69
 test ecx,ecx
 js 2f
 mov dword ptr [rdx+rax],0x7ded55
 jnz 2f
 mov dword ptr [rdx+rax],0xe4ff91
2:
 inc ecx
 cmp ecx,r8d
 jle .Lpin
 inc edi
 cmp edi,64
 jbe .Lleaf
 ret

# Saturating light, eight-pixel radius centered at rdx. Color in eax.
glimmer:
 movd xmm0,eax
 pxor xmm3,xmm3
 punpcklbw xmm0,xmm3
 lea r10,[rdx-8*step-8*4]
 mov r11d,-8
1:
 mov ecx,-8
2:
 mov eax,ecx
 imul eax,eax
 mov r9d,r11d
 imul r9d,r9d
 add eax,r9d
 cmp eax,64
 jae 3f
 sub eax,64
 imul eax,eax
 shr eax,4
 movd xmm1,eax
 pshuflw xmm1,xmm1,0
 pmullw xmm1,xmm0
 psrlw xmm1,8
 packuswb xmm1,xmm3
 movd xmm2,[r10]
 paddusb xmm1,xmm2
 movd [r10],xmm1
3:
 add r10,4
 inc ecx
 cmp ecx,8
 jle 2b
 add r10,step-17*4
 inc r11d
 cmp r11d,8
 jle 1b
 ret

.section .rodata
suit:
.ascii "....665....\0"
.ascii "...65113...\0"
.ascii "...518773..\0"
.ascii "...527711..\0"
.ascii ".33.4613...\0"
.ascii ".225553....\0"
.ascii ".2435254...\0"
.ascii ".2433253...\0"
.ascii ".2237253...\0"
.ascii ".2233243...\0"
.ascii "..33214....\0"
.ascii "...4242....\0"
.ascii "...4232....\0"
.ascii "..43.321...\0"
.ascii "..21..21...\0"
.ascii ".111..111..\0"
.byte 0
fabric:
.long 0,0x080d1e,0x282544,0x4e4c68,0x847e98,0xe8c6ae,0xffedc1,0xff7036,0xffdf95
.text
scout:
 mov esi,offset suit
 mov edx,offset scene+76*4+190*step
1:
 lodsb
 and eax,255
 test eax,eax
 jz 3f
 sub eax,48
 js 2f
 mov eax,[fabric+rax*4]
 mov [rdx],eax
2:
 add edx,4
 jmp 1b
3:
 add edx,step-11*4
 cmp byte ptr [rsi],0
 jne 1b
 ret

.section .rodata
beacons:
.word 195,18,218,6,239,10,258,6,283,21,309,17
.word 243,65,258,75,275,66,289,71,295,56
.word 45,12,171,93,18,58,-1
.text
sparkle:
 mov esi,offset beacons
.Lpoints:
 movzx eax,word ptr [rsi]
 cmp eax,65535
 je .Lgrain
 movzx edx,word ptr [rsi+2]
 imul edx,edx,448
 add edx,eax
 lea rdx,[scene+rdx*4]
 mov eax,0x152341
 call glimmer
 mov dword ptr [rdx],0xe2ffff
 add esi,4
 jmp .Lpoints
.Lgrain:
 # Distant ice catches the sun on the slope facing the horizon.
 mov ebx,223
 mov ebp,1320
 mov eax,0x0b0709
 movd xmm1,eax
1:
 imul ebx,ebx,1664525
 add ebx,1013904223
 mov edi,ebx
 shr edi,23
 cmp edi,320
 jae 2f
 mov eax,ebx
 shr eax,13
 and eax,63
 imul eax,eax,448
 add edi,eax
 movd xmm0,[scene+120*step+rdi*4]
 paddusb xmm0,xmm1
 movd [scene+120*step+rdi*4],xmm0
2:
 dec ebp
 jnz 1b
 # A pin of sunlight caught at the eclipse contact.
 mov edx,offset scene+45*4+12*step
 mov eax,0xaa8960
 call glimmer
 mov ebx,1
3:
 mov eax,ebx
 imul eax,eax,step
 mov dword ptr [rdx+rax],0xffdfa5
 neg rax
 mov dword ptr [rdx+rax],0xffdfa5
 mov dword ptr [rdx+rbx*4],0xffefb5
 mov eax,ebx
 neg rax
 mov dword ptr [rdx+rax*4],0xffefb5
 inc ebx
 cmp ebx,5
 jb 3b
 mov dword ptr [rdx],0xffffff
 ret
