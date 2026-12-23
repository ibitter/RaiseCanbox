;------------------------------------------------------------------------------
; STARTUP.A51:  STC8H1K17 启动代码 (Keil C51)
;
; 功能：
;   - 清零 IDATA (内部RAM 0x00~0xFF)
;   - 清零 XDATA (扩展RAM 0x0000~0x03FF, STC8H1K17 共1024B)
;   - 重定位堆栈指针到 IDATA 顶部
;   - 跳转到 main()
;------------------------------------------------------------------------------

$NOMOD51

;------------------------------------------------------------------------------
; 标准8051寄存器地址
;------------------------------------------------------------------------------
IP      DATA    0B8H
IE      DATA    0A8H
TMOD    DATA    089H
TCON    DATA    088H
AUXR    DATA    08EH
PCON    DATA    087H
SP      DATA    081H
DPH     DATA    083H
DPL     DATA    082H

;------------------------------------------------------------------------------
; 用户定义
;------------------------------------------------------------------------------
; <使用内部RAM最大值256B，堆栈放在IDATA>
IDATALEN     EQU     80H         ; IDATA 清零长度 (128B, 0x00~0x7F)
                             ; 0x80~0xFF 保留给堆栈/寄存器

XDATALEN     EQU     0400H       ; XDATA 清零长度 (1024B = 0x0000~0x03FF)
XDATASTART   EQU     0           ; XDATA 起始地址

;------------------------------------------------------------------------------
; 复位向量
;------------------------------------------------------------------------------
            CSEG    AT 0
            LJMP    STARTUP

;------------------------------------------------------------------------------
; 启动代码入口
;------------------------------------------------------------------------------
?C_STARTUP  SEGMENT  CODE
            RSEG    ?C_STARTUP

STARTUP:

; 关闭所有中断
            MOV     IE, #00H

; ---- 清零 IDATA ----
IF IDATALEN > 0
            MOV     R0, #IDATALEN - 1
            CLR     A
IDATALOOP:
            MOV     @R0, A
            DJNZ    R0, IDATALOOP
ENDIF

; ---- 清零 XDATA ----
IF XDATALEN > 0
            MOV     DPTR, #XDATASTART
            MOV     R7, #LOW (XDATALEN)
            MOV     R6, #HIGH (XDATALEN)
            CLR     A
XDATALOOP:
            MOVX    @DPTR, A
            INC     DPTR
            DJNZ    R7, XDATALOOP
            DJNZ    R6, XDATALOOP
ENDIF

; ---- 设置堆栈指针到 IDATA 顶部 ----
            MOV     SP, #0DFH      ; SP = 0xDF, 堆栈区间 0xE0~0xFF (32B)
                                   ; 0x80~0xDF 留给寄存器分组和变量

; ---- 使能扩展RAM访问 (AUXR bit1 = 0, 默认) ----
            MOV     AUXR, #00H

; ---- 跳转到 main() ----
            LJMP    ?C_STARTUP     ; Keil 自动生成调用 main 的代码

            END
