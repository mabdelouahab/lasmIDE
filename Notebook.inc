include folding.inc
.data
	gutter dq 0
	__sc  GdkRGBA  <0.9, 0.9, 0.2, 1.0>
	menu_mystring dq 0
	some_comment db ";right click in textview and select word to be append here",10,0

	GDK_KP_Enter	EQU	0ff8dh
	GDK_Linefeed    EQU 0ff0ah
	GDK_Return      EQU 0ff0dh
	GDK_Tab			EQU	0ff09h
	GDK_space		EQU	020h
	g_utf8_strlen proto :vararg
	GTK_TEXT_SEARCH_CASE_INSENSITIVE equ 2
	 
.CODE
 
	.proc Notebook_Get_Current_Viewer
		local current_page:gpointer
		local OFilesIndex:gpointer
			mov current_page,rv(gtk_notebook_get_nth_page,WNotebook,rv(gtk_notebook_get_current_page,WNotebook))
			m2m OFilesIndex,Current_Prj_OFiles
			.if OFilesIndex==0
				xor eax,eax
				ret
			.else
				@@:
				mov rax,OFilesIndex
				mov rax,gpointer ptr [rax]
			 	.if rax
			 		mov rcx,[rax].OFile.NotebookPage
			 		.if rcx==current_page
			 			mov rax,[rax].OFile.source_view
			 			ret
			 		.endif
					add OFilesIndex	,sizeof gpointer
					jmp @B
				.endif
			.endif
		xor eax,eax
		RET
	.endp	 
	.proc Notebook_Get_Viewer_From_Buffer ,  _TBuffer:gpointer
		local current_page:gpointer
		local OFilesIndex:gpointer

	.shadow
		m2m OFilesIndex,Current_Prj_OFiles
		.if OFilesIndex==0
			xor eax,eax
			ret
		.else
			@@:
			mov rax,OFilesIndex
			mov rax,gpointer ptr [rax]
		 	.if rax
		 		mov rcx,[rax].OFile.buffer
		 		.if rcx==_TBuffer
		 			mov rax,[rax].OFile.source_view
		 			ret
		 		.endif
				add OFilesIndex	,sizeof gpointer
				jmp @B
			.endif
		.endif
		xor eax,eax
	.endp 
	.proc Notebook_Get_Current_Buffer 
		local current_page:gpointer
		local OFilesIndex:gpointer

		mov current_page,rv(gtk_notebook_get_nth_page,WNotebook,rv(gtk_notebook_get_current_page,WNotebook))
		m2m OFilesIndex,Current_Prj_OFiles
		.if OFilesIndex==0
			xor eax,eax
			ret
		.else
			@@:
			mov rax,OFilesIndex
			mov rax,gpointer ptr [rax]
		 	.if rax
		 		mov rcx,[rax].OFile.NotebookPage
		 		.if rcx==current_page
		 			mov rax,[rax].OFile.buffer
		 			ret
		 		.endif
				add OFilesIndex	,sizeof gpointer
				jmp @B
			.endif			
		.endif
		xor eax,eax
	.endp
	.proc Notebook_Get_Current_FileName
		local current_page:gpointer
		local OFilesIndex:gpointer

		mov current_page,rv( gtk_notebook_get_nth_page,WNotebook,rv(gtk_notebook_get_current_page,WNotebook))
		m2m OFilesIndex,Current_Prj_OFiles
		.if OFilesIndex==0
			xor eax,eax
			ret
		.else
			@@:
			mov rax,OFilesIndex
			mov rax,gpointer ptr [rax]
		 	.if rax
		 		mov rcx,[rax].OFile.NotebookPage
		 		.if rcx==current_page
		 			mov rax,[rax].OFile.FileName
		 			ret
		 		.endif
				add OFilesIndex	,sizeof gpointer
				jmp @B
			.endif
		.endif
		xor eax,eax
	.endp
	.proc Notebook_Get_Current_OFile  
		local current_page:gpointer
		local OFilesIndex:gpointer

		mov current_page,rv(gtk_notebook_get_nth_page,WNotebook,rv(gtk_notebook_get_current_page,WNotebook))
		m2m OFilesIndex,Current_Prj_OFiles
		.if OFilesIndex==0
			xor eax,eax
			ret
		.else
			@@:
			mov rax,OFilesIndex
			mov rax,gpointer ptr [rax]
		 	.if rax
		 		mov rcx,[rax].OFile.NotebookPage
		 		.if rcx==current_page
		 			ret
		 		.endif
				add OFilesIndex	,sizeof gpointer
				jmp @B
			.endif			
		.endif
		xor eax,eax
	.endp
	.proc Notebook_Get_N uses rbx r12,	NotebookPage:gpointer
 		local nbkIndex:gpointer

	.shadow
		mov nbkIndex,rv( gtk_notebook_get_n_pages,WNotebook)
		.if nbkIndex
			@@:
			dec nbkIndex
			invoke gtk_notebook_get_nth_page,WNotebook,nbkIndex
			.if rax==NotebookPage
			    MOV RAX,nbkIndex
			    RET
			.endif
			cmp nbkIndex,0
			jnz @B
		.endif
		MOV RAX,-1
	.endp
	.proc Notebook_Save_Current_Tab  
		local dir			:word
		local buffer		:gpointer
		local fname			:gpointer
		local bndtxt		:gpointer
		local _Ofile		:gpointer
		local __start_iter	:GtkTextIter
		local __end_iter	:GtkTextIter

		mov _Ofile,rv(Notebook_Get_Current_OFile)
		.if _Ofile
			.if [rax].OFile.Modified
				mov rcx,rax
				m2m fname,[rcx].OFile.FileName
				m2m buffer,[rcx].OFile.buffer
				m2m dir,[rcx].OFile.DirID
				invoke gtk_text_buffer_get_bounds,buffer,addr __start_iter,addr __end_iter
				mov bndtxt ,rv( gtk_text_buffer_get_text,buffer,addr __start_iter,addr __end_iter,-1)
				.if dir==0
					invoke g_file_set_contents,fname,bndtxt,-1,0
				.else
					mov fname, rv(GetDirsStr, _Ofile); rv(g_build_filename,Dir,fname,0)
					invoke g_file_set_contents,fname,bndtxt,-1,0
					invoke g_free,fname        
				.endif           
				mov rax, _Ofile
				mov [rax].OFile.Modified,0
			.endif
		.endif
	.endp
	.proc Notebook_Save_All_Tab  
		local OFilesIndex:gpointer
		local dir		:word
		local buffer		:gpointer
		local fname		:gpointer
		local bndtxt		:gpointer
		local _Ofile		:gpointer
		local __start_iter	:GtkTextIter
		local __end_iter	:GtkTextIter        

		m2m OFilesIndex,Current_Prj_OFiles
		.if OFilesIndex==0
			xor eax,eax
			ret
		.else
			@@:
			mov rax,OFilesIndex
			mov rax,gpointer ptr [rax]
		 	.if rax
				.if [rax].OFile.Modified
					mov _Ofile,rax
					mov rcx,rax
					m2m fname,[rcx].OFile.FileName
					m2m buffer,[rcx].OFile.buffer
					m2m dir,[rcx].OFile.DirID
					invoke gtk_text_buffer_get_bounds,buffer,addr __start_iter,addr __end_iter
					mov bndtxt ,rv( gtk_text_buffer_get_text,buffer,addr __start_iter,addr __end_iter,-1)
					.if Dir==0
						invoke g_file_set_contents,fname,bndtxt,-1,0
					.else
						mov fname, rv(GetDirsStr, _Ofile);rv(g_build_filename,Dir,fname,0)
						invoke g_file_set_contents,fname,bndtxt,-1,0
						invoke g_free,fname        
					.endif           
					mov rax, _Ofile
					mov [rax].OFile.Modified,0
				.endif
				add OFilesIndex,sizeof gpointer
				jmp @B
			.endif
		.endif
		xor eax,eax
	.endp
	.proc Notebook_Close_Tab ,pOFile		:gpointer
	.shadow
		mov rax,pOFile
		invoke Notebook_Get_N,[rax].OFile.NotebookPage
		invoke  gtk_notebook_remove_page,WNotebook,rax
	.endp
	.proc Notebook_Close_All_Tabs  
		;
	.endp
	.proc Notebook_Open_File uses r12 ,pOFile:gpointer
		local lview				:gpointer
		local lscrolledwindow	:gpointer
		local hbox				:gpointer
		local lbutton			:gpointer
		local llabel			:gpointer
		local curPage			:guint
		local GGtkSourceStyleScheme	:gpointer
		local _err				:GError
		local startiter:GtkTextIter
		local enditer:GtkTextIter

	.shadow
		mov r12,pOFile
	 
		mov lscrolledwindow,rv(gtk_scrolled_window_new,0,0)
		mov rax,pOFile
		mov llabel, rv(gtk_label_new,[rax].OFile.FileName) 
		mov rax,pOFile	            	
		mov lview,rv( gtk_source_view_new_with_buffer,[rax].OFile.buffer)
		asm_errors_setup_view(lview)
	;----------------------------------
		mov rax,pOFile
		mov rcx,lview
		mov [rax].OFile.viewer,rcx          ;if we have viewer we can get buffer
	;----------------------------------

		invoke gtk_source_view_set_show_line_numbers,lview,Settings_SV_show_line_numbers
		invoke gtk_source_view_set_show_line_marks	,lview,Settings_SV_show_line_marks
		invoke gtk_source_view_set_auto_indent		,lview,Settings_SV_auto_indent
		invoke gtk_source_view_set_tab_width		,lview,Settings_SV_tab_width

		invoke gtk_text_view_set_monospace,lview,TRUE
		
		invoke gtk_text_buffer_create_tag,[r12].OFile.buffer,"invisible", "invisible",1,0
		invoke g_signal_connect_data,lview,"line-mark-activated",addr on_line_mark_activated,[r12].OFile.buffer,0,0
		invoke g_signal_connect_data,lview,"key_press_event",addr key_press,[r12].OFile.buffer,0,0
		;invoke g_signal_connect_data,lview,"button_press_event",addr button_press,pOFile,0,0
		invoke create_marks,lview

	;---------------------------
	;each buffer holds their own completion words
		invoke gtk_source_view_get_completion,lview                  ;GtkSourceCompletion
		mov completion,rax
	;	invoke gtk_source_completion_words_new,CStr("functions"),0
	invoke gtk_source_completion_words_new,0,0
		mov provider,rax                                            ;GtkSourceCompletionWords
		invoke gtk_source_completion_add_provider,completion,provider,addr _err

		mov rax,pOFile
		invoke gtk_source_completion_words_register,provider,[rax].OFile.buffer
		.if rax == 0
			invoke g_print,CStr("error",10)
		.endif

	G_CONNECT_AFTER equ (1  shl  0)
	G_CONNECT_SWAPPED equ (1  shl  1)

	;---------------------------
	;line below moved to files.inc before opened text file is being inserted in buffer
	;	invoke g_signal_connect_data,[r12].OFile.buffer,CStr("insert_text"),addr buffer_insert_text,[r12].Ofile.viewer,0,G_CONNECT_AFTER
	;---------------------------


		mov lbutton,rv(gtk_button_new)			
		invoke gtk_button_set_relief,lbutton,2

		invoke gtk_button_set_label,lbutton,"x"
		invoke gtk_button_set_focus_on_click,lbutton,-1
		invoke g_signal_connect_data,lbutton, "clicked"	,addr Notebook_On_Close_Button_Clicked 	,pOFile,0,0
		invoke g_signal_connect_data,lbutton, "enter"	,addr Notebook_On_Close_Button_Enter 		,pOFile,0,0
		invoke g_signal_connect_data,lbutton, "leave"	,addr Notebook_On_Close_Button_Leave	 	,pOFile,0,0  

		invoke gtk_widget_show,lbutton
		mov hbox,rv(gtk_box_new,0,0)
		invoke gtk_box_set_spacing,hbox,0
		invoke gtk_container_add,hbox,llabel
		invoke gtk_container_add,hbox,lbutton
		invoke gtk_widget_show_all,hbox

		invoke gtk_container_add,lscrolledwindow,lview   
		invoke gtk_notebook_append_page,WNotebook,lscrolledwindow,hbox; label1 
		.if dword ptr eax < 0
			invoke g_print,str$(<13,10," gtk_notebook_append_page fail">)
		.else
			mov curPage,eax
			mov rcx,pOFile
			m2m [rcx].OFile.NotebookPage,lscrolledwindow
			m2m [rcx].OFile.source_view,lview
			;invoke g_signal_connect_data,lbutton,str$("clicked"),addr Notebook_On_Close_Button_Clicked ,lscrolledwindow,0,0     
		.endif
		invoke gtk_widget_show_all,   WNotebook  
		mov rax,pOFile
		invoke gtk_notebook_set_current_page ,WNotebook,curPage
	.endp
	.proc Notebook_Show_Tab  
	 	;
	.endp
	.proc Notebook_Show_File  
	ret
	.endp
	.proc Notebook_On_Close_Button_Clicked ,  lwidget:gpointer,ldata:gpointer
		local np:gpointer
	 .shadow
		mov rax,ldata
	 	.if [rax].OFile.Modified
			.if Helpers_messagebox_YesNoCancel("do you want to save %s",[rax].OFile.FileName)== GTK_RESPONSE_YES
				invoke Files_Save_Content,ldata
			.endif	
		.endif	
		mov rax,ldata
	 	invoke gtk_notebook_remove_page,WNotebook,rv(Notebook_Get_N,[rax].OFile.NotebookPage)
		mov rax,ldata
		mov [rax].OFile.NotebookPage,0
		mov [rax].OFile.buffer,0
		mov [rax].OFile.Modified,0
		mov [rax].OFile.Content,0
		
	.endp
	.proc Notebook_On_Close_Button_Enter   ,  lwidget:gpointer,ldata:gpointer
	.shadow
		invoke gtk_widget_override_background_color,lwidget,0,addr __sc
	.endp
	.proc Notebook_On_Close_Button_Leave ,  lwidget:gpointer,ldata:gpointer
	.shadow
		invoke gtk_widget_override_background_color,lwidget,0,0
	.endp
.data?
  dirty_l1 gint ?
  dirty_l2 gint ?
  
	.proc On_Buffer_delete_range_AFTER ,	buffer:gpointer,_start_Iter:gpointer,_end_Iter:gpointer,user_data:gpointer
		local l , l2 
	.shadow
		xor rax,rax
		ret

	    gtk_text_iter_get_line(_end_Iter)
    	mov dirty_l2,eax
    	gtk_text_iter_get_line(_start_Iter)
    	mov dirty_l1,eax
		;printf("On_Buffer_delete_range_AFTER,dirty_l1=%d,dirty_l2=%d\n",dirty_l1,dirty_l2)
		gtk_text_iter_get_line(_start_Iter)
		;folding_processing_Text(buffer,eax,user_data)
		xor rax,rax
	.endp
	; remove_fold_marks_at_line: يحذف علامات الطي (فئات تبدأ بـ + - .) من سطر واحد
	.proc remove_fold_marks_at_line, buffer:gpointer, lineNo:gint
		local lst:qword, node:qword, mk:qword
		.shadow
		invoke gtk_source_buffer_get_source_marks_at_line,buffer,lineNo,0
		mov lst,rax
		mov node,rax
	@@loop:
		cmp node,0
		je @@done
		mov rax,node
		mov rax,[rax]                       ; GSList.data = GtkSourceMark*
		mov mk,rax
		invoke gtk_source_mark_get_category,mk
		movzx ecx,byte ptr [rax]            ; أول حرف من الفئة (يُقرأ قبل الحذف)
		.if ecx=='+' || ecx=='-' || ecx=='.'
		    invoke gtk_text_buffer_delete_mark,buffer,mk
		.endif
		mov rax,node
		mov rax,[rax+8]                     ; GSList.next
		mov node,rax
		jmp @@loop
	@@done:
		invoke g_slist_free,lst             ; القائمة فقط، لا العلامات
	.endp
	
	
	.proc On_Buffer_delete_range ,	buffer:gpointer,_start_Iter:gpointer,_end_Iter:gpointer,_user_data:gpointer
	.shadow
		invoke gtk_source_buffer_remove_source_marks,buffer,_start_Iter,_end_Iter,0
		xor rax,rax
	.endp
	; get_line_indent Win/Linux:
	; text        : مؤشر بداية النص (الجزء الذي يبدأ منه _iter)
	; tab_mode    : RefuseTab / AllowTabs / TabsOnly
	; allow_mixed : FALSE=منع الخلط، TRUE=السماح (لا يُطبَّق في TabsOnly)
	; tab_width   : 0=عدّ خام (tabs<<16 | spaces)، >0=تحويل القفز إلى مسافات
	; _iter       : عند بداية text، وسيتحرك إلى أول حرف غير فارغ
	; buffer      : GtkSourceBuffer
	; الإرجاع: العمق، أو 65535 (سطر مهمل: فارغ أو تعليق)، أو -1 (خطأ تنسيق)
	.proc get_line_indent uses rbx r12 r13, text:qword, tab_mode:byte, allow_mixed:byte, tab_width:dword, _iter:qword, buffer:qword
	.shadow
		.if text == 0
		    mov eax, -1
		    ret
		.endif
		mov r12, _iter          ; حفظ المعاملات قبل أن الكتابة rcx/r8/r9
		mov r13, buffer
		mov r8, text            ; مؤشر القراءة
		mov r9d, tab_width
		xor r10d, r10d          ; مسافات خام
		xor r11d, r11d          ; قفزات خام
		xor ecx, ecx            ; العمود البصري
		xor ebx, ebx            ; علامة مخالفة (لا نرجع -1 فوراً)
		@@:
		    mov al, byte ptr [r8]
		    .if al == " "
		        inc r10d
		        .if tab_mode != IndentTabMode_TabsOnly   ; في TabsOnly المسافات محاذاة، لا تُحسب
		            inc ecx
		        .endif
		    .elseif al == 09h
		        .if tab_mode == IndentTabMode_RefuseTab
		            mov ebx, 1
		        .elseif tab_mode == IndentTabMode_TabsOnly && r10d > 0   ; مسافة قبل قفز = مخالفة
		            mov ebx, 1
		        .endif
		        inc r11d
		        .if r9d > 0             ; col = col + W - (col % W)
		            mov eax, ecx
		            xor edx, edx
		            div r9d
		            mov eax, r9d
		            sub eax, edx
		            add ecx, eax
		        .endif
		    .else
		        jmp @F
		    .endif
		    inc r8
		    jmp @B
		@@:
		.if al == 0 || al == 0ah || al == 0dh      ; فارغ: مهمل مهما كان فيه من قفز/مسافات
		    mov eax, 65535
		    ret
		.endif
		.if ebx == 0
		    .if tab_mode != IndentTabMode_TabsOnly && !allow_mixed && r10d > 0 && r11d > 0
		        mov ebx, 1
		    .endif
		.endif
		.if ebx != 0
		    mov ebx, -1
		.elseif r9d > 0
		    .if ecx >= 65535
		        mov ebx, -1
		    .else
		        mov ebx, ecx
		    .endif
		.else
		    .if tab_mode == IndentTabMode_TabsOnly
		        xor r10d, r10d          ; مسافات المحاذاة لا تدخل في الترميز
		    .endif
		    .if r10d >= 65535 || r11d > 32767
		        mov ebx, -1
		    .else
		        mov ebx, r11d
		        shl ebx, 16
		        or  ebx, r10d
		    .endif
		.endif
		mov rax, r8		; ---- التعليق يُفحص دائماً، حتى لو كانت النتيجة -1 ----
		sub rax, text
		invoke gtk_text_iter_forward_chars, r12, rax
		invoke gtk_source_buffer_iter_has_context_class, r13, r12, addr context_class_comment
		.if eax != 0
		    mov eax, 65535
		.else
		    mov eax, ebx
		.endif
		ret
	.endp	

	.data
		context_class_comment	db	"comment",0
		context_class_string	db	"string",0
	.proc get_mark_at uses rbx r12, buffer:qword, _iter:qword, _category:qword
	.shadow
		invoke gtk_source_buffer_get_source_marks_at_iter, buffer, _iter, _category
		xor r12d, r12d
		.if rax != 0
		    mov rbx, rax
		    mov r12, qword ptr [rbx]
		    invoke g_slist_free, rbx
		.endif
		mov rax, r12
		ret
	.endp

	; set_mark_at: يمسح علامات _category عند iter تماماً، ثم (إن كان _Enable) يضع واحدة
	.proc set_mark_at uses rbx r12, buffer:qword, _iter:qword, _category:qword, _Enable:dword, _data:qword
		local head:qword
	.shadow
		mov r12, buffer
		invoke gtk_source_buffer_get_source_marks_at_iter, r12, _iter, _category
		mov head, rax
		mov rbx, rax
		.while rbx != 0
		    invoke gtk_text_buffer_delete_mark, r12, qword ptr [rbx]
		    mov rbx, qword ptr [rbx+8]
		.endw
		invoke g_slist_free, head
		.if _Enable != 0
		    invoke gtk_source_buffer_create_source_mark, r12, 0, _category, _iter
		    invoke g_object_set_data, rax, addr key_depth, _data
		.endif
		xor eax, eax
		ret
		
	.endp
		; block_end_line: آخر سطر معتبر أعمق من سطر _iter، أو -1 إن لم يكن رأس كتلة
	; block_end_line: آخر سطر معتبر أعمق من سطر _iter، أو -1 إن لم يكن رأس كتلة
	.proc block_end_line uses rbx r12, buffer:qword, _iter:qword
		local iter:GtkTextIter
	.shadow
		get_mark_at(buffer,_iter,addr cat_indent)
		.if rax == 0
		    mov eax, -1
		    ret
		.endif
		invoke g_object_get_data, rax, addr key_depth
		mov ebx, eax                          ; عمق الرأس
		mov r12d, -1
		invoke gtk_text_iter_assign, addr iter, _iter
		@@:
		    invoke gtk_source_buffer_forward_iter_to_source_mark, buffer, addr iter, addr cat_indent
		    .if eax == 0
		        jmp @F
		    .endif
		    get_mark_at(buffer,addr iter,addr cat_indent)
		    invoke g_object_get_data, rax, addr key_depth
		    .if eax <= ebx                    ; أخ للرأس أو أعلى: انتهت الكتلة
		        jmp @F
		    .endif
		    invoke gtk_text_iter_get_line, addr iter
		    mov r12d, eax                     ; آخر سطر تابع حتى الآن
		    jmp @B
		@@:
		    mov eax, r12d
		ret
	.endp
	
	
	.proc On_Buffer_Highlight_Updated uses rbx, buffer:gpointer,_start_Iter:gpointer,_end_Iter:gpointer,user_data:gpointer
		local line:gint, line2:gint,indent:sdword, tab_width:dword
		local iter:GtkTextIter, iter1:GtkTextIter, LText:gpointer
		local cls:qword,iter0:GtkTextIter, iter2:GtkTextIter, nl:sdword
		local in_cont:dword, next_cont:dword, skip:dword
		.shadow
		mov rbx,user_data     

			   mov r10,[rbx].OFile.FoldList                     
		invoke gtk_source_view_get_tab_width,[rbx].OFile.source_view
		mov tab_width,eax
		gtk_text_iter_get_line(_end_Iter)
		mov line2,eax
		gtk_text_iter_get_line(_start_Iter)
		mov line,eax
	@@:
			invoke gtk_text_buffer_get_iter_at_line,buffer,addr iter,line
			invoke gtk_text_iter_assign,addr iter0,addr iter       ; نسخة نظيفة لبداية السطر
			remove_fold_marks_at_line(buffer,line)
			invoke gtk_text_iter_assign,addr iter1,addr iter
			invoke gtk_text_iter_ends_line,addr iter1
			.if eax==0
				invoke gtk_text_iter_forward_to_line_end,addr iter1
			.endif
			; iter0 = بداية السطر، iter1 = نهايته، لكل الأسطر
			invoke gtk_source_buffer_remove_source_marks,buffer,addr iter0,addr iter1,addr cat_indent
			get_mark_at(buffer,addr iter0,addr cat_cont)           ; الحالة المخزنة لهذا السطر
			mov in_cont,0
			.if rax != 0
				mov in_cont,1
			.endif
			mov next_cont,0
			invoke gtk_text_iter_equal,addr iter0,addr iter1
			.if eax==0
				invoke gtk_source_buffer_iter_has_context_class,buffer,addr iter,addr context_class_comment		; هل بداية السطر داخل تعليق متعدد الاسطر؟
				.if eax  
					lea r8,context_class_comment
				.else
					invoke gtk_source_buffer_iter_has_context_class,buffer,addr iter,addr context_class_string ; هل بداية السطر داخل نص متعدد الاسطر؟
					lea r8,context_class_string
				.endif
				.if eax
					mov cls,r8
					invoke gtk_source_buffer_iter_forward_to_context_class_toggle,buffer,addr iter,cls; هنا قصدت استخدام iter للقفز إلى النقطة التي يكون فيها نهاية التعليق/النص
					invoke gtk_text_iter_compare,addr iter,addr iter1
					.if sdword ptr eax < 0; السطر ليس كله تعليق / نص  
					   	XOR RAX,RAX
					.endif
				.endif
				.if eax==0
					invoke gtk_text_buffer_get_text,buffer,addr iter,addr iter1,0	
					mov LText,rax
					.if byte ptr [rax]!=0
						mov r10,[rbx].OFile.FoldList
	
						.if r10 == 1	; --Start Based Indent ----------------------------
							mov skip,0
							.if in_cont != 0                       ; استمرار للسطر السابق
								mov skip,1
							.elseif qword ptr [rbx].OFile.skip_regex != 0
								invoke g_regex_match,[rbx].OFile.skip_regex,LText,0,0
								.if eax != 0
									mov skip,1                     ; معالج مسبق
								.endif
							.endif
							.if skip == 0
								get_line_indent(LText,[rbx].OFile.tab_mode,[rbx].OFile.allow_mixed,tab_width,addr iter,buffer)
								mov indent,eax
							.else
								mov indent,65535
							.endif
							.if indent != 65535 && indent != -1
								movsxd rax, indent
								set_mark_at(buffer,addr iter0,addr cat_indent,1,rax)
							.endif
							.if qword ptr [rbx].OFile.cont_regex != 0
								.if skip != 0 || indent != 65535   ; سطر التعليق لا يُكمَل برمز استمرار
									invoke g_regex_match,[rbx].OFile.cont_regex,LText,0,0
									.if eax != 0
										mov next_cont,1
									.endif
								.endif
							.endif
							
						.else	;	end Based Indent -----------------------------------
							mov r11,[rbx].OFile.source_view
							folding_processing_TextEx(buffer,line,addr iter,LText,r10,addr iter,R11)
						.endif
					.endif
					invoke g_free,LText
				.endif
			.endif
			invoke gtk_text_iter_assign,addr iter2,addr iter0
			invoke gtk_text_iter_forward_line,addr iter2
			invoke gtk_text_iter_get_line,addr iter2
			.if eax != line                                  ; يوجد سطر تالٍ (حتى لو كان فارغاً أخيراً)
				mov nl,eax
				get_mark_at(buffer,addr iter2,addr cat_cont)
				xor ecx,ecx
				.if rax != 0
					inc ecx
				.endif
				.if ecx != next_cont                         ; تغيّرت الحالة
					set_mark_at(buffer,addr iter2,addr cat_cont,next_cont,1)
					mov eax,nl
					.if sdword ptr eax > line2
						mov line2,eax                        ; أعالج السطر التالي أيضاً
					.endif
				.endif
			.endif
			inc line
			mov eax,line
			.if sdword ptr eax <= line2
				jmp @B
			.endif
		xor rax,rax
	.endp		
	.proc On_Buffer_Highlight_Updated77 uses rbx, buffer:gpointer,_start_Iter:gpointer,_end_Iter:gpointer,user_data:gpointer
		local line:gint, line2:gint,indent:sdword, tab_width:dword
		local iter:GtkTextIter, iter1:GtkTextIter, LText:gpointer
		local cls:qword,iter0:GtkTextIter, iter2:GtkTextIter, nl:sdword
		.shadow
		mov rbx,user_data                          
		invoke gtk_source_view_get_tab_width,[rbx].OFile.source_view
		mov tab_width,eax
		gtk_text_iter_get_line(_end_Iter)
		mov line2,eax
		gtk_text_iter_get_line(_start_Iter)
		mov line,eax
		
	@@:
			invoke gtk_text_buffer_get_iter_at_line,buffer,addr iter,line
			remove_fold_marks_at_line(buffer,line)
			invoke gtk_text_iter_assign,addr iter1,addr iter
			invoke gtk_text_iter_ends_line,addr iter1
			.if eax==0
				invoke gtk_text_iter_forward_to_line_end,addr iter1
				invoke gtk_source_buffer_iter_has_context_class,buffer,addr iter,addr context_class_comment		; هل بداية السطر داخل تعليق متعدد الاسطر؟
				.if eax  
					lea r8,context_class_comment
				.else
					invoke gtk_source_buffer_iter_has_context_class,buffer,addr iter,addr context_class_string ; هل بداية السطر داخل نص متعدد الاسطر؟
					lea r8,context_class_string
				.endif
				.if eax
					mov cls,r8
					invoke gtk_source_buffer_iter_forward_to_context_class_toggle,buffer,addr iter,cls; هنا قصدت استخدام iter للقفز إلى النقطة التي يكون فيها نهاية التعليق/النص
					invoke gtk_text_iter_compare,addr iter,addr iter1
					.if sdword ptr eax < 0; السطر ليس كله تعليق / نص  
					   	XOR RAX,RAX
					.endif
				.endif
				.if eax==0
					invoke gtk_text_buffer_get_text,buffer,addr iter,addr iter1,0	
					mov LText,rax
					.if byte ptr [rax]!=0
						mov r10,[rbx].OFile.FoldList
						.if r10 == 1
							get_line_indent(LText,[rbx].OFile.tab_mode,[rbx].OFile.allow_mixed,tab_width,addr iter,buffer)
							mov indent,eax
							;هنا نعالج الطي حسب المسافة البادئة
						.else
							mov r11,[rbx].OFile.source_view
							folding_processing_TextEx(buffer,line,addr iter,LText,r10,addr iter,R11)
						.endif
					.endif
					invoke g_free,LText
				.endif
			.endif
			inc line
			mov eax,line
			.if sdword ptr eax <= line2
				jmp @B
			.endif
		xor rax,rax
	.endp		
	.proc key_press 
		xor eax,eax
	.endp 

	.proc buffer_insert_text_AFTER uses rbx rbp r12 r13 r14 r15 ,buffer:gpointer,location_start:gpointer,text:gpointer,user_data:gpointer
		local line			 
		local Nline			 
	.shadow
		xor rax,rax
		ret
		gtk_text_iter_get_line(location_start)
		mov line,eax
		mov Nline,0
		mov r14,text
		@@:
		.if byte ptr [r14] 
			.if byte ptr [r14] ==0ah
				inc Nline
			.endif	
			inc r14	
			jmp @B
		.endif
		mov eax, line
		mov dirty_l2, eax
		sub eax, Nline    
		mov dirty_l1, eax
		;printf("buffer_insert_text_AFTER,line=%d,Nline=%d ,dirty_l1=%d,dirty_l2=%d\n",line,Nline,dirty_l1,dirty_l2)
		@@:
		;folding_processing_Text(buffer,line,user_data)
		.if Nline
			dec Nline
			dec line
			jmp @B
		.endif
		xor rax,rax
	.endp
	.proc button_press  uses r12 ,widget:gpointer,event:gpointer,user_data:gpointer
		local status:gpointer
		local x:gpointer
		local y:gpointer
		local iter:GtkTextIter
		local iter_start:GtkTextIter
		local iter_end:GtkTextIter
		local visible_rect:_GdkRectangle
		local event_time:gint
		local mystring:gpointer

	.shadow
		
		mov r12,event
		assume r12:ptr GdkEventButton
		.if [r12].GdkEventButton.button != 3
			xor rax,rax
			ret
		.endif

		movsd xmm0,[r12].GdkEventButton.x
		movsd xmm1,[r12].GdkEventButton.y
		cvtsd2si rdx,xmm0
		cvtsd2si rcx,xmm1
		mov x,rdx
		mov y,rcx
	;	mov eax,[r12].GdkEventButton.time
	;	mov event_time,eax
		
		invoke gtk_text_view_get_visible_rect,widget,addr visible_rect
		lea r12,visible_rect
		assume r12:ptr _GdkRectangle
		mov rdx,y
		add edx,[r12]._GdkRectangle.y
		mov y,rdx
		assume r12:nothing

		invoke gtk_text_view_get_iter_at_location,widget,addr iter,x,y
		invoke gtk_text_view_get_iter_at_location,widget,addr iter_start,x,y
		invoke gtk_text_view_get_iter_at_location,widget,addr iter_end,x,y

		invoke gtk_text_iter_inside_word,addr iter
		.if rax
			@@:
			invoke gtk_text_iter_backward_word_start,addr iter_start
			invoke gtk_text_iter_backward_char,addr iter_start
			invoke gtk_text_iter_get_char,addr iter_start
			.if rax == "_"
				jmp @B
			.endif
			invoke gtk_text_iter_forward_char,addr iter_start
			
			@@:
			invoke gtk_text_iter_forward_word_end,addr iter_end
			invoke gtk_text_iter_get_char,addr iter_end
			.if rax == "_"
				jmp @B
			.endif

			invoke gtk_text_iter_get_text,addr iter_start,addr iter_end
			mov mystring,rax

			invoke g_signal_connect_data,widget,CStr("populate-popup"),addr append_menu,mystring,0,0         
		.else
			invoke gtk_text_iter_forward_word_end,addr iter_end
			invoke gtk_text_iter_get_text,addr iter_start,addr iter_end
		.endif
		
		xor eax,eax
	.endp
	.proc append_menu , textview:gpointer,popup:gpointer,user_data:gpointer
		local menu:gpointer
	.shadow

		.if menu_mystring != 0			;to avoid append a lot of strings to context menu
			invoke gtk_container_remove,popup,menu_mystring
		.endif
		
		invoke gtk_menu_item_new_with_label,user_data
		mov menu_mystring,rax
		invoke gtk_widget_show,menu_mystring
		invoke gtk_menu_shell_append,popup,menu_mystring
		invoke g_signal_connect_data,menu_mystring,CStr("activate"),addr insert_proto,user_data,0,G_CONNECT_AFTER
		
		xor eax,eax
	.endp
	.proc insert_proto  uses r12 r13, menuitem:gpointer,user_data:gpointer
		local pfname :gpointer
		local error:GError
		local p_input:gpointer
		local sz_input:dword
		local buffer:gpointer
		local iter:GtkTextIter
		local iter_start:GtkTextIter
		local iter_end:GtkTextIter
		local miter:GtkTextIter
		local miter1:GtkTextIter
		local string:gpointer
	.shadow

		mov pfname,rv(g_build_filename,firstworkingdir,CStr("proto.inc"),0)
		
		mov error,0
		invoke g_file_test,pfname,G_FILE_TEST_EXISTS
		.if rax == FALSE
			invoke g_file_set_contents,pfname,addr some_comment,sizeof some_comment-1,addr error
		.endif

		mov error,0
		invoke g_file_get_contents,pfname,addr p_input,addr sz_input,addr error	;try to open file
		.if eax == FALSE
			mov rax,error
			assume rax:GError
			invoke g_printf,CStr("%s",10),[rax].message
			assume rax:nothing
			invoke g_free,pfname
			mov rax,-1
			ret
		.endif
		
		invoke gtk_text_buffer_new,0
		mov buffer,rax
		invoke gtk_text_buffer_set_text,buffer,p_input,sz_input
		invoke gtk_text_buffer_get_start_iter,buffer,addr iter_start
		invoke gtk_text_buffer_get_end_iter,buffer,addr iter_end
		invoke gtk_text_iter_forward_search,addr iter_start,user_data,0,addr miter,addr miter1,addr iter_end
		.if rax
			;invoke g_printf,CStr("%s exist in proto.inc",10),user_data
			invoke g_free,pfname
			invoke g_object_unref,buffer
			mov rax,-1
			ret
		.endif
		invoke g_strdup_printf,CStr("%s proto :vararg",10),user_data
		mov string,rax
		invoke gtk_text_buffer_insert,buffer,addr iter_end,string,-1
		invoke gtk_text_buffer_get_start_iter,buffer,addr iter_start
		invoke gtk_text_buffer_get_end_iter,buffer,addr iter_end
		invoke gtk_text_buffer_get_text,buffer,addr iter_start,addr iter_end,0
		
		mov error,0
		invoke g_file_set_contents,pfname,rax,-1,addr error

		.if eax == FALSE
			mov rax,error
			assume rax:GError
			invoke g_printf,CStr("%s",10),[rax].message
			assume rax:nothing
			invoke g_free,pfname
			invoke g_free,string
			invoke g_object_unref,buffer
			mov rax,-1
			ret
		.endif

		invoke g_free,pfname
		invoke g_free,string
		invoke g_object_unref,buffer
	.endp
fold_pending equ 4
; ---------------------------------------------------------------------------
.proc fold_place_pending_start uses rbx rsi rdi buffer:gpointer, start_line:guint, kind_str:qword
    local pending_cat:gpointer
    .shadow
        mov pending_cat, rv(g_strconcat, str$("#"), kind_str, 0)
        .if pending_cat != 0
            invoke place_mark_S, buffer, start_line, pending_cat, fold_pending
            invoke g_free, pending_cat
        .endif
        ret
.endp
.proc fold_place_pending_end uses rbx rsi rdi buffer:gpointer, end_line:guint, kind_str:qword
    local pending_end_cat:gpointer
    .shadow
        mov pending_end_cat, rv(g_strconcat, str$("="), kind_str, 0)
        .if pending_end_cat != 0
            invoke place_mark_S, buffer, end_line, pending_end_cat, fold_pending
            invoke g_free, pending_end_cat
        .endif
        ret
.endp
.proc fold_resolve_pending_end uses rbx rsi rdi, buffer:gpointer, end_line:guint, kind_str:qword
    local search_iter:GtkTextIter
    local rem_end_iter:GtkTextIter
    local start_line:guint
    local pending_cat:gpointer
    local final_start_cat:gpointer
    local final_end_cat:gpointer
    local found_flag:gint
    .shadow
        mov found_flag, 0
        mov pending_cat, rv(g_strconcat, str$("#"), kind_str, 0)
        .if pending_cat == 0
            xor eax, eax
            ret
        .endif
        invoke gtk_text_buffer_get_iter_at_line, buffer, addr search_iter, end_line
        invoke gtk_source_buffer_backward_iter_to_source_mark, buffer, addr search_iter, pending_cat
        .if rax != 0
            invoke gtk_text_iter_get_line, addr search_iter
            mov start_line, eax
            invoke gtk_text_iter_copy, addr search_iter
            mov rbx, rax
            .if rbx != 0
                invoke gtk_source_buffer_remove_source_marks, buffer, addr search_iter, rbx, pending_cat
                invoke gtk_text_iter_free, rbx
            .endif
            mov final_start_cat, rv(g_strconcat, str$("-"), kind_str, 0)
            mov final_end_cat,   rv(g_strconcat, str$("."), kind_str, 0)
            .if final_start_cat != 0 && final_end_cat != 0
                invoke place_mark_S, buffer, start_line, final_start_cat, fold_minus
                invoke place_mark_S, buffer, end_line,   final_end_cat,   fold_end
                mov found_flag, 1
            .endif
            .if final_start_cat != 0
                invoke g_free, final_start_cat
            .endif
            .if final_end_cat != 0
                invoke g_free, final_end_cat
            .endif
        .endif
        invoke g_free, pending_cat
        mov eax, found_flag
        ret
.endp
.proc fold_resolve_pending_start uses rbx rsi rdi, buffer:gpointer, start_line:guint, kind_str:qword
    local search_iter:GtkTextIter
    local end_iter_after:GtkTextIter
    local found_end_line:guint
    local pending_end_cat:gpointer
    local final_start_cat:gpointer
    local final_end_cat:gpointer
    local found_flag:gint
    .shadow
        mov found_flag, 0
        mov pending_end_cat, rv(g_strconcat, str$("="), kind_str, 0)
        .if pending_end_cat == 0
            xor eax, eax
            ret
        .endif
        invoke gtk_text_buffer_get_iter_at_line, buffer, addr search_iter, start_line
        invoke gtk_source_buffer_forward_iter_to_source_mark, buffer, addr search_iter, pending_end_cat
        .if rax != 0
            invoke gtk_text_iter_get_line, addr search_iter
            mov found_end_line, eax
            invoke gtk_text_iter_copy, addr search_iter
            mov rbx, rax
            .if rbx != 0
                invoke gtk_text_iter_forward_char, rbx
                invoke gtk_source_buffer_remove_source_marks, buffer, addr search_iter, rbx, pending_end_cat
                invoke gtk_text_iter_free, rbx
            .endif
            mov final_start_cat, rv(g_strconcat, str$("-"), kind_str, 0)
            mov final_end_cat,   rv(g_strconcat, str$("."), kind_str, 0)
            .if final_start_cat != 0 && final_end_cat != 0
                invoke place_mark_S, buffer, start_line,     final_start_cat, fold_minus
                invoke place_mark_S, buffer, found_end_line, final_end_cat,   fold_end
                mov found_flag, 1
            .endif

            .if final_start_cat != 0
                invoke g_free, final_start_cat
            .endif
            .if final_end_cat != 0
                invoke g_free, final_end_cat
            .endif
        .endif
        invoke g_free, pending_end_cat
        mov eax, found_flag
        ret
.endp

