ORG 0000H
AJMP MAIN
ORG 0050H
MAIN:
MOV P0,#0FFH ;端口初始化
MOV P2,#0FFH
LOOP:
MOV P0,#00H ;LED 显示
MOV P2,#00H
ACALL DELAY ;延时300ms
MOV P0,#0FFH ;关闭LED 显示
MOV P2,#0FFH
ACALL DELAY ;延时300ms
AJMP LOOP
;------------------------------------------------
; 延时子程序
; 延时300ms (11.0592MHz)
;------------------------------------------------
DELAY:
MOV R5,#10	;原来是3，为使仿真效果明显，改为10延长时间大概3倍
DEL1:
MOV R6,#200
DEL2:
MOV R7,#230
DEL3:
DJNZ R7,DEL3 ;第一层循环
DJNZ R6,DEL2 ;第二层循环
DJNZ R5,DEL1 ;第三层循环
RET
END ;结束