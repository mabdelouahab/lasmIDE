
_SETTING_FileName	EQU	"SETTING.CNFG"
Save__8		MACRO val
	fwrite(addr val, 1, 1, _f)
ENDM
Save__16	MACRO val
	fwrite(addr val, 2, 1, _f)
ENDM
Save__32	MACRO val

	fwrite(addr val, 4, 1, _f)
ENDM
Save__64	MACRO val
	fwrite(addr val, 8, 1, _f)
ENDM
Save__Str	MACRO val

	strlen(val)
	.if eax
		fwrite(val, 1, rax, _f);
	.endif
	fwrite(addr _NullStr, 1, 1, _f);	0
	
ENDM


Load__8		MACRO val
	fread(addr val, 1, 1, _f)
ENDM
Load__16	MACRO val
	fread(addr val, 2, 1, _f)
ENDM
Load__32	MACRO val
	fread(addr val, 4, 1, _f)
ENDM
Load__64	MACRO val
	fread(addr val, 8, 1, _f)
ENDM
Load__Str	MACRO val
	LEA RAX,LBuff
	MOV indxBuff,RAX
	MOV i,0
	.WHILE (i < LBuff__Len - 1)
		fgetc(_f)
		.IF (al == 0 || al == -1);EOF
			MOV RSI,indxBuff
			MOV BYTE PTR [RSI],0
			.BREAK
		.ENDIF
		MOV RSI,indxBuff
		MOV BYTE PTR [RSI],AL
		INC indxBuff
		INC i
	.ENDW
	.IF i
		strdup(addr LBuff)
		MOV val,RAX
	.ELSE
		LEA RAX,_NullStr
		MOV val,RAX
	.ENDIF
ENDM
_SETTING___8	EQU	0	
_SETTING___16	EQU	1
_SETTING___32	EQU	2
_SETTING___64	EQU	3
_SETTING___Str	EQU	5

_SETTING__SAVE MACRO
	IFNDEF _SETTING__Count
		_SETTING__Count = 0
	ENDIF
	m=0
	repeat _SETTING__Count
		m=m+1
		%  @CatStr(<_SETTING__Save_>,%m) 
	endm	
ENDM

_SETTING__LOAD MACRO
	IFNDEF _SETTING__Count
		_SETTING__Count = 0
	ENDIF
	m=0
	repeat _SETTING__Count
		m=m+1
		%  @CatStr(<_SETTING__Load_>,%m) 
	endm	

ENDM

_SETTING__PRINT MACRO
	IFNDEF _SETTING__Count
		_SETTING__Count = 0
	ENDIF
	m=0
	repeat _SETTING__Count
		m=m+1
	 	invoke printf, "\n" 
	% 	invoke printf, @CatStr(<_SETTING__Print_>,%m) 
	endm	

ENDM
_SETTING__ MACRO __var,__mtypr,__keytype,__Dvalue
	local m,t,dv__
	local n
		IFNDEF _SETTING__Count
			_SETTING__Count = 0
		ENDIF
		_SETTING__Count=_SETTING__Count+1
		m=_SETTING__Count

	.DATA
		IF __keytype EQ _SETTING___Str
		.CONST
		%	IFNB <__Dvalue>
				dv__ 	db	__Dvalue,0
			ELSE
				dv__ 	db	0			
			ENDIF
		.DATA
		%	&__var	QWORD	dv__
		ELSE
		%			&__var	&__mtypr	&__Dvalue
		ENDIF
		
		IF __keytype 		EQ _SETTING___8		
		%	@CatStr(<_SETTING__Save_>,%m) TEXTEQU	<Save__8 &__var>
		%	@CatStr(<_SETTING__Load_>,%m) TEXTEQU	<Load__8 &__var>
		%	@CatStr(<_SETTING__Print_>,%m) TEXTEQU	<!" &__var=!%d!",&__var>
		ELSEIF __keytype 	EQ _SETTING___16	 
		%	@CatStr(<_SETTING__Save_>,%m) TEXTEQU	<Save__16 &__var>
		%	@CatStr(<_SETTING__Load_>,%m) TEXTEQU	<Load__16 &__var>
		%	@CatStr(<_SETTING__Print_>,%m) TEXTEQU	<!" &__var=!%d!",&__var>
		ELSEIF __keytype 	EQ _SETTING___32	 
		%	@CatStr(<_SETTING__Save_>,%m) TEXTEQU	<Save__32 &__var>
		%	@CatStr(<_SETTING__Load_>,%m) TEXTEQU	<Load__32 &__var>
		%	@CatStr(<_SETTING__Print_>,%m) TEXTEQU	<!" &__var=!%d!",&__var>
		ELSEIF __keytype 	EQ _SETTING___64	 
		%	@CatStr(<_SETTING__Save_>,%m) TEXTEQU	<Save__64 &__var>
		%	@CatStr(<_SETTING__Load_>,%m) TEXTEQU	<Load__64 &__var>
		%	@CatStr(<_SETTING__Print_>,%m) TEXTEQU	<!" &__var=!%llu!",&__var>
		ELSEIF __keytype 	EQ _SETTING___Str	
		%	@CatStr(<_SETTING__Save_>,%m) TEXTEQU	<Save__Str &__var>
		%	@CatStr(<_SETTING__Load_>,%m) TEXTEQU	<Load__Str &__var>
		%	@CatStr(<_SETTING__Print_>,%m) TEXTEQU	<!" &__var=!%s!",&__var>
		ENDIF
ENDM
;_SETTING___8,_SETTING___16,_SETTING___32,_SETTING___64,_SETTING___Str

	;	_SETTING__		Settings_VTE_BG_red			,REAL8		,0.0	,_SETTING___64

    ;  ICON     -------------------------------------------------------------------------------
	_SETTING__		Settings_Icon_Width			,DWORD	,_SETTING___32	,18		
	_SETTING__		Settings_Icon_Height		,DWORD	,_SETTING___32	,18	
	_SETTING__		Settings_Icons_ASM			,QWORD	,_SETTING___Str	
	_SETTING__		Settings_Icons_INC			,QWORD	,_SETTING___Str	
	_SETTING__		Settings_Icons_C			,QWORD	,_SETTING___Str	
	_SETTING__		Settings_Icons_H			,QWORD	,_SETTING___Str	
	_SETTING__		Settings_Icons_XML			,QWORD	,_SETTING___Str	
	_SETTING__		Settings_Icons_WIDG		,QWORD	,_SETTING___Str	
	_SETTING__		Settings_Icons_TXT			,QWORD	,_SETTING___Str	
	_SETTING__		Settings_Icons_RC			,QWORD	,_SETTING___Str	
	_SETTING__		Settings_Icons_ANY			,QWORD	,_SETTING___Str		 
	_SETTING__		Settings_Icons_FLDRO		,QWORD	,_SETTING___Str		 
	_SETTING__		Settings_Icons_FLDRC		,QWORD	,_SETTING___Str		 
	_SETTING__		Settings_Icons_PRJ			,QWORD	,_SETTING___Str		 
    ; VTE     -------------------------------------------------------------------------------
	_SETTING__		Settings_VTE_BG_red			,REAL8	,_SETTING___64	,0.0	 
	_SETTING__		Settings_VTE_BG_green		,REAL8	,_SETTING___64	,0.0		 
	_SETTING__		Settings_VTE_BG_blue		,REAL8	,_SETTING___64	,0.0		 
	_SETTING__		Settings_VTE_BG_alpha		,REAL8	,_SETTING___64	,1.0		 

	_SETTING__		Settings_VTE_cursor_red		,REAL8	,_SETTING___64	,0.0		 
	_SETTING__		Settings_VTE_cursor_green	,REAL8	,_SETTING___64	,0.0		 
	_SETTING__		Settings_VTE_cursor_blue	,REAL8	,_SETTING___64	,0.0		 
	_SETTING__		Settings_VTE_cursor_alpha	,REAL8	,_SETTING___64	,1.0		 

	_SETTING__		Settings_VTE_cursor_blnkMode,DWORD	,_SETTING___32	,2			 
	_SETTING__		Settings_VTE_cursor_shape	,DWORD	,_SETTING___32	,1			 
    ;  SOURCEVIEW     -------------------------------------------------------------------------------
	_SETTING__		Settings_SV_show_line_numbers,DWORD	,_SETTING___32	,-1		 
	_SETTING__		Settings_SV_show_line_marks	,DWORD	,_SETTING___32	,-1		 
	_SETTING__		Settings_SV_auto_indent		,DWORD	,_SETTING___32	,-1		 
	_SETTING__		Settings_SV_tab_width		,DWORD	,_SETTING___32	,4		 
    ;PROJECT    -------------------------------------------------------------------------------
	_SETTING__		Settings_Load_Last_Project	,DWORD	,_SETTING___32	,-1		 

  	.proc _Save_Setting
		local _f:QWORD
		invoke fopen,_SETTING_FileName,"w"
		mov _f,rax
		.if _f==0
			printf("Fail to Save setting\n");
			mov rax,-1
			ret
		.endif

		_SETTING__SAVE
		fclose(_f)
		xor rax,rax
		ret
	.endp
	LBuff__Len = 2048
	.proc _Load_Setting
		local _f:QWORD
		LOCAL LBuff[LBuff__Len]:BYTE
		LOCAL indxBuff:qword
		local i
		mov _f,0
		invoke fopen,_SETTING_FileName,"rb"
		mov _f,rax

		.if _f==0
			printf("Fail to load setting\n");
			invoke _Save_Setting
			mov rax,-1
			ret
		.endif
		_SETTING__LOAD
		fclose(_f)
		;_SETTING__PRINT
		xor rax,rax
		ret
	.endp



;++++++++++++++++++++++++++++++
 