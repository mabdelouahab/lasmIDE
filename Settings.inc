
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
    	Helpers_Setting_var macro __var,__mtypr,__Dvalue,__keytype,__key,NList:vararg
	    	local m,t
	   	local n
	   	
	   	    IFNDEF Helpers_Setting_NVAR
		    	Helpers_Setting_NVAR = 0
		    ENDIF

		    Helpers_Setting_NVAR=Helpers_Setting_NVAR+1
		    m=Helpers_Setting_NVAR
		    IFB <NList>
			.DATA
		;	% t TEXTEQU<@SubStr(__var,1)>

;	%			&__var	&__mtypr	&__Dvalue
			.CODE
			%	@CatStr(<shhg>,%m) TEXTEQU	<invoke g_key_file_get_&__keytype,settingKEY, &__key,!"&__var!",addr _err>
			%	@CatStr(<shhs>,%m) TEXTEQU	<invoke g_key_file_set_&__keytype,settingKEY, &__key,!"&__var!",&__var>
				;@CatStr(<shhg>,%m) TEXTEQU	< g_key_file_get_&__keytype,settingKEY, __key,!"&__var!",0>
				;@CatStr(<shhs>,%m) TEXTEQU	< g_key_file_set_&__keytype,settingKEY, __key,!"&__var!",__var>
		    ELSE
			%	@CatStr(<shhg>,%m) TEXTEQU	<invoke g_key_file_get_&__keytype,settingKEY, &__key,!"&__var!",addr NList,addr _err>
			%	@CatStr(<shhs>,%m) TEXTEQU	<invoke g_key_file_set_&__keytype,settingKEY, &__key,!"&__var!",&__var,NList>
				;@CatStr(<shhg>,%m) TEXTEQU	< g_key_file_get_&__keytype,settingKEY, __key,!"&__var!",addr NList,0>
				;@CatStr(<shhs>,%m) TEXTEQU	< g_key_file_set_&__keytype,settingKEY, __key,!"&__var!",__var,NList>
		    ENDIF 
			n equ type(__mtypr)
			IF 		n eq 1
			%	@CatStr(<shhm>,%m) TEXTEQU	<MOV &__var,AL>
			ELSEIF 	n eq 2
			%	@CatStr(<shhm>,%m) TEXTEQU	<MOV &__var,AX>
			ELSEIF 	n eq 4
			%	@CatStr(<shhm>,%m) TEXTEQU	<MOV &__var,EAX>
			ELSE
			%	@CatStr(<shhm>,%m) TEXTEQU	<MOV &__var,RAX>
			ENDIF
			%	@CatStr(<shhP>,%m) TEXTEQU	<__key>
			%	@CatStr(<shhQ>,%m) TEXTEQU	<!" _ &__var!">
		;	%	@CatStr(<shhN>,%m) TEXTEQU	<!" &__key,&__var !%llu">
			;***************************************************************************
			 ;   fprintf(_f, "username=%s\n", settings->username);
			 %	@CatStr(<___Setting_Save_>,%m) TEXTEQU	<invoke fprintf,!"&__var&=!",&__var>

			;***************************************************************************
    	endm
    	Helpers_Setting_var_Get macro 
    	
	    IFNDEF Helpers_Setting_NVAR
	    	Helpers_Setting_NVAR = 0
	    ENDIF
	    m=0
			repeat Helpers_Setting_NVAR
				m=m+1
				%  @CatStr(<shhg>,%m) 
				%  @CatStr(<shhm>,%m)
			.if rax==0
				invoke printf,"Error loading Setting{",r12
				invoke printf,@CatStr(<shhP>,%m)
				invoke printf,@CatStr(<shhQ>,%m)
				lea r12,_err
				mov r12,[r12]
				mov r12,QWORD PTR [r12+8]
				invoke printf,"}{%s}",r12
				ret
			.endif

			endm	
    	endm
    	Helpers_Setting_var_Set macro 
			IFNDEF Helpers_Setting_NVAR
				Helpers_Setting_NVAR = 0
			ENDIF
			m=0
			repeat Helpers_Setting_NVAR
				m=m+1
				%  @CatStr(%@CatStr(<shhs>,%m)) 
			endm
    	endm

	 SETTING_FileName	EQU	"CONFIG.INI"

	.DATA
	
 
	
	.CODE
 


	.data
		Settings_FilesTypeListe						gpointer	0
		Settings_NFilesTypeListe					qword		0
 
		Settings_Folding_First_Word_Liste			gpointer	0
		Settings_Folding_EndOf_First_Word_Liste		gpointer	0
		Settings_NFolding_First_Word_Liste			qword		0

		Settings_Folding_Second_Word_Liste			gpointer	0
		Settings_Folding_EndOf_Second_Word_Liste	gpointer	0
		Settings_NFolding_Second_Word_Liste			qword		0
 
		Settings_Folding_First_Word_End_Liste		gpointer	0
		Settings_NFolding_First_Word_End_Liste		qword		0

		Settings_Folding_Second_Word_End_Liste		gpointer	0
		Settings_NFolding_Second_Word_End_Liste		qword		0
 

		TFile_Type_ST__Name				gpointer	0
		TFile_Type_ST_ProgrammingLanguage	gpointer	0
		TFile_Type_ST_StyleScheme			gpointer	0
		TFile_Type_ST_Icon					gpointer	0
        TFile_Type_ST_Extention				gpointer	0
	.code
	


	
	.proc Settings_Get_Files_Type, ftypeName:gpointer
		local settingKEY	:gpointer
		local FullPName	:gpointer
    .shadow
			mov settingKEY     ,rv( g_key_file_new)      
			IFNB <firstworkingdir>
				mov FullPName,rv(g_build_filename,firstworkingdir,SETTING_FileName,0)
				invoke g_key_file_load_from_file,settingKEY,FullPName, 0,0   
				invoke g_free,FullPName
			ELSE
				invoke g_key_file_load_from_file,settingKEY,SETTING_FileName, 0,0   
			ENDIF
			mov TFile_Type_ST__Name				,rv(g_key_file_get_string,settingKEY,ftypeName,"_Name",0)
			mov TFile_Type_ST_ProgrammingLanguage	,rv(g_key_file_get_string,settingKEY,ftypeName,"ProgrammingLanguage",0)
			mov TFile_Type_ST_StyleScheme			,rv(g_key_file_get_string,settingKEY,ftypeName,"StyleScheme",0)
			mov TFile_Type_ST_Icon					,rv(g_key_file_get_string,settingKEY,ftypeName,"Icon",0)
			mov TFile_Type_ST_Extention				,rv(g_key_file_get_string,settingKEY,ftypeName,"Extention",0)
			invoke g_key_file_free,settingKEY
		ret
	.endp
	.proc Settings_Append_Files_Type,__Name:gpointer,_ProgrammingLanguage:gpointer,_StyleScheme:gpointer,_Icon:gpointer,_Extention:gpointer
		local settingKEY	:gpointer
		local FullPName	:gpointer
	.shadow
			mov settingKEY     ,rv( g_key_file_new)      
			IFNB <firstworkingdir>
				mov FullPName,rv(g_build_filename,firstworkingdir,SETTING_FileName,0)
				invoke g_key_file_load_from_file,settingKEY,FullPName, 0,0   
				invoke g_free,FullPName
			ELSE
				invoke g_key_file_load_from_file,settingKEY,SETTING_FileName, 0,0   
			ENDIF
			g_key_file_set_string(	settingKEY	,__Name	,"_Name"				,__Name	)	
			g_key_file_set_string(	settingKEY	,__Name	,"ProgrammingLanguage",_ProgrammingLanguage	)	
			g_key_file_set_string(	settingKEY	,__Name	,"StyleScheme"			,_StyleScheme	)	
			g_key_file_set_string(	settingKEY	,__Name	,"Icon"					,_Icon	)	
			g_key_file_set_string(	settingKEY	,__Name	,"Extention"				,_Extention	)	
			FilesTypes_Exist_Name proto :gpointer
			.if rv(FilesTypes_Exist_Name,	__Name)==0
				mov Settings_FilesTypeListe,rv(List_Append,Settings_FilesTypeListe,__Name,addr Settings_NFilesTypeListe)
				invoke g_key_file_set_string_list,settingKEY,"FilesTypeListe","Settings_FilesTypeListe",Settings_FilesTypeListe,Settings_NFilesTypeListe
			.endif
 
			IFNB <firstworkingdir>
				mov FullPName,rv(g_build_filename,firstworkingdir,SETTING_FileName,0)
				invoke g_key_file_save_to_file,settingKEY,FullPName,0
				invoke g_free,FullPName
			ELSE
				invoke g_key_file_save_to_file,settingKEY,SETTING_FileName,0
			ENDIF
			invoke g_key_file_free,settingKEY
		ret
	.endp
	
	.proc Settings_Save
		local settingKEY	:gpointer     
		local FullPName	:gpointer


			mov settingKEY     ,rv( g_key_file_new)      
			IFNB <firstworkingdir>
				mov FullPName,rv(g_build_filename,firstworkingdir,SETTING_FileName,0)
				invoke g_key_file_load_from_file,settingKEY,FullPName, 0,0   
				invoke g_free,FullPName
			ELSE
				invoke g_key_file_load_from_file,settingKEY,SETTING_FileName, 0,0   
			ENDIF


	     	;mov FullPName,rv(g_build_filename,firstworkingdir,SETTING_FileName,0)
		;mov settingKEY     ,rv( g_key_file_new)    
			Helpers_Setting_var_Set

		invoke g_key_file_set_string_list,settingKEY,"FilesTypeListe","Settings_FilesTypeListe",Settings_FilesTypeListe,Settings_NFilesTypeListe
		invoke g_key_file_set_string_list,settingKEY,"Folding","Settings_Folding_EndOf_First_Word_Liste",Settings_Folding_EndOf_First_Word_Liste,Settings_NFolding_First_Word_Liste
		invoke g_key_file_set_string_list,settingKEY,"Folding","Settings_Folding_EndOf_Second_Word_Liste",Settings_Folding_EndOf_Second_Word_Liste	,Settings_NFolding_Second_Word_Liste
		invoke g_key_file_set_string_list,settingKEY,"Folding","Settings_Folding_First_Word_Liste",Settings_Folding_First_Word_Liste	,Settings_NFolding_First_Word_Liste
		invoke g_key_file_set_string_list,settingKEY,"Folding","Settings_Folding_Second_Word_Liste",Settings_Folding_Second_Word_Liste	,Settings_NFolding_Second_Word_Liste
		invoke g_key_file_set_string_list,settingKEY,"Folding","Settings_Folding_First_Word_End_Liste",Settings_Folding_First_Word_End_Liste	,Settings_NFolding_First_Word_End_Liste
		invoke g_key_file_set_string_list,settingKEY,"Folding","Settings_Folding_Second_Word_End_Liste",Settings_Folding_Second_Word_End_Liste	,Settings_NFolding_Second_Word_End_Liste
				
	    	invoke g_key_file_save_to_file,settingKEY,FullPName,0
		IFNB <firstworkingdir>
			mov FullPName,rv(g_build_filename,firstworkingdir,SETTING_FileName,0)
			invoke g_key_file_save_to_file,settingKEY,FullPName,0
			invoke g_free,FullPName
		ELSE
			invoke g_key_file_save_to_file,settingKEY,SETTING_FileName,0
		ENDIF

	    	invoke g_key_file_free,settingKEY

		ret
	.endp	
.code

