/*
 * Xenolab   /   transmission microscope
 *
 * specimen(x, y, radius, readings, frame, appearance)   System V AMD64.
 * Draw the glass through radius inclusive. All coordinates below live on
 * a local +/-128 pixel reticle. Nothing here reads the simulation. Even the
 * draw-order-independent debris and tendrils have their own visual seeds.
 *
 * readings = six dwords, 0..100, in plant, bacteria, fungus, nutrient,
 * toxin, UV order. The caller supplies an on-screen circle (r=113..138).
 * Each private pass may clobber all registers. Helpers within passes
 * preserve rbx/rbp/r12-r15 unless they explicitly use the pass counters.
 * Drawing is single threaded. Backing store includes a guard around the
 * glass so the stems, sprites and light kernels can cross the rim.
 */
.intel_syntax noprefix
.equ pitch,384*4
.bss
.balign 64
.skip 192*pitch+192*4
glass: .skip 192*pitch-192*4
ct_x: .skip 4
ct_y: .skip 4
rad: .skip 4
phase: .skip 4
animal: .skip 4
fungus: .skip 4
food: .skip 4
venom: .skip 4
sun: .skip 4
plant: .skip 4
vigor: .skip 4
stretch: .skip 4
lineage: .skip 4
rng: .skip 4
palette: .skip 4*32
path: .skip 6*4
axis: .skip 4*320
.balign 16
.section .rodata
# Quarter wave, Q8
wav:
.word 0,6,13,19,25,31,38,44,50,56,62,68,74,80,86,92
.word 98,104,109,115,121,126,132,137,142,147,152,157,162,167,172,177
.word 181,185,190,194,198,202,206,209,213,216,220,223,226,229,231,234
.word 237,239,241,243,245,247,248,250,251,252,253,254,255,255,256,256
.word 256
.text
.global specimen
.type specimen,@function
specimen:
 push rbp
 push rbx
 push r12
 push r13
 push r14
 push r15
 mov [ct_x],edi
 mov [ct_y],esi
 mov [rad],edx
 mov [phase],r8d
 imul r9d,r9d,0x7feb352d
 mov eax,r9d
 shr eax,16
 xor r9d,eax
 mov [lineage],r9d
 mov eax,[rcx]
 mov [plant],eax
 imul eax,eax,5
 sub eax,20
 xor edx,edx
 test eax,eax
 cmovs eax,edx
 mov edx,256
 cmp eax,edx
 cmova eax,edx
 mov [vigor],eax
 # Turgor changes fastest in the middle band. The silhouette slackens
 # before the leaves lose all their pigment.
 lea eax,[rax+rax*2]
 shr eax,1
 sub eax,68
 xor edx,edx
 test eax,eax
 cmovs eax,edx
 mov edx,256
 cmp eax,edx
 cmova eax,edx
 mov [stretch],eax
 mov eax,[rcx+4]
 mov [animal],eax
 mov eax,[rcx+8]
 mov [fungus],eax
 mov eax,[rcx+12]
 mov [food],eax
 mov eax,[rcx+16]
 mov [venom],eax
 mov eax,[rcx+20]
 mov [sun],eax
 call liquid
 call drift
 call medium
 call cilia
 call filament
 call fronds
 call mesh
 call fruit
 call fall
 call refraction
 call project
 pop r15
 pop r14
 pop r13
 pop r12
 pop rbx
 pop rbp
 ret
.size specimen,.-specimen

# phase eax modulo 256 -> sine eax in [-256,256]. Clobbers ecx.
wave:
 mov ecx,eax
 and eax,63
 test cl,64
 jz 1f
 neg eax
 add eax,64
1:
 movzx eax,word ptr [wav+rax*2]
 test cl,128
 jz 2f
 neg eax
2: ret

# Visual randomness only. Clobbers eax.
spec_rand:
 imul eax,[rng],1664525
 add eax,1013904223
 mov [rng],eax
 shr eax,8
 ret

# Convert local (edi,esi) to buffer pointer rdx.
.macro address
 imul edx,esi,384
 add edx,edi
 movsxd rdx,edx
 lea rdx,[glass+rdx*4]
.endm
.macro dot x,y,c
 mov dword ptr [rdx+4*(\x)+pitch*(\y)],\c
.endm

# Additive halo at rdx, color eax, radius ecx <= 23.
# Quadratic fade using distance squared and parallel saturating RGB.
halo:
 push rbx
 push rbp
 push rdx
 push rsi
 push rdi
 pxor xmm1,xmm1
 movd xmm0,eax
 punpcklbw xmm0,xmm1
 mov ebx,ecx
 imul ebx,ebx
 mov edi,ecx
 neg edi
 imul eax,edi,pitch
 lea eax,[rax+rdi*4]
 cdqe
 lea rsi,[rdx+rax]
1:
 mov ebp,edi
 imul ebp,ebp
 neg ebp
 add ebp,ebx
 mov r8d,ecx
 neg r8d
2:
 mov eax,r8d
 imul eax,eax
 neg eax
 add eax,ebp
 jle 3f
 shl eax,8
 xor edx,edx
 div ebx
 imul eax,eax
 shr eax,8
 movd xmm2,eax
 pshuflw xmm2,xmm2,0
 pmullw xmm2,xmm0
 psrlw xmm2,8
 packuswb xmm2,xmm1
 movd xmm3,[rsi]
 paddusb xmm3,xmm2
 movd [rsi],xmm3
3:
 add rsi,4
 inc r8d
 cmp r8d,ecx
 jle 2b
 add rsi,pitch-4
 lea eax,[rcx*8]
 sub rsi,rax
 inc edi
 cmp edi,ecx
 jle 1b
 pop rdi
 pop rsi
 pop rdx
 pop rbp
 pop rbx
 ret

# Liquid lens. Remains almost black, with a blue-green corona and
# reflected dock lights. Toxin and UV tinge the field.
liquid:
 mov ebx,[venom]
 imul ebx,ebx
 shr ebx,9
 shl ebx,16
 mov eax,[sun]
 shr eax,2
 add ebx,eax
 mov r8d,0x97e3417
 mov esi,-128
.Lfluid_row:
 mov r9d,esi
 imul r9d,r9d
 mov edi,-128
 address
.Lfluid_px:
 mov eax,edi
 imul eax,eax
 add eax,r9d
 cmp eax,129*129
 ja .Lfluid_next
 imul r8d,r8d,1664525
 add r8d,1013904223
 mov ecx,r8d
 shr ecx,29
 imul ecx,ecx,0x101
 add ecx,ebx
 add ecx,0x001011
 cmp eax,108*108
 jb .Lfluid_dark
 sub eax,108*108
 shr eax,8
 imul eax,eax
 shr eax,3
 imul eax,eax,0x101
 add ecx,eax
 jmp .Lfluid_set
.Lfluid_dark:
 neg eax
 add eax,108*108
 shr eax,10
 imul eax,eax,0x101
 add ecx,eax
.Lfluid_set:
 mov [rdx],ecx
.Lfluid_next:
 add rdx,4
 inc edi
 cmp edi,128
 jle .Lfluid_px
 inc esi
 cmp esi,128
 jle .Lfluid_row
 ret

# Moving floc, fine sediment and translucent bubbles with pin highlights.
drift:
 mov eax,[lineage]
 xor eax,0xb8f41a90
 mov [rng],eax
 mov ebx,498
.Ldust:
 call spec_rand
 movsx edi,al
 movzx ecx,ah
 mov r9d,ecx
 shr eax,16
 and eax,3
 inc eax
 imul eax,[phase]
 shr eax,4
 sub r9d,eax
 movsx esi,r9b
 mov eax,[phase]
 shr eax,1
 add eax,ebx
 call wave
 sar eax,6
 add edi,eax
 address
 cmp ebx,90
 jb .Lbubble
 mov eax,0x063138
 test bl,3
 jnz .Ld1
 mov eax,0x0c5752
 test bl,12
 jnz .Ld1
 mov eax,0x429484
.Ld1:
 mov [rdx],eax
 jmp .Ld2
.Lbubble:
 cmp ebx,27
 jb .Lb2
 dot 0,0,0x398481
 dot 1,0,0x065754
 dot 0,1,0x07605b
 dot 1,1,0x128482
 test bl,1
 jnz .Ld2
 dot 0,0,0x9becd8
 jmp .Ld2
.Lb2:
 cmp ebx,8
 jb .Lb3
 dot -1,-1,0x499a90
 dot 0,-1,0xdbfffe
 dot 1,-1,0x235559
 dot -1,0,0x59b2b3
 dot 0,0,0x022225
 dot 1,0,0x164e54
 dot 0,1,0x125354
 dot 1,1,0x50b49c
 jmp .Ld2
.Lb3:
 dot -1,-2,0x95e9df
 dot 0,-2,0xe0ffff
 dot 1,-2,0x4c9597
 dot -2,-1,0x85dbd1
 dot -1,-1,0x27616c
 dot -2,0,0x488795
 dot -2,1,0x13373e
 dot 2,-1,0x1e3f4b
 dot 2,0,0x20565a
 dot 2,1,0x288378
 dot -1,2,0x0c524e
 dot 0,2,0x1d7a6e
 dot 1,2,0x72d8ae
.Ld2:
 dec ebx
 jnz .Ldust
 ret

# The inspector's scratches and two opposing reflections on the lens.
project:
 mov ebx,[rad]
 mov edi,ebx
 neg edi
.Lmap:
 movsxd rdi,edi
 mov eax,edi
 shl eax,7
 mov edx,ebx
 shr edx,1
 test edi,edi
 jns 1f
 neg edx
1: add eax,edx
 cdq
 idiv ebx
 mov [axis+160*4+rdi*4],eax
 inc edi
 cmp edi,ebx
 jg .Lproject
 jmp .Lmap
.Lproject:
 mov r15d,ebx
 neg r15d
 mov ebp,ebx
 imul ebp,ebp
.Lprow:
 movsxd r15,r15d
 mov esi,[axis+160*4+r15*4]
 imul esi,esi,384
 mov r8d,r15d
 imul r8d,r8d
 mov eax,[ct_y]
 add eax,r15d
 imul eax,eax,640
 add eax,[ct_x]
 lea r9,[fb+rax*4]
 mov r14d,ebx
 neg r14d
.Lppx:
 movsxd r14,r14d
 mov eax,r14d
 imul eax,eax
 add eax,r8d
 mov r11d,ebp
 sub r11d,eax
 js .Lpskip
 mov eax,[axis+160*4+r14*4]
 add eax,esi
 cdqe
 mov edx,[glass+rax*4]
 # Distance to edge via half-radial error. Texture under the lip.
 lea eax,[rbx*8]
 cmp r11d,eax
 jge .Lpstore
 mov edi,r14d
 sub edi,r15d
 mov eax,r14d
 add eax,r15d
 test eax,eax
 jns .Lpreflect
 neg edi
.Lpreflect:
 cmp edi,-8
 jl .Lptop
 cmp edi,64
 jg .Lptop
 lea ecx,[rbx*2]
 cmp r11d,ecx
 jl .Lprise
 lea ecx,[rbx*4]
 cmp r11d,ecx
 jl .Lpedge
 cmp edi,14
 jl .Lptop
 cmp edi,46
 jg .Lptop
 imul ecx,ebx,6
 cmp r11d,ecx
 jg .Lptop
 mov edx,0x1c655d
 jmp .Lpstore
.Lpedge:
 mov edx,0x4e9f91
 cmp edi,12
 jl .Lpstore
 cmp edi,33
 jg .Lpstore
 mov edx,0xa8f4ef
 jmp .Lpstore
.Lprise:
 mov edx,0x84ead5
 cmp edi,10
 jl .Lpstore
 cmp edi,46
 jg .Lpstore
 mov edx,0xf2fff0
 jmp .Lpstore
.Lptop:
 lea ecx,[rbx*2]
 cmp r11d,ecx
 jg .Lplip
 mov edx,0x125451
 cmp edi,-48
 jl .Lpstore
 cmp edi,94
 jg .Lpstore
 mov edx,0x328b7c
 jmp .Lpstore
.Lplip:
 lea ecx,[rbx*4]
 cmp r11d,ecx
 jg .Lpstore
 mov edx,0x093839
.Lpstore:
 mov [r9+r14*4],edx
.Lpskip:
 inc r14d
 cmp r14d,ebx
 jle .Lppx
 inc r15d
 cmp r15d,ebx
 jle .Lprow
 ret

 ret
.section .note.GNU-stack,"",@progbits

# Two drawings of the same crown. Each arc has a control and endpoint
# for live and spent tissue, a width, a leaf vector and an opposing bud.
# Interpolation is performed at the joints, before tracing the curves.
.section .rodata
.macro arc a,b,c,d,e,f,g,h,w,x=0,y=0,t=0,i=0,j=0
 .byte \a,\b,\c,\d, \e,\f,\g,\h, \w,\x,\y,\t,\i,\j
.endm
crown:
.byte -15,48
arc   -8,22,-15, 1, -8,24,-12,16, 3, -7,-12,2
arc  -23,-22,-20,-37, -14,0,-21,3, 3, 10,-9,3,-9,-11
arc  -19,-56,-31,-63, -26,5,-29,9, 3,-14,-1,3, 7,-12
arc  -45,-70,-51,-61, -32,14,-34,19, 2, -2,7,2
arc  -55,-53,-48,-52, -34,22,-35,25, 2
arc  -43,-53,-46,-57, -36,27,-38,28, 1
.byte 127
.byte -21,48
arc -28,39,-28,20, -16,38,-20,29, 4
arc -27, 6,-31,-13, -22,16,-34,15, 4, -14,-11,3, 6,-9
arc -35,-26,-48,-31, -44,14,-52,21, 3, -17,-4,4, 1,-14
arc -59,-38,-70,-31, -60,24,-63,34, 3,  -8, 8,3, -6,-9
arc -82,-22,-77,-12, -67,41,-68,49, 2,  -3, 6,2
arc -72,-2,-63,-8, -69,53,-68,58, 2
arc -58,-13,-64,-17, -68,62,-70,65, 1
arc -69,-18,-67,-13, -71,66,-73,67, 1
.byte 127
.byte 10,49
arc  8,32,26,14,   11,33,23,29,  4
arc 37,3,39,-19,   34,24,42,28,  4, 12,-9,2,-5,-7
arc 41,-36,51,-45, 50,32,54,39, 3, 19,-9,4,-6,-13
arc 60,-53,72,-50, 58,45,59,50, 3, 12, 4,3, 6,-9
arc 85,-47,85,-37, 61,58,61,63, 2,  5, 8,2
arc 85,-26,75,-26, 63,68,63,70, 2
arc 68,-27,70,-33, 64,73,63,76, 1
arc 73,-38,75,-33, 62,77,61,79, 1
.byte 127
.byte -7,47
arc -14,23,-1, 2, -5,35,-7,13, 5
arc  7,-11,-2,-36, -8,-7,3,-24, 5, 13,-11,3,-10,-11
arc -6,-47,-4,-57, 9,-34,19,-30, 5, 25,-15,5,-12,-14
arc -3,-67, 2,-77, 28,-28,35,-20, 4, 28,-13,6,-11,-17
arc  5,-86,14,-94, 43,-12,46,-3, 4, 22,-5,5,-4,-15
arc 24,-103,38,-103, 50,5,51,13, 4, 16,6,4, 3,-10
arc 52,-103,58,-91, 53,20,53,29, 3,  3,10,2
arc 64,-81,56,-73, 55,35,54,40, 2
arc 51,-68,44,-74, 54,46,53,52, 2
arc 40,-81,46,-84, 52,56,54,59, 1
arc 52,-85,50,-79, 55,62,58,60, 1
.byte 127,127
# Wilted and growing pigments, dark to light.
spent:
.long 0x102238,0x1f3441,0x37505a,0x596969,0x968965,0xf9e9c3
.long 0x192938,0x233d4c,0x344c50,0x616254,0x876435,0xa28b43,0xe3c671
.long 0x120b00,0x09090d
budding:
.long 0x092e3d,0x105559,0x11937f,0x38ce95,0x81ffc4,0xfcffdb
.long 0x12503d,0x267d2f,0x72b81c,0xa4d929,0xd7fb3d,0xe8ff78,0xffffcd
.long 0x193703,0x003128
seafoam:
.long 0x0b2b39,0x0e465e,0x188c8e,0x4cc5b1,0x7ef9d1,0xfbffe7
.long 0x0d4f48,0x14834f,0x34b938,0x72de44,0xb7ff54,0xecffa1,0xffffd5
.long 0x083a0d,0x052a3a
gilt:
.long 0x083b30,0x0e6052,0x12954f,0x48ca73,0x93ffad,0xf5ffe8
.long 0x295232,0x658222,0x98b518,0xc6d520,0xedfc3d,0xf7ff88,0xfffdd0
.long 0x293205,0x053025
blossom:
.ascii "...4.3...\0"
.ascii ".3.747.4.\0"
.ascii "..76467..\0"
.ascii "4.35553.4\0"
.ascii "..56865..\0"
.ascii ".765557..\0"
.ascii "4..636.4.\0"
.ascii "...7.74..\0"
.ascii "..4......\0"
.byte 0
petals:
.long 0,0,0,0x998429,0x8ee74c,0xecfa82,0xffffdc,0xc0ff6b,0xfffb5f
.bss
leaf_dx: .skip 4
leaf_dy: .skip 4
leaf_w: .skip 4
depth: .skip 4
angle: .skip 4
shade: .skip 4
.text

# t in eax, 0..64. Current quadratic arc in path, int32 control points.
# -> edi, esi = local x,y, rdx = pixel address. Uses r8-r11.
trace:
 mov r8d,64
 sub r8d,eax
 mov r9d,r8d
 imul r9d,eax
 add r9d,r9d
 imul r8d,r8d
 imul eax,eax
 mov edi,[path]
 imul edi,r8d
 mov esi,[path+4]
 imul esi,r8d
 mov r10d,[path+8]
 imul r10d,r9d
 mov r11d,[path+12]
 imul r11d,r9d
 add edi,r10d
 add esi,r11d
 mov r10d,[path+16]
 imul r10d,eax
 imul eax,[path+20]
 lea edi,[rdi+r10+2048]
 lea esi,[rsi+rax+2048]
 sar edi,12
 sar esi,12
 address
 ret

fronds:
 cmp dword ptr [plant],0
 je .Lno_crown
 mov eax,[lineage]
 shr eax,13
 and eax,3
 mov ecx,offset budding
 cmp eax,1
 jne 1f
 mov ecx,offset seafoam
1:
 cmp eax,2
 jne 2f
 mov ecx,offset gilt
2:
 mov [shade],ecx
 # Interpolate pigments in parallel, reaching saturation before full size.
 mov eax,[vigor]
 add eax,eax
 sub eax,102
 xor edx,edx
 test eax,eax
 cmovs eax,edx
 mov edx,256
 cmp eax,edx
 cmova eax,edx
 movd xmm0,eax
 pshuflw xmm0,xmm0,0
 pxor xmm3,xmm3
 mov edi,[shade]
 mov ecx,14
.Lpg:
 movd xmm1,[rdi+rcx*4]
 movd xmm2,[spent+rcx*4]
 punpcklbw xmm1,xmm3
 punpcklbw xmm2,xmm3
 psubw xmm1,xmm2
 pmullw xmm1,xmm0
 psllw xmm2,8
 paddw xmm1,xmm2
 psrlw xmm1,8
 packuswb xmm1,xmm3
 movd [palette+rcx*4],xmm1
 dec ecx
 jns .Lpg

 xor r14d,r14d
.Lpass:
 lea r12,[crown]
 mov dword ptr [depth],0
.Lstem:
 # Each shoot leans by its own small, seeded amount.
 inc dword ptr [depth]
 mov ecx,[depth]
 imul ecx,ecx,5
 mov eax,[lineage]
 shr eax,cl
 and eax,15
 sub eax,8
 mov [angle],eax
 movsx eax,byte ptr [r12]
 mov [path+16],eax
 movsx eax,byte ptr [r12+1]
 mov [path+20],eax
 add r12,2
.Lstem_arc:
 mov rax,[path+16]
 mov [path],rax
 xor ebp,ebp
.Lmix:
 movsx eax,byte ptr [r12+rbp]
 movsx edx,byte ptr [r12+rbp+4]
 sub eax,edx
 imul eax,[stretch]
 add eax,128
 sar eax,8
 add eax,edx
 mov [path+8+rbp*4],eax
 inc ebp
 cmp ebp,4
 jb .Lmix
 # Water column bends the crown but the roots stay fixed.
 mov ebp,8
.Lsway:
 mov edx,[path+rbp+4]
 # Keep the tallest shoot below the glass label. A collapsing stem
 # folds into the mat while the rest of the frond continues to arch.
 cmp edx,-34
 jge 1f
 lea eax,[rdx+34]
 sar eax,3
 sub edx,eax
1:
 cmp edx,30
 jge 2f
 mov eax,90
 sub eax,[stretch]
 jle 2f
 lea ecx,[rdx-30]
 imul eax,ecx
 sar eax,8
 sub edx,eax
2:
 mov [path+rbp+4],edx
 mov eax,[phase]
 shr eax,1
 add eax,edx
 add eax,[lineage]
 call wave
 neg edx
 add edx,50
 imul eax,edx
 sar eax,13
 imul edx,[angle]
 sar edx,7
 add eax,edx
 add [path+rbp],eax
 add ebp,8
 cmp ebp,16
 jbe .Lsway

 movzx r13d,byte ptr [r12+8]
 test r14d,r14d
 jnz .Lpaint_stem
 # Backscatter first. Draw opposite leaves at slightly staggered nodes.
 mov eax,32
 call trace
 mov eax,[palette+14*4]
 lea ecx,[r13*2+5]
 call halo
 cmp byte ptr [r12+9],0
 je .Lnext_arc
 mov eax,24
 call trace
 movsx r8d,byte ptr [r12+9]
 movsx r9d,byte ptr [r12+10]
 movzx r10d,byte ptr [r12+11]
 call leaf
 cmp byte ptr [r12+12],0
 je .Lnext_arc
 mov eax,49
 call trace
 movsx r8d,byte ptr [r12+12]
 movsx r9d,byte ptr [r12+13]
 mov r10d,3
 call leaf
 jmp .Lnext_arc

.Lpaint_stem:
 xor ebx,ebx
.Lpaint_arc:
 mov eax,ebx
 call trace
 mov eax,[palette+4]
 dot 1,1,eax
 cmp r13d,1
 je .Lhair
 dot 2,0,eax
 dot -1,1,eax
 mov eax,[palette+8]
 dot 1,0,eax
 cmp r13d,2
 je .Lhair
 dot 0,-1,eax
 dot -1,0,eax
 cmp r13d,3
 je .Lglint
 dot 2,0,eax
 dot 0,1,eax
 mov eax,[palette+12]
 dot -2,0,eax
 dot -1,-1,eax
 cmp r13d,5
 jne .Lglint
 mov eax,[palette+4]
 dot 3,0,eax
 dot -3,0,eax
 mov eax,[palette+12]
 dot -2,0,eax
 dot 1,-1,eax
.Lglint:
 mov eax,[palette+16]
 dot -1,0,eax
 mov eax,[palette+12]
 dot 0,0,eax
 jmp .Lteeth
.Lhair:
 mov eax,[palette+16]
 dot 0,0,eax
.Lteeth:
 mov eax,esi
 lea eax,[rax+rdi*2]
 and eax,7
 jnz .Lst_continue
 mov eax,[palette+20]
 dot -1,0,eax
 cmp r13d,3
 ja .Lst_continue
 dot -1,-1,eax
 mov eax,[palette+12]
 dot -2,-2,eax
.Lst_continue:
 inc ebx
 cmp ebx,64
 jbe .Lpaint_arc
 # A narrow raised rib catches the light. Bright spots climb the shoot.
 mov ebx,63
.Lrib:
 mov eax,ebx
 call trace
 mov eax,[palette+12]
 cmp r13d,3
 jb 1f
 mov eax,[palette+16]
1:
 mov ecx,[phase]
 sar ecx,1
 add ecx,esi
 add ecx,edi
 and ecx,15
 jnz 2f
 mov eax,[palette+20]
 dot 1,0,eax
2:
 dot 0,0,eax
 dec ebx
 jns .Lrib
.Lnext_arc:
 add r12,14
 cmp byte ptr [r12],127
 jne .Lstem_arc
 test r14d,r14d
 jz .Lno_flower
 mov eax,[depth]
 imul eax,eax,4
 add eax,[plant]
 cmp eax,68
 jb .Lno_flower
 mov eax,64
 call trace
 imul eax,[depth],27
 add eax,[phase]
 call wave
 sar eax,5
 add eax,15
 mov ecx,eax
 mov eax,0x605416
 call halo
 lea rsi,[blossom]
 lea rdi,[petals]
 sub rdx,4*pitch+16
 call stamp
.Lno_flower:
 inc r12
 cmp byte ptr [r12],127
 jne .Lstem
 inc r14d
 cmp r14d,2
 jb .Lpass
.Lno_crown:
 ret

# A leaf grows from (edi,esi) along r8d,r9d with half width r10d.
# Loss of turgor rotates the blade down and draws its two edges together.
leaf:
 push rbx
 push rbp
 push r12
 push r13
 push r14
 push r15
 mov r12d,edi
 mov r13d,esi
 mov eax,[vigor]
 add eax,269
 imul r8d,eax
 imul r10d,eax
 imul r8d,r8d,19
 imul r10d,r10d,19
 sar r8d,13
 sar r10d,13
 mov [leaf_dx],r8d
 mov [leaf_w],r10d
 mov ecx,r8d
 sar ecx,31
 xor r8d,ecx
 sub r8d,ecx
 add r8d,7
 sub r9d,r8d
 imul r9d,[stretch]
 sar r9d,8
 add r9d,r8d
 mov [leaf_dy],r9d
 mov edi,[leaf_dx]
 sar edi,1
 add edi,r12d
 sar r9d,1
 lea esi,[r13+r9]
 sub esi,2
 address
 mov eax,[palette+13*4]
 lea ecx,[r10*2+6]
 call halo
 xor ebx,ebx
.Lgrow:
 # Centreline from base to tip, concave upward at the base.
 mov edi,[leaf_dx]
 imul edi,ebx
 add edi,32
 sar edi,6
 add edi,r12d
 mov eax,ebx
 add eax,eax
 call wave
 mov r14d,eax
 mov esi,[leaf_dy]
 imul esi,ebx
 mov eax,[leaf_w]
 imul eax,r14d
 mov ebp,eax
 sar ebp,8
 imul eax,eax,5
 sar eax,4
 sub esi,eax
 add esi,32
 sar esi,6
 add esi,r13d
 # Serrated edge and the brighter broken diagonal secondary veins.
 mov r15d,ebp
 neg r15d
.Lblade:
 mov eax,r15d
 imul eax,[leaf_dy]
 sar eax,5
 mov ecx,[leaf_dx]
 sar ecx,31
 xor eax,ecx
 sub eax,ecx
 mov r9d,edi
 sub edi,eax
 add esi,r15d
 address
 sub esi,r15d
 mov edi,r9d
 mov ecx,ebx
 shr ecx,4
 add ecx,6
 mov eax,r15d
 shl eax,2
 add eax,ebx
 and eax,15
 cmp eax,4
 ja .Lvein
 inc ecx
.Lvein:
 test r15d,r15d
 jnz .Ledge
 mov ecx,11
 jmp .Lpigment
.Ledge:
 mov eax,ebp
 neg eax
 cmp r15d,eax
 jne .Lunder
 mov ecx,12
 jmp .Lpigment
.Lunder:
 cmp r15d,ebp
 jne .Lhalf
 mov ecx,10
 jmp .Lpigment
.Lhalf:
 test r15d,r15d
 jns .Lpigment
 inc ecx
.Lpigment:
 mov eax,[palette+rcx*4]
 dot 0,0,eax
 inc r15d
 cmp r15d,ebp
 jle .Lblade
 inc ebx
 cmp ebx,64
 jbe .Lgrow
 pop r15
 pop r14
 pop r13
 pop r12
 pop rbp
 pop rbx
 ret

# Fine capillary mat. Separate trailing hairs, open tangles at the back
# and a sparse, brighter net in front. Hair endpoints respond to the tide.
.section .rodata
hair_back:
.long 0x0b342f,0x0c3c32,0x165046,0x1f5640
.long 0x345f49,0x537046,0x699044,0x97bb57
hair_front:
.long 0x326541,0x508248,0x4e764a,0x799551
.long 0x849e4d,0xafbc60,0xd3ca68,0xffe082
hair_deep:
.long 0x022322,0x0b302b,0x10382b,0x163c32
.long 0x174337,0x254c36,0x345738,0x48603a
hair_gilt:
.long 0x436548,0x5c8655,0x8c9753,0xb6a452
.long 0xbdcc61,0xcace7a,0xd9e781,0xfff7c6
hair_blunt:
.long 0x0b1928,0x102734,0x143135,0x1a3838
.long 0x324444,0x454f41,0x646141,0x867b4b
axons:
.byte -20,35, -28,57, -1,49
.byte  -4,34,  -7,59, 18,55
.byte   9,42,  29,38, 21,61
.byte  -5,31, -22,59, -6,75
.byte -19,42, -39,55,-30,70
.byte -10,40,   2,46,  8,61
.byte   9,43,  -7,44,-21,67
.byte 127
.text

filament:
 mov eax,[lineage]
 xor eax,0xcd113bb8
 mov [rng],eax
 mov ebp,48
.Ltail:
 call spec_rand
 and eax,63
 sub eax,32
 mov [path],eax
 mov dword ptr [path+4],51
 mov r14d,eax
 call spec_rand
 and eax,31
 sub eax,16
 lea eax,[rax+r14*2]
 mov [path+8],eax
 call spec_rand
 and eax,63
 add eax,33
 mov [path+12],eax
 call spec_rand
 and eax,31
 sub eax,16
 lea eax,[rax+r14*2]
 mov [path+16],eax
 # Longest on the axis of the light.
 mov edx,r14d
 imul edx,edx
 shr edx,5
 call spec_rand
 and eax,31
 add eax,84
 sub eax,edx
 mov [path+20],eax
 mov eax,[phase]
 shr eax,1
 imul ecx,ebp,27
 add eax,ecx
 call wave
 sar eax,6
 add [path+16],eax
 lea r12,[hair_back]
 test ebp,3
 jnz .Ltail_do
 lea r12,[hair_front]
.Ltail_do:
 call root_arc
 dec ebp
 jnz .Ltail
 # knotted core
 mov ebp,94
 lea r12,[hair_deep]
 call net
 mov ebp,42
 lea r12,[hair_back]
 jmp net
mesh:
 mov ebp,14
 lea r12,[hair_front]
 call net
 cmp dword ptr [plant],0
 je .Lbare
 lea r12,[hair_gilt]
 lea r15,[axons]
.Laxon:
 xor ebx,ebx
1:
 movsx eax,byte ptr [r15+rbx]
 mov [path+rbx*4],eax
 inc ebx
 cmp ebx,6
 jb 1b
 call root_arc
 add r15,6
 cmp byte ptr [r15],127
 jne .Laxon
.Lbare:
 ret
net:
 cmp dword ptr [plant],8
 ja .Lalive
 lea r12,[hair_blunt]
.Lalive:
 call spec_rand
 and eax,15
 sub eax,8
 mov [path],eax
 mov dword ptr [path+4],55
.Lknot:
 call spec_rand
 mov r14d,eax
 call wave
 imul eax,eax,27
 sar eax,7
 mov [path+8],eax
 lea eax,[r14+64]
 call wave
 imul eax,eax,31
 sar eax,8
 add eax,54
 mov [path+12],eax
 call spec_rand
 and eax,127
 sub eax,64
 add eax,r14d
 mov r14d,eax
 call wave
 imul eax,eax,39
 sar eax,8
 mov [path+16],eax
 lea eax,[r14+64]
 call wave
 imul eax,eax,20
 sar eax,8
 add eax,55
 mov [path+20],eax
 call root_arc
 mov rax,[path+16]
 mov [path],rax
 dec ebp
 jnz .Lknot
 ret

# Trace 64 short segments with two superposed frequencies, fast and
# fine for the hairline, broad and slow to curl the growing tip.
root_arc:
 call spec_rand
 mov r13d,eax
 xor ebx,ebx
.Lrootpt:
 mov eax,ebx
 call trace
 imul eax,ebx,11
 add eax,r13d
 call wave
 imul eax,ebx
 sar eax,13
 add edi,eax
 imul eax,ebx,5
 add eax,r13d
 call wave
 imul eax,ebx
 sar eax,13
 add esi,eax
 address
 mov eax,r13d
 shr eax,5
 add eax,ebx
 and eax,63
 shr eax,4
 mov ecx,r13d
 and ecx,3
 add eax,ecx
 cmp esi,50
 jge .Lrootcolor
 inc eax
.Lrootcolor:
 mov eax,[r12+rax*4]
 cmp r12d,offset hair_gilt
 jne 1f
 dot 1,0,0x6a6e35
1:
 dot 0,0,eax
 test bl,15
 jnz .Lrootn
 test r13b,7
 jnz .Lrootn
 dot 1,0,eax
 dot 2,-1,eax
.Lrootn:
 inc ebx
 cmp ebx,64
 jbe .Lrootpt
 ret

.section .rodata
# Connected hyphae. First column is the load where this branch appears.
# x1 y1 x2 y2 is the new fork, x3 y3 x4 y4 its cap; two budding spores.
veins:
.byte 1,  -16, 38,-38, 39, -50, 36,-54, 18,  -42, 28,-64, 35, 2
.byte 9,   17, 63, 33, 42,  46, 27, 61, 24,   34, 24, 52, 41, 2
.byte 14, -14, 62,-37, 60, -52, 58,-66, 72,  -51, 50,-36, 80, 1
.byte 18,  10, 50, 14, 28,  15, 17, 20, 10,    6, 26, 26, 30, 1
.byte 22, -14, 43,-35, 48, -65, 54,-79, 35,  -64, 46,-41, 62, 3
.byte 27,  18, 61, 42, 63,  61, 62, 68, 45,   53, 50, 49, 79, 2
.byte 34,   9, 54, 33, 34,  52, 15, 73,  8,   45, 12, 69, 21, 3
.byte 42, -11, 33,-19, 31, -37, 29,-43, 11,  -25, 21,-35, 33, 2
.byte 49,  -5, 74, 12, 71,  34, 67, 33, 92,   18, 84, -6, 88, 1
.byte 55, -13, 62,-51, 57, -67, 48,-84, 54,  -56, 71,-36, 72, 2
.byte 61,  14, 55, 49, 42,  68, 35, 85, 26,   57, 30, 79, 54, 3
.byte 65,  -6, 22, 10, 17,  20, 12, 24,-13,    7,-10, 27,  7, 2
.byte 72, -18, 54,-45, 33, -62, 18,-71,  6,  -55,  8,-81, 19, 3
.byte 80,  13, 37, 24, 20,  39,  1, 56,-10,   36, -8, 49,  8, 2
.byte 88, -17, 25,-24,-1,  -25,-19,-12,-24,  -31,-16,-42, -4, 2
.byte 93, -20, 51,-20, 75, -22, 85,-17, 92,  -11, 80,-40, 90, 1
.byte 101
# Low to high light; period 32 pixels along each vascular strand.
vessels:
.long 0xad3024,0xe83b1c,0xfa531e,0xff6826
.long 0xff852c,0xffac47,0xffce62,0xffe58a
capcolors:
.long 0,0x691d19,0xb22918,0xfa481c,0xff842e,0xffcc51,0xfff4a5,0xffffff
smallcap:
.ascii "..56...\0"
.ascii ".6346..\0"
.ascii "532345.\0"
.ascii ".2112..\0"
.ascii ".4..5..\0"
.byte 0
medcap:
.ascii "...565...\0"
.ascii "..64346..\0"
.ascii ".6343345.\0"
.ascii "533433335\0"
.ascii "522322315\0"
.ascii ".4121114.\0"
.ascii ".5..4..5.\0"
.byte 0
bigcap:
.ascii ".....565.....\0"
.ascii "...6644455...\0"
.ascii "..534353335..\0"
.ascii ".64334533345.\0"
.ascii "6434545334345\0"
.ascii "5534334333435\0"
.ascii ".53133433345.\0"
.ascii ".52122312215.\0"
.ascii "..511111114..\0"
.ascii "..4..4.5..4..\0"
.byte 0
.text

# Draw a transparent zero-terminated row sprite at rdx from rsi and
# palette rdi. Each index is written as '0' + n. Clobbers eax,ecx.
stamp:
 xor ecx,ecx
.Lsprite:
 movzx eax,byte ptr [rsi]
 inc rsi
 test eax,eax
 jz .Lsprite_row
 sub eax,48
 js .Lsprite_step
 mov eax,[rdi+rax*4]
 mov [rdx+rcx*4],eax
.Lsprite_step:
 inc ecx
 jmp .Lsprite
.Lsprite_row:
 add rdx,pitch
 cmp byte ptr [rsi],0
 jne stamp
 ret

fruit:
 cmp dword ptr [fungus],5
 ja .Ldeveloped
 cmp dword ptr [fungus],0
 je .Lend_colony
 # An almost clear slide only has a single orange speck near the roots.
 mov edi,-28
 mov esi,43
 address
 mov eax,0x4b1703
 mov ecx,7
 call halo
 dot 0,-1,0xffc54e
 dot 1,-1,0xff7131
 dot -1,0,0xffac38
 dot 0,0,0xee4723
 dot 1,0,0xb63420
 dot 0,1,0xd33521
 dot 1,2,0xe43c28
 dot 1,3,0xb3351d
 ret
.Ldeveloped:
 lea r12,[veins]
.Lcolony:
 movzx eax,byte ptr [r12]
 cmp eax,[fungus]
 ja .Lend_colony
 # The lattice wraps the knot. Spread insertion points around the mass.
 imul ecx,eax,47
 and ecx,31
 sub ecx,18
 mov [path],ecx
 imul ecx,eax,3
 and ecx,15
 add ecx,45
 mov [path+4],ecx
 mov ebp,[fungus]
 sub ebp,eax
 xor ebx,ebx
.Lfork_start:
 movsx eax,byte ptr [r12+rbx+1]
 mov [path+8+rbx*4],eax
 inc ebx
 cmp ebx,4
 jne .Lfork_start
 xor r13d,r13d
 call hypha
 mov rax,[path+16]
 mov [path],rax
 # Fine branchlets at the fork
 mov r13d,8
.Lsprout:
 movsx edi,byte ptr [r12+r13+1]
 movsx esi,byte ptr [r12+r13+2]
 mov [path+16],edi
 mov [path+20],esi
 add edi,[path]
 add esi,[path+4]
 sar edi,1
 sar esi,1
 add edi,5
 sub esi,2
 mov [path+8],edi
 mov [path+12],esi
 call hypha
 mov eax,0x59270b
 mov ecx,5
 call halo
 dot 0,-1,0xffdf71
 dot 1,-1,0xf98a33
 dot -1,0,0xff9f32
 dot 0,0,0xfb401a
 dot 1,0,0xc23115
 add r13d,2
 cmp r13d,12
 jb .Lsprout
 mov r13d,1
 xor ebx,ebx
.Lcap_end:
 movsx eax,byte ptr [r12+rbx+5]
 mov [path+8+rbx*4],eax
 inc ebx
 cmp ebx,4
 jb .Lcap_end
 mov eax,[phase]
 shr eax,1
 movzx ecx,byte ptr [r12]
 imul ecx,ecx,11
 add eax,ecx
 call wave
 sar eax,7
 add [path+16],eax
 # Lift new caps up the last few pixels as they fruit
 mov ecx,8
 sub ecx,ebp
 js .Lopened
 add [path+20],ecx
.Lopened:
 call hypha
 mov eax,0x69230d
 cmp dword ptr [fungus],67
 jb .Llittle_glow
 mov eax,0x89300e
.Llittle_glow:
 mov ecx,12
 call halo
 lea rdi,[capcolors]
 movzx eax,byte ptr [r12+13]
 cmp ebp,8
 jb .Lsmall
 cmp eax,2
 je .Lmedium
 ja .Llarge
.Lsmall:
 lea rsi,[smallcap]
 sub rdx,3*4+pitch*3
 jmp .Ldo_cap
.Lmedium:
 lea rsi,[medcap]
 sub rdx,4*4+pitch*4
 jmp .Ldo_cap
.Llarge:
 lea rsi,[bigcap]
 sub rdx,6*4+pitch*6
.Ldo_cap:
 call stamp
 add r12,14
 jmp .Lcolony
.Lend_colony:
 ret

# r13d = width class. At the base, overlap hot and shaded strands.
# Return last pixel in rdx to sprout a spore there.
hypha:
 xor ebx,ebx
.Lhypha_pt:
 mov eax,ebx
 call trace
 test r13d,r13d
 jnz .Lbranch
 test bl,15
 jnz .Lsolid
 mov eax,0x3a1003
 mov ecx,8
 call halo
.Lsolid:
 dot 0,1,0x9e271c
 dot 1,1,0xbc321d
.Lbranch:
 mov eax,ebx
 movzx ecx,byte ptr [r12]
 add eax,ecx
 and eax,31
 shr eax,3
 cmp r13d,1
 ja .Lthin
 add eax,2
 mov ecx,[vessels+rax*4]
 dot 1,0,ecx
 add eax,2
.Lthin:
 mov eax,[vessels+rax*4]
 dot 0,0,eax
 inc ebx
 cmp ebx,64
 jbe .Lhypha_pt
 ret

# Petri fauna. Ciliates render in their own rotating local frames.
# Each row schedules a body, its orbit and its angle.
.section .rodata
swimmers:
.byte  1,-73,-59,-23,14
.byte 10,100,-12,  0, 0
.byte 16, 68, 77,-32,13
.byte 26,-98, -3,-52, 8
.byte 33, 78,-69, 28, 8
.byte 43,-55, 83,  0, 0
.byte 52,-38,-86,-16,11
.byte 60, 93,  8,-18, 8
.byte 70,-89, 32, 26,10
.byte 84,  4, 94,  0, 0
.byte 94, 12,-76, 15, 8
.byte 101
.text
cilia:
 lea r12,[swimmers]
.Lfloat:
 movzx eax,byte ptr [r12]
 cmp eax,[animal]
 ja .Lbeast_end
 imul ebp,eax,71
 add ebp,[lineage]
 mov eax,[phase]
 shr eax,1
 add ebp,eax
 mov eax,ebp
 call wave
 sar eax,5
 movsx edi,byte ptr [r12+1]
 add edi,eax
 lea eax,[rbp+64]
 call wave
 sar eax,5
 movsx esi,byte ptr [r12+2]
 add esi,eax
 address
 mov r15,rdx
 movzx eax,byte ptr [r12+4]
 test eax,eax
 jz .Lworm
 mov ebx,eax
 imul ebx,ebx
 shl ebx,8
 mov eax,0x0b2729
 mov ecx,15
 call halo
 lea eax,[rbp+53]
 call wave
 sar eax,5
 movsx ecx,byte ptr [r12+3]
 add eax,ecx
 mov ebp,eax
 call wave
 mov r13d,eax
 lea eax,[rbp+64]
 call wave
 mov r14d,eax
 mov esi,-18
.Lbodyrow:
 mov edi,-18
 imul eax,esi,pitch
 cdqe
 lea rdx,[r15+rax-18*4]
.Lbodypx:
 mov eax,edi
 imul eax,r14d
 mov r8d,esi
 imul r8d,r13d
 add r8d,eax
 sar r8d,4
 mov eax,edi
 imul eax,r13d
 mov r9d,esi
 imul r9d,r14d
 sub r9d,eax
 sar r9d,4
 mov eax,r8d
 imul eax,eax
 mov ecx,r9d
 imul ecx,ecx
 lea ecx,[rcx+rcx*8]
 add eax,ecx
 cmp eax,ebx
 ja .Lhairs
 lea ecx,[rax+rax*4]
 shl ecx,2
 mov r10d,ebx
 imul r10d,r10d,13
 cmp ecx,r10d
 jae .Lmembrane
 # internal inclusions and gold nucleus
 mov eax,0x1c625f
 test r9d,r9d
 jle 1f
 mov eax,0x133e49
1:
 mov ecx,r8d
 add ecx,9
 and ecx,63
 cmp ecx,22
 ja .Lnucleus
 cmp r9d,20
 jg .Lnucleus
 cmp r9d,-9
 jl .Lnucleus
 mov eax,0xb4fee1
.Lnucleus:
 lea ecx,[r8-53]
 imul ecx,ecx
 mov r10d,r9d
 imul r10d,r10d
 add ecx,r10d
 cmp ecx,760
 ja .Lcolorcell
 mov eax,0xffb950
 cmp ecx,200
 ja .Lcolorcell
 mov eax,0xfff7bf
 jmp .Lcolorcell
.Lmembrane:
 mov eax,0x57b6a4
 test r9d,r9d
 jg .Lcolorcell
 mov eax,0xbefff4
 jmp .Lcolorcell
.Lhairs:
 lea ecx,[rbx+rbx*2]
 cmp eax,ecx
 ja .Lnextcell
 mov ecx,[phase]
 shr ecx,1
 and ecx,16
 add ecx,r9d
 sar ecx,2
 add ecx,r8d
 and ecx,63
 cmp ecx,14
 ja .Lnextcell
 mov eax,0x397569
.Lcolorcell:
 dot 0,0,eax
.Lnextcell:
 add rdx,4
 inc edi
 cmp edi,18
 jle .Lbodypx
 inc esi
 cmp esi,18
 jle .Lbodyrow
 jmp .Lnext_swimmer
.Lworm:
 mov r14d,edi
 mov r13d,esi
 mov ebx,-14
.Lsinus:
 mov edi,[phase]
 lea eax,[rdi+rdi*2]
 imul ecx,ebx,9
 add eax,ecx
 call wave
 sar eax,6
 lea esi,[r13+rax]
 mov eax,ebx
 sar eax,1
 sub esi,eax
 lea edi,[r14+rbx]
 address
 dot 0,-1,0x418d7d
 dot 0,1,0x195c51
 dot 0,0,0x81dac2
 test bl,3
 jnz 2f
 dot 0,0,0xffed9b
2:
 inc ebx
 cmp ebx,12
 jle .Lsinus
.Lnext_swimmer:
 add r12,5
 jmp .Lfloat
.Lbeast_end:
 ret

# A few flakes of feed and a lilac precipitate. Mechanical lamp state
# varies the field; chemistry only uses the two on-screen estimates.
medium:
 mov eax,[lineage]
 xor eax,0xf310
 mov [rng],eax
 mov ebx,[food]
 test ebx,ebx
 jz .Lprecipitate
.Lfood:
 call spec_rand
 movzx edi,al
 sub edi,128
 movzx esi,ah
 mov eax,[phase]
 add eax,ebx
 call wave
 sar eax,6
 add edi,eax
 mov eax,[phase]
 shr eax,3
 add esi,eax
 movsx esi,sil
 address
 mov eax,[lineage]
 add eax,ebx
 test al,7
 jnz .Lfleck
 dot 0,-1,0x19677b
 dot -1,0,0x318484
 dot 0,0,0xb8ffff
 dot 1,0,0x499ca1
 dot 0,1,0x276266
 jmp .Lfeed_more
.Lfleck:
 dot 0,0,0x1d777a
.Lfeed_more:
 dec ebx
 jnz .Lfood
.Lprecipitate:
 mov ebx,[venom]
 sub ebx,35
 jle .Lglare
.Lcrystals:
 call spec_rand
 movsx edi,al
 movzx esi,ah
 mov eax,[phase]
 shr eax,2
 sub esi,eax
 movsx esi,sil
 address
 test bl,3
 jnz 1f
 mov eax,0x271037
 mov ecx,9
 call halo
 dot 0,-1,0x714a8f
 dot 1,0,0xc589e3
 dot 0,1,0x69399c
1:
 dot 0,0,0x884d9a
 dec ebx
 jnz .Lcrystals
.Lglare:
 ret

# Reflections of the two bench lamps in the curved cover glass. Break
# the highlights into short streaks and small, flaring double images.
refraction:
 mov edi,-66
 mov esi,-102
 address
 mov eax,0x295a88
 mov ecx,19
 call halo
 mov edi,68
 mov esi,102
 address
 mov eax,0x0a4238
 mov ecx,17
 call halo
 mov ebx,-17
.Lstrike:
 mov eax,ebx
 imul eax,eax
 sar eax,5
 lea edi,[rbx-67]
 mov esi,ebx
 neg esi
 imul esi,esi,5
 sar esi,3
 lea esi,[rsi+rax-103]
 address
 mov eax,ebx
 neg eax
 cmovs eax,ebx
 cmp eax,13
 ja .Lsplash
 dot 0,0,0x78d3e8
 dot 0,-1,0x327591
 cmp eax,8
 ja .Lother
 dot 0,0,0xcffaff
 dot 0,1,0x84e6ec
 cmp eax,5
 ja .Lother
 dot 0,-1,0xe0fbff
 dot 0,0,0xffffff
 dot 0,1,0xffffff
 dot 0,2,0x81d0ec
 dot 0,5,0x558b8c
 jmp .Lother
.Lsplash:
 test bl,2
 jnz .Lother
 dot 0,0,0x66beca
.Lother:
 neg edi
 neg esi
 address
 dot 0,0,0x58bebe
 cmp eax,11
 ja .Lshine
 dot 0,1,0x7bdfdb
 cmp eax,3
 ja .Lshine
 dot 0,0,0xddfff4
 dot 0,-1,0xb5ffe7
.Lshine:
 inc ebx
 cmp ebx,17
 jle .Lstrike
 ret

# A sprinkle of dry seed husks recirculates when the crown sheds.
.section .rodata
husks:
.byte 28,74,27
.byte 23,-83,115
.byte 17,65,171
.byte 12,-47,223
.byte  6,30,64
.byte  0,-21,143
.byte -1
huskmap:
.long 0,0x524333,0x79703a,0x959552,0xbaa948,0xfbda6a
huskA:
.ascii "42.........\0"
.ascii "3421.......\0"
.ascii ".352211....\0"
.ascii ".335432211.\0"
.ascii "..123554444\0"
.ascii "....22333..\0"
.byte 0
huskB:
.ascii "........4\0"
.ascii "......333\0"
.ascii "....3352.\0"
.ascii "..233541.\0"
.ascii ".334431..\0"
.ascii "55532....\0"
.byte 0
.text
fall:
 lea r12,[husks]
.Lhusk:
 movsx eax,byte ptr [r12]
 cmp [plant],eax
 jg .Lhuskend
 movzx esi,byte ptr [r12+2]
 mov eax,[phase]
 shr eax,2
 add esi,eax
 movsx esi,sil
 mov eax,[phase]
 shr eax,1
 add eax,esi
 call wave
 sar eax,5
 movsx edi,byte ptr [r12+1]
 add edi,eax
 address
 lea rdi,[huskmap]
 lea rsi,[huskA]
 test eax,eax
 jg 1f
 lea rsi,[huskB]
1:
 call stamp
 add r12,3
 jmp .Lhusk
.Lhuskend:
 ret
