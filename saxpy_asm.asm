; BEMBO, Natalie Marielle G. 
; LBYARCH S30G
; SAXPY (A*X + Y) Kernel

.code
saxpy_asm PROC
    test ecx, ecx                        ; Guard against n <= 0
    jle done

    mov r10, [rsp + 40]                  ; Load 5th argument (float* Z)
    mov edx, ecx                         ; Zero-extend 32-bit n into 64-bit RDX
    xor rax, rax                         ; i = 0 (64-bit index)

loop_start:
    movss xmm0, dword ptr [r8 + rax*4]   ; xmm0 = X[i]
    mulss xmm0, xmm1                     ; xmm0 = A * X[i]
    addss xmm0, dword ptr [r9 + rax*4]   ; xmm0 = A * X[i] + Y[i]
    movss dword ptr [r10 + rax*4], xmm0  ; Z[i] = xmm0

    inc rax                              ; i++
    cmp rax, rdx                         ; Check if i < n
    jl loop_start

done:
    ret
saxpy_asm ENDP
END