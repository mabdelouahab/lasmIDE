.data
	folding_tmp___xml_tag 	db 	256	dup(0)
.code
hghgjh
	;	For C and C++
	.proc SlashAsterisk ,   _str:qword  
	.shadow
		mov rax,_str
		.if byte ptr [rax] == "/" && byte ptr [rax+1] == "*"  
			add rax,2
			@@:
				.if  byte ptr [rax] == 0ah || byte ptr [rax] == 0dh || byte ptr [rax] == 0 
					xor rax , rax
					ret
				.endif
				.if byte ptr [rax] == "*" && byte ptr [rax+1] == "/"  
					add rax,2
					ret
				.endif
				inc rax
				jmp @B
		.endif	
		ret
	.endp
	.proc SingleQuote ,   _str:qword 
	.shadow 
		mov rax,_str
		.if byte ptr [rax] == "'"  
			inc rax
			@@:
				.if  byte ptr [rax] == 0ah || byte ptr [rax] == 0dh || byte ptr [rax] == 0 
					xor rax , rax
					ret
				.endif
				.if byte ptr [rax] == "'"  
					inc rax
					ret
				.endif
				inc rax
				jmp @B
		.endif
	.endp
	.proc DoubleQuote ,   _str:qword  
	.shadow
		mov rax,_str
		.if byte ptr [rax] == '"'  
			inc rax
			@@:
				.if  byte ptr [rax] == 0ah || byte ptr [rax] == 0dh || byte ptr [rax] == 0 
					xor rax , rax
					ret
				.endif
				.if byte ptr [rax] == '"'  
					inc rax
					ret
				.endif
				inc rax
				jmp @B
		.endif
	.endp
	;	Scans one line and counts the braces that are NOT matched inside that line
	;	(strings, '...' and comments are skipped).
	;	returns: low 32 bits = unmatched "{"   high 32 bits = unmatched "}"
	.proc folding_Curly_Scan ,  _str:qword
		local nopen:dword
		local nclose:dword
	.shadow
		mov nopen,0
		mov nclose,0
		mov rax,_str
	folding_Curly_Scan_Loop:
		.if byte ptr [rax] == 0ah || byte ptr [rax] == 0dh || byte ptr [rax] == 0
			jmp folding_Curly_Scan_Done
		.endif
		.if byte ptr [rax] == "/" && byte ptr [rax+1] == "/"
			jmp folding_Curly_Scan_Done
		.endif
		.if byte ptr [rax] == "/" && byte ptr [rax+1] == "*"
			.if rv(SlashAsterisk,rax)==0
				jmp folding_Curly_Scan_Done
			.endif
			jmp folding_Curly_Scan_Loop
		.endif
		.if byte ptr [rax] == '"'
			.if rv(DoubleQuote,rax)==0
				jmp folding_Curly_Scan_Done
			.endif
			jmp folding_Curly_Scan_Loop
		.endif
		.if byte ptr [rax] == "'"
			.if rv(SingleQuote,rax)==0
				jmp folding_Curly_Scan_Done
			.endif
			jmp folding_Curly_Scan_Loop
		.endif
		.if byte ptr [rax] == "{"
			inc nopen
		.elseif byte ptr [rax] == "}"
			.if nopen == 0
				inc nclose
			.else
				dec nopen
			.endif
		.endif
		inc rax
		jmp folding_Curly_Scan_Loop
	folding_Curly_Scan_Done:
		mov eax,nclose
		shl rax,32
		mov ecx,nopen
		or rax,rcx
		ret
	.endp
	;	TRUE if the line opens a block that stays open ("{" without its "}")
	.proc folding_Left_Curly_Bracket_Exist ,  _str:qword 
	.shadow
		invoke folding_Curly_Scan,_str
		.if eax != 0
			mov rax,TRUE
		.else
			xor eax,eax
		.endif
		ret
	.endp
	;	TRUE if the line closes a block opened on a previous line ("}" without its "{")
	.proc folding_Right_Curly_Bracket_Exist,  _str:qword  
	.shadow
		invoke folding_Curly_Scan,_str
		shr rax,32
		.if eax != 0
			mov rax,TRUE
		.else
			xor eax,eax
		.endif
		ret
	.endp
	.proc folding_xml_Get_Start_Tag ,  _str:qword 
	.shadow
		mov rax,_str
		lea rsi,	folding_tmp___xml_tag
		mov byte ptr [rsi],0
		.if  byte ptr [rax] == 0ah || byte ptr [rax] == 0dh || byte ptr [rax] == 0 
			xor rax,rax
		.else
	  	@@:
			.if  byte ptr [rax] == 0ah || byte ptr [rax] == 0dh || byte ptr [rax] == 0 
				jmp folding_xml_Get_Start_Tag_ret
			.endif
			.if  byte ptr [rax] == ">" || byte ptr [rax] == "<" || byte ptr [rax] == "\"
				jmp folding_xml_Get_Start_Tag_ret
			.endif
			.if byte ptr [rax] == "-" || byte ptr [rax+1] == "+" || byte ptr [rax+2] == "="  || \
				byte ptr [rax] == "*" || byte ptr [rax+1] == "!" || byte ptr [rax+2] == "$"  || \
				byte ptr [rax] == "%" || byte ptr [rax+1] == "^" || byte ptr [rax+2] == "&"  || \
				byte ptr [rax] == "(" || byte ptr [rax+1] == ")" || byte ptr [rax+2] == "?"  || \
				byte ptr [rax] == ";" || byte ptr [rax+1] == "," ;|| byte ptr [rax+2] == "/"   
				xor rax , rax 			
				ret
			.endif
			;.if  byte ptr [rax] == "<"  
			;	.if rv(folding_xml_Comment,rax)==0
			;		jmp @B
			;	.endif
			;.endif
			mov cl ,byte ptr [rax]
			mov byte ptr [rsi],cl
			inc rsi
			inc rax
			jmp @B
		.endif
	 folding_xml_Get_Start_Tag_ret:
		mov byte ptr [rsi],0
	  	lea rax,folding_tmp___xml_tag
	.endp	
	.proc folding_xml_Get_Close_Tag ,  _str:qword  
	.shadow
		mov rax,_str
		lea rsi,	folding_tmp___xml_tag
		mov byte ptr [rsi],0
		.if  byte ptr [rax] == 0ah || byte ptr [rax] == 0dh || byte ptr [rax] == 0 
			xor rax,rax
		.else
	  	@@:
			.if  byte ptr [rax] == 0ah || byte ptr [rax] == 0dh || byte ptr [rax] == 0 
				jmp folding_xml_Get_Close_Tag_ret
			.endif
			.if  byte ptr [rax] == ">" || byte ptr [rax] == "<" || byte ptr [rax] == "\"
				jmp folding_xml_Get_Close_Tag_ret
			.endif
			.if byte ptr [rax] == "-" || byte ptr [rax+1] == "+" || byte ptr [rax+2] == "="  || \
				byte ptr [rax] == "*" || byte ptr [rax+1] == "!" || byte ptr [rax+2] == "$"  || \
				byte ptr [rax] == "%" || byte ptr [rax+1] == "^" || byte ptr [rax+2] == "&"  || \
				byte ptr [rax] == "(" || byte ptr [rax+1] == ")" || byte ptr [rax+2] == "?"  || \
				byte ptr [rax] == ";" || byte ptr [rax+1] == "," ;|| byte ptr [rax+2] == "/"   
				xor rax , rax 			
				ret
			.endif
			;.if  byte ptr [rax] == "<"  
			;	.if rv(folding_xml_Comment,rax)==0
			;		jmp @B
			;	.endif
			;.endif
			mov cl ,byte ptr [rax]
			mov byte ptr [rsi],cl
			inc rsi
			inc rax
			jmp @B
		.endif
	 folding_xml_Get_Close_Tag_ret:
		mov byte ptr [rsi],0
	  	lea rax,folding_tmp___xml_tag
	.endp	
	.proc folding_xml_Comment ,  _str:qword  ; greater
	.shadow
		mov rax,_str
		@@:
		.if  byte ptr [rax] == "<" && byte ptr [rax+1] == 021H  && byte ptr [rax+2] == "-" && byte ptr [rax+3] == "-"  ; <!--
			add rax , 4
			@@:
				.if  byte ptr [rax] == 0ah || byte ptr [rax] == 0dh || byte ptr [rax] == 0 
					xor rax , rax
					ret
				.endif
				.if  byte ptr [rax] == "-" && byte ptr [rax+1] == "-" && byte ptr [rax+2] == ">"  ; <!--
					add rax , 3			
					ret
				.endif
				inc rax
				jmp @B
		.endif
	.endp	
	.proc folding_xml_Tag 	,  _str:qword  
	.shadow
		mov rax,_str
		@@:
			.if  byte ptr [rax] == 09h || byte ptr [rax] == " "  
				inc	rax
				jmp @B
			.endif
			.if  byte ptr [rax] == "<"  
				.if rv(folding_xml_Comment,rax)==0
					jmp @B
				.endif
				.if rv(folding_xml_Get_Start_Tag,rax)==0
					ret
				.endif
			.endif
			xor rax,rax
			ret
	.endp