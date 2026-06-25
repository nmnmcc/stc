;《单片机原理及应用-基于Proteus和Keil C》P57页例题3.19
	ORG 	0000H
	MOV 	A,#0FEH ;下行初值
	MOV 	P1,A
	MOV	R2,#7
DOWN:	RL	A	;下行方向
	ACALL 	DEL50
	MOV 	P1,A
	DJNZ 	R2,DOWN
	MOV 	R2,#7
UP:	RR 	A	;上行方向
	ACALL 	DEL50	
	MOV 	P1,A
	DJNZ 	R2,UP
	MOV	R2,#7
	SJMP 	DOWN

DEL50: 	MOV 	R7,#200;延时50ms	
DEL1:	MOV 	R6,#250;(原来为125，延时50ms，为使仿真效果明显，修改为250)
	DJNZ 	R6,$
	DJNZ 	R7,DEL1
	RET
	END