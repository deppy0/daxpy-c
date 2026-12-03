section .text
global asmdaxpy
asmdaxpy:
    movsxd rcx,ecx
    mov r10,[rsp+40]
    xor rax,rax
.loop:
    cmp rax,rcx
    jge .ok
    movsd xmm0,[r8+rax*8]
    mulsd xmm0,xmm1
    addsd xmm0,[r9+rax*8]
    movsd [r10+rax*8],xmm0
    inc rax
    jmp .loop
.ok:
    ret