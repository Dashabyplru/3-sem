.586
.model flat, stdcall
option casemap:none

includelib kernel32.lib

GetStdHandle PROTO :DWORD
WriteConsoleW PROTO :DWORD, :DWORD, :DWORD, :DWORD, :DWORD
ExitProcess PROTO :DWORD

.data

outBuffer WORD 0420h, 0435h, 0437h, 0443h, 043Bh, 044Ch, 0442h, 0430h, 0442h, 0020h, 0441h, 043Bh, 043Eh, 0436h, 0435h, 043Dh, 0438h, 044Fh, 0020h, 003Dh, 0020h, 0030h, 000Dh, 000Ah

written DWORD 0
resultValue DWORD 0

.code

start PROC

    mov eax, 2
    mov ebx, 3

    add eax, ebx

    mov resultValue, eax

    mov ecx, eax
    add ecx, 30h

    mov WORD PTR [outBuffer + 42], cx

    invoke GetStdHandle, -11

    invoke WriteConsoleW, eax, ADDR outBuffer, 24, ADDR written, 0

    invoke ExitProcess, 0

start ENDP

END start
