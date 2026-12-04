.586
.model flat, stdcall
option casemap:none

STD_OUTPUT_HANDLE equ -11
MB_OK             equ 0

GetStdHandle PROTO :DWORD
WriteConsoleA PROTO :DWORD, :DWORD, :DWORD, :DWORD, :DWORD
MessageBoxA   PROTO :DWORD, :DWORD, :DWORD, :DWORD
ExitProcess   PROTO :DWORD

includelib kernel32.lib
includelib user32.lib

.data

myBytes   BYTE  10h, 20h, 30h, 40h
myWords   WORD  8Ah, 3Bh, 44h, 5Fh, 99h
myDoubles DWORD 1, 2, 3, 4, 5, 6
myPointer DWORD OFFSET myDoubles


myArray DWORD 5, -2, 0, 7, 3, 1, 4


consoleText BYTE "ASM03, variant 10", 13, 10
            BYTE "Array: 5, -2, 0, 7, 3, 1, 4", 13, 10
            BYTE "Sum = 18; zero element found; EBX = 0.", 13, 10, 0

messageText BYTE "The array contains a zero element.", 0

windowTitle BYTE "Мархель Дарья Сергеевна, 2 курс, группа 6", 0

.data?
hConsole     DWORD ?
charsWritten DWORD ?

.code
start:
    mov EBX, myPointer
    mov EAX, [EBX + 8]
    mov EDX, [EBX]

    mov ESI, OFFSET myArray
    mov ECX, 7
    xor EAX, EAX
    mov EBX, 1

array_loop:
    mov EDX, [ESI]
    add EAX, EDX

    cmp EDX, 0
    jne next_element
    mov EBX, 0

next_element:
    add ESI, TYPE myArray
    loop array_loop

    invoke GetStdHandle, STD_OUTPUT_HANDLE
    mov hConsole, EAX

    invoke WriteConsoleA, hConsole, ADDR consoleText, SIZEOF consoleText - 1, ADDR charsWritten, 0

    invoke MessageBoxA, 0, ADDR messageText, ADDR windowTitle, MB_OK

    invoke ExitProcess, 0
END start
