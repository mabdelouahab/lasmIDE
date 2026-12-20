
	OFile		STRUCT
		_Name				gpointer	0
		FileName			gpointer	0
		Description			gpointer	0
		ProgrammingLanguage	gpointer	0
		StyleScheme			gpointer	0
		icon				gpointer	0
        viewer				gpointer	0
		buffer				gpointer	0
		NotebookPage		gpointer	0
		Dir 				gpointer	0
		Content				gpointer	0
		Modified			gpointer	0
		Path				gpointer	0
		search_context		gpointer	0
		source_view			gpointer	0
		LangID				gpointer	0
		FoldList			gpointer	0
		Sel_Start_Off		sdword 		-1
		Sel_End_Off			sdword 		-1
		tab_width			dword		4
		allow_mixed			byte		TRUE
		tab_mode			BYTE		1
		skip_regex 			gpointer	0; GRegex*
		cont_regex			gpointer	0; GRegex*
	OFile		ENDS

	FoldRule struct
		regex       gpointer    ?   ; GRegex*
		category    gpointer    ?   ; "-ENDP" or ".ENDP"
		kind        dword       ?   ; fold_minus or fold_end
		pad         dword       ?
	FoldRule ends

	FoldList struct
		count       dword       ?
		capacity    dword       ?
	FoldList ends                  
.data
	_FoldList		dq	0
	fold_pfx_start  db "-",0
	fold_pfx_end    db ".",0
	szLF 			db 0Ah,0
	szBar 			db "|",0
.code
	.proc Build_FoldList, pText:gpointer
		local lines:qword, nLines:dword, i:dword
		local parts:qword, list:qword, rule:qword
		local rx:qword, err:qword, cnt:dword
		.shadow
		mov list,0
		mov cnt,0
		invoke g_strsplit,pText,addr szLF,0       ; 
		mov lines,rax
		test rax,rax
		jz @@exit
		invoke g_strv_length,lines
		mov nLines,eax
		test eax,eax
		jz @@free_lines

		mov eax,nLines
		imul rax,rax,sizeof FoldRule
		add rax,sizeof FoldList
		invoke g_malloc0,rax
		mov list,rax
		mov ecx,nLines
		mov [rax].FoldList.capacity,ecx

		mov i,0
	@@next:
		mov eax,i
		cmp eax,nLines
		jae @@done
		mov rcx,lines
		mov rcx,[rcx+rax*8]                       ; lines[i]
		cmp byte ptr [rcx],0                      ; تخطَّ الأسطر الفارغة
		je @@skip
		invoke g_strsplit,rcx,addr szBar,3        ;   -> 3 أجزاء كحد أقصى
		mov parts,rax
		test rax,rax
		jz @@skip
		invoke g_strv_length,parts
		cmp eax,3
		jb @@free_parts                           ; سطر ناقص: تجاهله

		; موضع القاعدة الجديدة
		mov eax,cnt
		imul rax,rax,sizeof FoldRule
		add rax,sizeof FoldList
		add rax,list
		mov rule,rax

		; GRegex (caseless = 1)
		mov rcx,parts
		mov rdx,[rcx+16]                          ; parts[2] = النمط
		mov err,0
		invoke g_regex_new,rdx,G_REGEX_CASELESS,0,addr err
		test rax,rax
		jnz @@ok
		.if err
		    invoke g_error_free,err               ; نمط خاطئ: تجاهل القاعدة
		.endif
		jmp @@free_parts
	@@ok:
		mov rdx,rule
		mov [rdx].FoldRule.regex,rax

		; الفئة وkind حسب الحرف الأول
		mov rcx,parts
		mov rcx,[rcx]                             ; parts[0]
		.if byte ptr [rcx]=="S"
		    lea r8,fold_pfx_start
		    mov dword ptr [rdx].FoldRule.kind,fold_minus
		.else
		    lea r8,fold_pfx_end
		    mov dword ptr [rdx].FoldRule.kind,fold_end
		.endif
		mov rcx,parts
		invoke g_strconcat,r8,qword ptr [rcx+8],0 ; prefix + NAME
		mov rdx,rule
		mov [rdx].FoldRule.category,rax
		inc cnt

	@@free_parts:
		invoke g_strfreev,parts
	@@skip:
		inc i
		jmp @@next

	@@done:
		mov rax,list
		mov ecx,cnt
		mov [rax].FoldList.count,ecx
	@@free_lines:
		invoke g_strfreev,lines
	@@exit:
		mov rax,list
	.endp
	.proc Free_FoldList, pList:gpointer
		local i:dword
		.shadow
		mov rax,pList
		test rax,rax
		jz @@x
		mov i,0
	@@l:
		mov rcx,pList
		mov eax,i
		cmp eax,[rcx].FoldList.count
		jae @@f
		imul rax,rax,sizeof FoldRule
		add rax,sizeof FoldList
		add rax,pList
		mov rbx,rax                   ; rbx محفوظ؛ استبدله إن كان ماكرو invoke عندك لا يحفظه
		invoke g_regex_unref,[rbx].FoldRule.regex
		invoke g_free,[rbx].FoldRule.category
		inc i
		jmp @@l
	@@f:
		invoke g_free,pList
	@@x:
	.endp
	.proc Files_Create_ASM_File,FName	:gpointer
        local FFileName	:gpointer
	.shadow
 
        mov FFileName,rv(g_strconcat,FName,str$(".asm"),0)
        invoke g_malloc0,sizeof OFile    
        mov rcx,rax  
		m2m 	[rcx].OFile._Name				,FName		
        m2m 	[rcx].OFile.FileName			,FFileName
		m2m 	[rcx].OFile.Description			,FName	 
		str2m 	[rcx].OFile.ProgrammingLanguage	,"assembly" 
		str2m 	[rcx].OFile.StyleScheme			,"assembly"	 
		str2m 	[rcx].OFile.icon				,"asmfileicon" 
		mov 	[rcx].OFile.viewer				,0	 
		mov 	[rcx].OFile.buffer				,0	 
		mov 	[rcx].OFile.NotebookPage		,0	 
		mov 	[rcx].OFile.Dir					,0	 
		mov 	[rcx].OFile.Content				,0							
		mov 	[rcx].OFile.Path				,0	
		mov 	[rcx].OFile.Sel_Start_Off		,-1							
		mov 	[rcx].OFile.Sel_End_Off			,-1		
		mov 	[rcx].OFile.FoldList			,0		
		mov rax,rcx
		ret
	.endp	;Files_Create_ASM_File ENDP
	.proc Files_Create_INC_File,FName	:gpointer
        local FFileName	:gpointer
	.shadow
 
        mov FFileName,rv(g_strconcat,FName,str$(".inc"),0)
        invoke g_malloc0,sizeof OFile      
        mov rcx,rax  
		m2m 	[rcx].OFile._Name				,FName		
        m2m 	[rcx].OFile.FileName			,FFileName
		m2m 	[rcx].OFile.Description			,FName	 
		str2m 	[rcx].OFile.ProgrammingLanguage	,"assembly" 
		str2m 	[rcx].OFile.StyleScheme			,"assembly"	 
		str2m 	[rcx].OFile.icon				,"incfileicon" 
		mov 	[rcx].OFile.viewer				,0	 
		mov 	[rcx].OFile.buffer				,0	 
		mov 	[rcx].OFile.NotebookPage		,0	 
		mov 	[rcx].OFile.Dir					,0	 
		mov 	[rcx].OFile.Content				,0							
		mov 	[rcx].OFile.Path				,0							
		mov 	[rcx].OFile.Sel_Start_Off		,-1							
		mov 	[rcx].OFile.Sel_End_Off			,-1		
		mov 	[rcx].OFile.FoldList			,0		
		mov rax,rcx

	
		ret
	.endp	;Files_Create_INC_File ENDP
	.proc Files_Create_WEDG_File,FName	:gpointer
        local FFileName	:gpointer
	.shadow         
        mov FFileName,rv(g_strconcat,FName,str$(".wedg"),0)
        invoke g_malloc0,sizeof OFile      
        mov rcx,rax  
		m2m 	[rcx].OFile._Name				,FName		
        m2m 	[rcx].OFile.FileName			,FFileName
		m2m 	[rcx].OFile.Description			,FName	 
		str2m 	[rcx].OFile.ProgrammingLanguage	,"assembly" 
		str2m 	[rcx].OFile.StyleScheme			,"assembly"	 
		str2m 	[rcx].OFile.icon				,"wedgfileicon" 
		mov 	[rcx].OFile.viewer				,0	 
		mov 	[rcx].OFile.buffer				,0	 
		mov 	[rcx].OFile.NotebookPage		,0	 
		mov 	[rcx].OFile.Dir					,0	 
		mov 	[rcx].OFile.Content				,0							
		mov 	[rcx].OFile.Path				,0							
		mov 	[rcx].OFile.Sel_Start_Off		,-1							
		mov 	[rcx].OFile.Sel_End_Off			,-1		
		mov 	[rcx].OFile.FoldList			,0		
		mov rax,rcx

	
		ret
	.endp	;Files_Create_WEDG_File ENDP
	.proc Files_Create_C_File,FName	:gpointer
        local FFileName	:gpointer
	.shadow
        
        mov FFileName,rv(g_strconcat,FName,str$(".c"),0)
        invoke g_malloc0,sizeof OFile      
        mov rcx,rax  
		m2m 	[rcx].OFile._Name				,FName		
        m2m 	[rcx].OFile.FileName			,FFileName
		m2m 	[rcx].OFile.Description			,FName	 
		str2m 	[rcx].OFile.ProgrammingLanguage	,"c" 
		str2m 	[rcx].OFile.StyleScheme			,"c"	 
		str2m 	[rcx].OFile.icon				,"cfileicon" 
		mov 	[rcx].OFile.viewer				,0	 
		mov 	[rcx].OFile.buffer				,0	 
		mov 	[rcx].OFile.NotebookPage		,0	 
		mov 	[rcx].OFile.Dir					,0	 
		mov 	[rcx].OFile.Content				,0							
		mov 	[rcx].OFile.Path				,0							
		mov 	[rcx].OFile.Sel_Start_Off		,-1							
		mov 	[rcx].OFile.Sel_End_Off			,-1		
		mov 	[rcx].OFile.FoldList			,0		
		mov rax,rcx

	
		ret
	.endp	;Files_Create_C_File ENDP
	.proc Files_Create_H_File,FName	:gpointer
        local FFileName	:gpointer
	.shadow
        
        mov FFileName,rv(g_strconcat,FName,str$(".h"),0)
        invoke g_malloc0,sizeof OFile      
        mov rcx,rax  
		m2m 	[rcx].OFile._Name				,FName		
        m2m 	[rcx].OFile.FileName			,FFileName
		m2m 	[rcx].OFile.Description			,FName	 
		str2m 	[rcx].OFile.ProgrammingLanguage	,"c" 
		str2m 	[rcx].OFile.StyleScheme			,"c"	 
		str2m 	[rcx].OFile.icon				,"hfileicon" 
		mov 	[rcx].OFile.viewer				,0	 
		mov 	[rcx].OFile.buffer				,0	 
		mov 	[rcx].OFile.NotebookPage		,0	 
		mov 	[rcx].OFile.Dir					,0	 
		mov 	[rcx].OFile.Content				,0							
		mov 	[rcx].OFile.Path				,0							
		mov 	[rcx].OFile.Sel_Start_Off		,-1							
		mov 	[rcx].OFile.Sel_End_Off			,-1		
		mov 	[rcx].OFile.FoldList			,0		
		mov rax,rcx

	
		ret
	.endp	;Files_Create_H_File ENDP
	.proc Files_Create_TXT_File,FName	:gpointer
        local FFileName	:gpointer
	.shadow
        
        mov FFileName,rv(g_strconcat,FName,str$(".txt"),0)
        invoke g_malloc0,sizeof OFile      
        mov rcx,rax  
		m2m 	[rcx].OFile._Name				,FName		
        m2m 	[rcx].OFile.FileName			,FFileName
		m2m 	[rcx].OFile.Description			,FName	 
		str2m 	[rcx].OFile.ProgrammingLanguage	,"text" 
		str2m 	[rcx].OFile.StyleScheme			,"classic"	 
		str2m 	[rcx].OFile.icon				,"txtfileicon" 
		mov 	[rcx].OFile.viewer				,0	 
		mov 	[rcx].OFile.buffer				,0	 
		mov 	[rcx].OFile.NotebookPage		,0	 
		mov 	[rcx].OFile.Dir					,0	 
		mov 	[rcx].OFile.Content				,0							
		mov 	[rcx].OFile.Path				,0							
		mov 	[rcx].OFile.Sel_Start_Off		,-1							
		mov 	[rcx].OFile.Sel_End_Off			,-1		
		mov 	[rcx].OFile.FoldList			,0		
		mov rax,rcx

	
		ret
	.endp	;Files_Create_TXT_File ENDP
	.proc Files_Create_RC_File,FName	:gpointer
        local FFileName	:gpointer
	.shadow
        
        mov FFileName,rv(g_strconcat,FName,str$(".rc"),0)
        invoke g_malloc0,sizeof OFile      
        mov rcx,rax  
		m2m 	[rcx].OFile._Name				,FName		
        m2m 	[rcx].OFile.FileName			,FFileName
		m2m 	[rcx].OFile.Description			,FName	 
		str2m 	[rcx].OFile.ProgrammingLanguage	,"rc" 
		str2m 	[rcx].OFile.StyleScheme			,"classic"	 
		str2m 	[rcx].OFile.icon				,"rcfileicon" 
		mov 	[rcx].OFile.viewer				,0	 
		mov 	[rcx].OFile.buffer				,0	 
		mov 	[rcx].OFile.NotebookPage		,0	 
		mov 	[rcx].OFile.Dir					,0	 
		mov 	[rcx].OFile.Content				,0							
		mov 	[rcx].OFile.Path				,0							
		mov 	[rcx].OFile.Sel_Start_Off		,-1							
		mov 	[rcx].OFile.Sel_End_Off			,-1		
		mov 	[rcx].OFile.FoldList			,0		
		mov rax,rcx

	
		ret
	.endp	;Files_Create_RC_File ENDP
;إنشاء ملف حسب قائمة أنواع الملفات
	.proc Files_Create_FT_File,FName	:gpointer,FTypeName		:gpointer,ExtStr	:gpointer
        local FFileName	:gpointer
        local __str_	:gpointer
	.shadow
       ; Settings_Get_Files_Type(FTypeName)
        mov FFileName,rv(g_strconcat,FName,str$("."),ExtStr,0)
        invoke g_malloc0,sizeof OFile      
        mov rcx,rax  
        mov r12,FTypeName
		m2m 	[rcx].OFile._Name				,FName		
        m2m 	[rcx].OFile.FileName			,FFileName
		m2m 	[rcx].OFile.Description			,FName	 
		m2m 	[rcx].OFile.ProgrammingLanguage	,[r12].FILE_TYPESt.ProgrammingLanguage
		m2m 	[rcx].OFile.StyleScheme			,[r12].FILE_TYPESt.StyleScheme	 
		m2m 	[rcx].OFile.icon				,[r12].FILE_TYPESt.icon 
		mov 	[rcx].OFile.viewer				,0	 
		mov 	[rcx].OFile.buffer				,0	 
		mov 	[rcx].OFile.NotebookPage		,0	 
		mov 	[rcx].OFile.Dir					,0	 
		mov 	[rcx].OFile.Content				,0							
		mov 	[rcx].OFile.Path				,0							
		mov 	[rcx].OFile.Sel_Start_Off		,-1							
		mov 	[rcx].OFile.Sel_End_Off			,-1		
		m2m 	[rcx].OFile.FoldList			,[r12].FILE_TYPESt.pFoldingList	
		m2m 	[rcx].OFile.LangID				,[r12].FILE_TYPESt.ID
		m2m 	[rcx].OFile.allow_mixed			,[r12].FILE_TYPESt.allow_mixed
		m2m 	[rcx].OFile.tab_mode			,[r12].FILE_TYPESt.tab_mode
		m2m 	[rcx].OFile.skip_regex			,[r12].FILE_TYPESt.skip_regex
		m2m 	[rcx].OFile.cont_regex			,[r12].FILE_TYPESt.cont_regex
		
		mov rax,rcx
		
		
		ret
	.endp	;Files_Create_FT_File ENDP

	.proc Files_Create_ANY_File,FName	:gpointer
        local FFileName	:gpointer
	.shadow

        mov FFileName,rv(g_strconcat,FName,0)
        invoke g_malloc0,sizeof OFile      
        mov rcx,rax  
		m2m 	[rcx].OFile._Name				,FName		
        m2m 	[rcx].OFile.FileName			,FFileName
		m2m 	[rcx].OFile.Description			,FName	 
		str2m 	[rcx].OFile.ProgrammingLanguage	,"text" 
		str2m 	[rcx].OFile.StyleScheme			,"classic"	 
		str2m 	[rcx].OFile.icon				,"txtfileicon" 
		mov 	[rcx].OFile.viewer				,0	 
		mov 	[rcx].OFile.buffer				,0	 
		mov 	[rcx].OFile.NotebookPage		,0	 
		mov 	[rcx].OFile.Dir					,0	 
		mov 	[rcx].OFile.Content				,0							
		mov 	[rcx].OFile.Path				,0							
		mov 	[rcx].OFile.Sel_Start_Off		,-1							
		mov 	[rcx].OFile.Sel_End_Off			,-1		
		mov 	[rcx].OFile.FoldList			,0		
		mov rax,rcx
		ret
	.endp	;Files_Create_ANY_File ENDP
	.proc Files_Create_XML_File,FName	:gpointer
        local FFileName	:gpointer
	.shadow
        
        mov FFileName,rv(g_strconcat,FName,str$(".xml"),0)
        invoke g_malloc0,sizeof OFile      
        mov rcx,rax  
		m2m 	[rcx].OFile._Name				,FName		
        m2m 	[rcx].OFile.FileName			,FFileName
		m2m 	[rcx].OFile.Description			,FName	 
		str2m 	[rcx].OFile.ProgrammingLanguage	,"xml" 
		str2m 	[rcx].OFile.StyleScheme			,"assembly"	 
		str2m 	[rcx].OFile.icon				,"xmlfileicon" 
		mov 	[rcx].OFile.viewer				,0	 
		mov 	[rcx].OFile.buffer				,0	 
		mov 	[rcx].OFile.NotebookPage		,0	 
		mov 	[rcx].OFile.Dir					,0	 
		mov 	[rcx].OFile.Content				,0							
		mov 	[rcx].OFile.Path				,0							
		mov 	[rcx].OFile.Sel_Start_Off		,-1							
		mov 	[rcx].OFile.Sel_End_Off			,-1		
		mov 	[rcx].OFile.FoldList			,0		
		mov rax,rcx

	
		ret
	.endp	;Files_Create_XML_File ENDP
	.proc Files_Save_Content,pOFile	:gpointer
		local   buf			:gpointer
		local   content		:gpointer
		local __start_iter	:GtkTextIter
		local __end_iter  	:GtkTextIter 
		local 	FullPName	:gpointer      
	.shadow  
		mov rax,pOFile
		mov rcx,[rax].OFile.buffer
		mov buf,rcx 
		mov rcx,[rax].OFile.Content
		mov content,rcx 
		.if	[rax].OFile.Path
    		mov FullPName,rv(g_build_filename,[rax].OFile.Path,[rax].OFile.FileName,0)		
		.else
			.if	[rax].OFile.Dir
				mov FullPName,rv(g_build_filename,Current_Prj_Path,[rax].OFile.Dir,[rax].OFile.FileName,0)
			.else
				mov FullPName,rv(g_build_filename,Current_Prj_Path,[rax].OFile.FileName,0)
			.endif
		.endif
		.if	buf
           invoke gtk_text_buffer_get_bounds,buf,addr __start_iter,addr __end_iter
           mov content ,rv( gtk_text_buffer_get_text,buf,addr __start_iter,addr __end_iter,-1)
		.endif
	IF 		@Platform EQ 1	;	Win64
		.proto CloseHandle,CreateFileA
 		invoke CloseHandle,rv(CreateFileA,FullPName,80000000h,0,0,1,80h,0)
	ELSEIF 	@Platform EQ 3	;	ELF64
		invoke _close,rv(_open,FullPName,O_WRONLY or O_CREAT , S_IRWXU or S_IRWXG or S_IRWXO)	
 	ENDIF
		
        
		.if content
			invoke g_file_set_contents,FullPName,content,-1,0
			
			mov rax,pOFile
			mov [rax].OFile.Modified,0
		.endif
		
    	invoke g_free,FullPName	
		ret
	.endp	;Files_Save_Content ENDP
		.proto g_file_new_for_path,g_file_query_info,g_file_info_get_icon,gtk_icon_theme_lookup_by_gicon,gtk_icon_theme_get_default,gtk_icon_info_load_icon,g_file_info_get_content_type
	.proc Files_Get_File_Icon_PixBuf,ofile_	:gpointer
        local Ifile_:gpointer
       	local FullPName	:gpointer      
       	local file	:gpointer      
       	local info:gpointer   
       	local icon:gpointer  
       	local theme :gpointer 
       	local icon_info:gpointer 
       	local retv:qword
       	local content_type:qword
	.shadow
 
		;-------------------------------------------------------------
		mov rax,ofile_		
		mov FullPName,rv(g_build_filename,Current_Prj_Path,[rax].OFile.FileName,00)		
		invoke g_file_new_for_path,FullPName
		mov file,rax
		invoke g_file_query_info,file, "standard::content-type",0,    0,    0
		mov  info,rax
		g_object_unref(file)		 
		invoke g_free,FullPName
		.if info
    		mov content_type,rv(g_file_info_get_content_type,info);
			invoke g_content_type_get_icon,content_type 
			mov icon,rax
			mov theme,rv(gtk_icon_theme_get_default)
			mov icon_info,rv(gtk_icon_theme_lookup_by_gicon, theme, icon, 16,2)
			invoke gtk_icon_info_load_icon,icon_info, 0
			mov retv, rax
			g_object_unref(info)
			gtk_icon_info_free(icon_info)
			mov rax,retv
			ret
		.endif
   
		;-------------------------------------------------------------
		



        mov rax,ofile_
        mov rax,[rax].OFile.icon
        mov Ifile_,rax
	    .if 	rv(g_strcmp0,Ifile_, "asmfileicon") == 0 
				return Icons_ASM_PixBuf    		
	    .endif
	    .if rv(g_strcmp0,Ifile_, "incfileicon") == 0 
				return Icons_INC_PixBuf
	    .endif
	    .if rv(g_strcmp0,Ifile_, "cfileicon") == 0 
				return Icons_C_PixBuf						
	    .endif
	    .if rv(g_strcmp0,Ifile_, "hfileicon") == 0 
				return Icons_H_PixBuf		
	    .endif
	    .if rv(g_strcmp0,Ifile_, "xmlfileicon") == 0 
				return Icons_XML_PixBuf
	    .endif
	    .if rv(g_strcmp0,Ifile_, "wedgfileicon") == 0 
				return Icons_WIDG_PixBuf
	    .endif
	    .if rv(g_strcmp0,Ifile_, "txtfileicon") == 0 
				return Icons_TXT_PixBuf
	    .endif
	    .if rv(g_strcmp0,Ifile_, "rcfileicon") == 0 
				return Icons_RC_PixBuf		
	    .endif
	    Helpers_Load_Pixbuf_From_File(Ifile_)
 	    ret
    .endp	 
	.proc Files_Load,lKeyProject	:gpointer ,file_Key_	:gpointer
	local lng_ID:gpointer
	.shadow		
        invoke g_malloc0,sizeof OFile    
        mov rbx,rax  
		mov [rbx].OFile._Name				,rv(g_key_file_get_string,	lKeyProject,file_Key_,"Name",0)
		mov [rbx].OFile.Description			,rv(g_key_file_get_string,	lKeyProject,file_Key_,"Description",0)
		mov [rbx].OFile.ProgrammingLanguage	,rv(g_key_file_get_string,	lKeyProject,file_Key_,"ProgrammingLanguage",0)
		mov [rbx].OFile.StyleScheme			,rv(g_key_file_get_string,	lKeyProject,file_Key_,"StyleScheme",0)
		mov [rbx].OFile.icon				,rv(g_key_file_get_string,	lKeyProject,file_Key_,"icon",0)
		mov [rbx].OFile.Dir					,rv(g_key_file_get_string,	lKeyProject,file_Key_,"Dir",0)
		mov [rbx].OFile.LangID				,rv(g_key_file_get_string,	lKeyProject,file_Key_,"LangID",0)
		m2m [rbx].OFile.FileName			,file_Key_
		mov [rbx].OFile.viewer				,0	 
		mov [rbx].OFile.buffer				,0
		mov [rbx].OFile.Modified			,0
		mov [rbx].OFile.NotebookPage		,0			
		mov [rbx].OFile.Path				,0	
		mov [rbx].OFile.content				,0	
		mov [rbx].OFile.Sel_Start_Off		,-1							
		mov [rbx].OFile.Sel_End_Off			,-1		
		.if [rbx].OFile.LangID==0 ; المشروع قديم و يحتاج ترقية 
			GetFileTypeByFilename(file_Key_); البحث عن  نوع الملف بواسطة إسم الملف
			.if rax	;ترقية المشاريع القديمة إلى الهيكلة الجديدة
				mov r12,rax
				m2m [rbx].OFile.ProgrammingLanguage	,[r12].FILE_TYPESt.ProgrammingLanguage 
				m2m [rbx].OFile.StyleScheme			,[r12].FILE_TYPESt.StyleScheme 
				m2m [rbx].OFile.icon				,[r12].FILE_TYPESt.icon 
				m2m [rbx].OFile.LangID				,[r12].FILE_TYPESt.ID
				mov rax,r12
			.else
				xor rax,rax
			.endif
		.else
			Get_FileType([rbx].OFile.LangID)
		.endif
		.if rax
			mov r12,rax
			m2m [rbx].OFile.allow_mixed		,[r12].FILE_TYPESt.allow_mixed						
			m2m [rbx].OFile.tab_mode		,[r12].FILE_TYPESt.tab_mode						
			mov [rbx].OFile.skip_regex		,rv( g_regex_new,[r12].FILE_TYPESt.skip_regex,G_REGEX_CASELESS,0,0)				
			mov [rbx].OFile.cont_regex		,rv( g_regex_new,[r12].FILE_TYPESt.cont_regex,G_REGEX_CASELESS,0,0)					
			m2m [rbx].OFile.FoldList		,[r12].FILE_TYPESt.pFoldingList;rv(Get_Folding,[r12].FILE_TYPESt.pFoldingList )
		.else
			mov [rbx].OFile.allow_mixed		,TRUE					
			mov [rbx].OFile.tab_mode		,1					
			mov [rbx].OFile.skip_regex		,0		
			mov [rbx].OFile.cont_regex		,0					
			mov [rbx].OFile.FoldList		,rv(Get_Folding,[rbx].OFile.ProgrammingLanguage )	
		.endif 
		mov rax,rbx
	.endp	 
	.proc Files_Save,lKeyProject	:gpointer ,OFile_	:gpointer
	.shadow

		mov rax,OFile_

		Helpers_invoke_Save_rax g_key_file_set_string,lKeyProject,[rax].OFile.FileName,"Name"				,[rax].OFile._Name
		Helpers_invoke_Save_rax g_key_file_set_string,lKeyProject,[rax].OFile.FileName,"Description"		,[rax].OFile.Description
		Helpers_invoke_Save_rax g_key_file_set_string,lKeyProject,[rax].OFile.FileName,"ProgrammingLanguage",[rax].OFile.ProgrammingLanguage
		Helpers_invoke_Save_rax g_key_file_set_string,lKeyProject,[rax].OFile.FileName,"StyleScheme"		,[rax].OFile.StyleScheme
		Helpers_invoke_Save_rax g_key_file_set_string,lKeyProject,[rax].OFile.FileName,"icon"				,[rax].OFile.icon
		Helpers_invoke_Save_rax g_key_file_set_string,lKeyProject,[rax].OFile.FileName,"Dir"				,[rax].OFile.Dir
		Helpers_invoke_Save_rax g_key_file_set_string,lKeyProject,[rax].OFile.FileName,"Content"			,[rax].OFile.Content
		
		ret
	.endp	 
	folding_processing_Text proto :gpointer,:gint,:gpointer
	.proc Files_Text_Buffer_Changed,textbuffer:gpointer, pOFile:gpointer
	.shadow
 
		mov rax,pOFile
		mov [rax].OFile.Modified,-1
 
 	.endp	 
	.proc Files_Load_contents,pOFile	:gpointer
 		local lfcontents	:gpointer
        local utf8        :gpointer
        local bytes_written :gpointer  
        local bufaddr	    :gpointer              
        local lf_iter       :GtkTextIter   
        local PLanguage		:gpointer
        local lscrolledwindow:gpointer
		local hbox			:gpointer
		local lbutton		:gpointer
		local llabel		:gpointer
		local FileName :gpointer	
		local SScheme:gpointer
        local GGtkSourceStyleScheme :gpointer
       local FullPName	:gpointer      
	.shadow
 
		mov rax,pOFile		
		m2m FileName,[rax].OFile.FileName  
		mov rax,pOFile		
		mov rax,pOFile		
		mov rax,pOFile
		.if	[rax].OFile.Path
    			mov FullPName,rv(g_build_filename,[rax].OFile.Path,[rax].OFile.FileName,0)		
		.else
			.if	[rax].OFile.Dir
				mov FullPName,rv(g_build_filename,Current_Prj_Path,[rax].OFile.Dir,[rax].OFile.FileName,0)
			.else
				mov FullPName,rv(g_build_filename,Current_Prj_Path,FileName,0)
			.endif
		.endif

        .if rv(g_file_get_contents,FullPName,addr lfcontents, 0, 0)
			invoke gtk_source_buffer_new,0
			mov rcx,pOFile
			mov [rcx].OFile.buffer,rax
			mov bufaddr,rax
	;---------------------------------------------------------------------------------------------------------------
			;invoke g_signal_connect_data,bufaddr ,str$("changed")   ,addr buffer_insert_text,pOFile,0,0      
			

			invoke g_signal_connect_data,bufaddr,CStr("insert_text"),addr buffer_insert_text_AFTER,pOFile,0,G_CONNECT_AFTER
			invoke g_signal_connect_data,bufaddr,CStr("delete-range"),addr On_Buffer_delete_range,pOFile,0,0
			invoke g_signal_connect_data,bufaddr,CStr("delete-range"),addr On_Buffer_delete_range_AFTER,pOFile,0,G_CONNECT_AFTER
			invoke g_signal_connect_data,bufaddr,CStr("highlight-updated"),addr On_Buffer_Highlight_Updated,pOFile,0,0

			

			gtk_source_search_context_new (bufaddr, 0 )
			mov rcx,pOFile
			mov [rcx].OFile.search_context,rax
			mov rax,rcx
			invoke gtk_source_buffer_begin_not_undoable_action,bufaddr         		   	
			mov utf8 ,rv(g_locale_to_utf8 ,lfcontents, -1, 0, addr bytes_written, 0)
			mov rcx,pOFile
			m2m [rcx].OFile.Content,utf8
	 
			
			invoke g_free,lfcontents
		;	invoke gtk_text_buffer_get_end_iter,bufaddr,addr lf_iter
		;	invoke gtk_text_buffer_insert,bufaddr ,addr lf_iter,utf8,-1
		;	invoke g_free,utf8
			invoke gtk_source_buffer_end_not_undoable_action ,bufaddr
			invoke gtk_text_buffer_set_modified,bufaddr,0
			invoke gtk_text_buffer_get_start_iter,bufaddr,addr lf_iter
			invoke gtk_text_buffer_place_cursor,bufaddr,addr lf_iter
			invoke g_signal_connect_data,bufaddr    ,str$("changed")    ,addr Files_Text_Buffer_Changed    ,pOFile,0,0      
			   	invoke g_signal_connect_data,bufaddr    ,str$("mark-set")    ,addr On_gtk_text_buffer_mark_set   ,pOFile,0,0      
	 

			mov rcx,pOFile
			m2m PLanguage,[rcx].OFile.ProgrammingLanguage
			m2m SScheme,[rcx].OFile.StyleScheme

			mov GGtkSourceStyleScheme,rv( gtk_source_style_scheme_manager_get_scheme,GGtkSourceStyleSchemeManager,SScheme)
			invoke gtk_source_buffer_set_style_scheme,bufaddr, GGtkSourceStyleScheme         
	 

			mov rax,pOFile
			;invoke gtk_source_language_manager_guess_language,GGtkSourceLanguageManager,[rax].OFile.FileName;;StyleScheme
			invoke gtk_source_language_manager_get_language,GGtkSourceLanguageManager,PLanguage
			
			invoke gtk_source_buffer_set_language ,bufaddr, rax
	 
			invoke gtk_source_buffer_set_highlight_syntax,bufaddr,-1          
	 
		  
    		invoke g_free,FullPName	
 

            mov rax,-1
            ret
        .else
            invoke g_print,"faile to open: %s\n", FullPName
    		invoke g_free,FullPName	
            xor rax,rax
			ret
		.endif	
		ret
	.endp	 
	Notebook_Get_Current_Buffer proto
	.data
		__Old__start_iter       GtkTextIter	<>
		__Old__end_iter         GtkTextIter    <>    	
	.code
		.data
		__Old_start_off sdword -1
		__Old_end_off   sdword -1

	.proc On_gtk_text_buffer_Selection_Changed, buf:gpointer, pOFile:gpointer
		local Sel_Text:gpointer
		local _search_settings:gpointer
		local _search_context:gpointer
		local __start_iter:GtkTextIter
		local __end_iter:GtkTextIter
	.shadow
		mov rcx,pOFile
		m2m _search_context,[rcx].OFile.search_context
		mov _search_settings,rv(gtk_source_search_context_get_settings,_search_context)
		gtk_text_buffer_get_selection_bounds(buf,addr __start_iter,addr __end_iter)
		gtk_text_iter_get_offset(addr __start_iter)
		mov rcx,pOFile
		mov [rcx].OFile.Sel_Start_Off,eax;__Old_start_off,eax
		gtk_text_iter_get_offset(addr __end_iter)
		mov rcx,pOFile
		mov [rcx].OFile.Sel_End_Off,eax; __Old_end_off,eax
		mov Sel_Text,rv(gtk_text_buffer_get_text,buf,addr __start_iter,addr __end_iter,0)
		gtk_source_search_settings_set_search_text(_search_settings,Sel_Text)
		g_free(Sel_Text)
		ret
	.endp

	.proc On_gtk_text_buffer_mark_set, buf:gpointer, _d1:gpointer, _d2:gpointer, pOFile:gpointer
		local __start_iter:GtkTextIter
		local __end_iter:GtkTextIter
		local s:sdword, e:sdword
	.shadow
		.if buf
		    .if rv(gtk_text_buffer_get_has_selection,buf)
		        gtk_text_buffer_get_selection_bounds(buf,addr __start_iter,addr __end_iter)
		        gtk_text_iter_get_offset(addr __start_iter)
		        mov s,eax
		        gtk_text_iter_get_offset(addr __end_iter)
		        mov e,eax
		        mov eax,s
		        mov rcx,pOFile
		        .if eax != [rcx].OFile.Sel_Start_Off;__Old_start_off
		            On_gtk_text_buffer_Selection_Changed(buf,pOFile)
		        .else
		            mov eax,e
		            mov rcx,pOFile
		            .if eax != [rcx].OFile.Sel_End_Off;__Old_end_off
		                On_gtk_text_buffer_Selection_Changed(buf,pOFile)
		            .endif
		        .endif
		    .endif
		.endif
		xor eax,eax
		ret
	.endp
	.proc On_gtk_text_buffer_Selection_Changed2,buf	:gpointer, pOFile:gpointer
		local Sel_Text:gpointer
		local _search_settings:gpointer
		local _search_context:gpointer
		local __start_iter         :GtkTextIter
		local __end_iter           :GtkTextIter        
	.shadow
	  
		mov rcx,pOFile
		m2m _search_context,[rcx].OFile.search_context
		mov _search_settings,rv(gtk_source_search_context_get_settings,_search_context)
		gtk_text_buffer_get_selection_bounds(buf,addr __Old__start_iter,addr __Old__end_iter)
		mov Sel_Text,rv(gtk_text_buffer_get_text,buf,addr __Old__start_iter,addr __Old__end_iter,0)	
		gtk_source_search_settings_set_search_text (_search_settings,Sel_Text)    
		g_free(Sel_Text)
		ret
	.endp	 

	.proc On_gtk_text_buffer_mark_set2,buf:gpointer,_d1:gpointer,_d2:gpointer,pOFile:gpointer
		local __start_iter         :GtkTextIter
		local __end_iter           :GtkTextIter        
	.shadow
		.if buf
		        .if rv(gtk_text_buffer_get_has_selection,buf)
		        	gtk_text_buffer_get_selection_bounds(buf,addr __start_iter,addr __end_iter)
		        	.if __Old__start_iter.dummy1==0
						On_gtk_text_buffer_Selection_Changed(buf,pOFile)
		        	.else
				    	gtk_text_iter_compare(addr __start_iter,addr __Old__start_iter)
						.if eax
							On_gtk_text_buffer_Selection_Changed(buf,pOFile)
						.else
							gtk_text_iter_compare(addr __end_iter,addr __Old__end_iter)
							.if eax
								On_gtk_text_buffer_Selection_Changed(buf,pOFile)
							.endif
						.endif			         	
		        	.endif
		        .endif
		.endif
		xor eax,eax
		ret
	.endp	 
	
	
	.proc Files_Get_OFile_From_Name,_fileName	:gpointer
		local OFilesIndex:gpointer
	.shadow
 
 
		m2m OFilesIndex,Current_Prj_OFiles
		.if OFilesIndex==0
			xor rax,rax
			ret
		.else
			@@:
			mov rax,OFilesIndex
			mov rax,gpointer ptr [rax]
		 	.if rax
				.if rv(g_strcmp0,[rax].OFile.FileName,_fileName) == 0  
					mov rax,OFilesIndex
					mov rax,gpointer ptr [rax]
		 			ret
		 		.endif
				add OFilesIndex	,sizeof gpointer   			 			
				jmp @B
			.endif			
		.endif
		xor rax,rax
		ret
	.endp	 






	
