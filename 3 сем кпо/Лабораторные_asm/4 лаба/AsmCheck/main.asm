.586
.model flat, stdcall
.stack 4096

includelib kernel32.lib

ExitProcess PROTO, dwExitCode:DWORD

.data

include ..\Lab_04\generated_data.asm

.code

start PROC

    mov al, restored_bool
    cmp al, 0
    jne error

    mov ax, restored_number
    cmp ax, 123
    jne error

    invoke ExitProcess, 0

error:
    invoke ExitProcess, 1

start ENDP

END start