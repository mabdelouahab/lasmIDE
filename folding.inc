	CAIRO_FORMAT_ARGB32    = 0
	fold_plus   equ 0
	fold_minus  equ 1
	fold_vert   equ 2
	fold_end    equ 3
	.proto g_slist_free
.data
    __rcol  				REAL8    	1.0
    __rcolC 				REAL8    	0.0
	folding_Attribute_Plus	gpointer	0
	folding_Attribute_Minus	gpointer	0
	folding_Attribute_End	gpointer	0
	folding_Attribute_Vert	gpointer	0   
	Notebook_Get_Current_Viewer proto
	Notebook_Get_Viewer_From_Buffer proto :gpointer
	;include Cfolding.inc

	cat_indent db "indent",0
	cat_cont   db "indent-cont",0
	key_depth  db "depth",0

	folding_tmp___first_word 	db 	256	dup(0)
	folding_tmp___second_word 	db 	256	dup(0)
	folding_tmp___Curly_Bracket	db 	256	dup(0)
.code
	; get_mark_at: أول علامة من _category عند iter تماماً، أو 0

	.ProC get_fold_minus_pixbuf  
		local lsurface:gpointer
		local lcr:gpointer
		local __w
		local __h
		local _w2:REAL8
		local _h2:REAL8

		mov __w, 24
		mov __h, 24
		mov lsurface,rv(cairo_image_surface_create,CAIRO_FORMAT_ARGB32,__w,__h)
		mov lcr,rv(cairo_create,lsurface) 
		invoke cairo_set_source_rgb,lcr,__rcol,__rcolC,__rcol
		    fild __w
		    fsub FP8(8.0)
		    fstp _w2
		    fild __h
		    fsub FP8(8.0)
		    fstp _h2   
		invoke cairo_rectangle,lcr, FP8(4.0),FP8(4.0),_w2,_h2
	   ; invoke cairo_fill,lcr
		
	  ;  invoke cairo_set_source_rgb,lcr,__rcolC,__rcolC,__rcolC
		    finit
		    fild __w
		    fdiv FP8(5.0) 
		    fstp _w2
		    fild __h
		    fdiv FP8(2.0) 
		    fstp _h2
		invoke cairo_move_to ,lcr,_w2,_h2
		    fild __w
		    fmul FP8(0.8) 
		    fstp _w2
		invoke cairo_line_to ,lcr,_w2,_h2
		invoke cairo_stroke,lcr
		             
		invoke gdk_pixbuf_get_from_surface,lsurface,0,0,__w,__h
	.endp 
	.proc get_fold_plus_pixbuf  
		local lsurface:gpointer
		local __w
		local __h
		local _w2:REAL8
		local _h2:REAL8
		local lcr:gpointer

		mov __w, 24
		mov __h, 24
		mov lsurface,rv(cairo_image_surface_create,CAIRO_FORMAT_ARGB32,__w,__h)
		mov lcr,rv(cairo_create,lsurface) 
		invoke cairo_set_source_rgb,lcr ,__rcol,__rcolC,__rcol
		    fild __w
		    fsub FP8(8.0)
		    fstp _w2
		    fild __h
		    fsub FP8(8.0)
		    fstp _h2   
		invoke cairo_rectangle,lcr, FP8(4.0),FP8(4.0),_w2,_h2
	   ; invoke cairo_fill,lcr
		
	  ;  invoke cairo_set_source_rgb,lcr,__rcolC,__rcolC,__rcolC;
		    finit
		    fild __w
		    fdiv FP8(5.0) 
		    fstp _w2
		    fild __h
		    fdiv FP8(2.0) 
		    fstp _h2
		invoke cairo_move_to ,lcr,_w2,_h2
		    fild __w
		    fmul FP8(0.8) 
		    fstp _w2
		invoke cairo_line_to ,lcr,_w2,_h2
		invoke cairo_stroke,lcr

		    finit
		    fild __w
		    fdiv FP8(2.0) 
		    fstp _w2
		    fild __h
		    fdiv FP8(5.0) 
		    fstp _h2
		invoke cairo_move_to ,lcr,_w2,_h2
		    fild __h
		    fmul FP8(0.8) 
		    fstp _h2
		invoke cairo_line_to ,lcr,_w2,_h2
		invoke cairo_stroke,lcr
		                              
		invoke gdk_pixbuf_get_from_surface,lsurface,0,0,__w,__h
    
	.endp 
	.proc get_fold_vert_pixbuf  
		local lsurface:gpointer
		local __w
		local __h
		local _w2:REAL8
		local lcr:gpointer
		local _h2:REAL8
		mov __w, 24
		mov __h, 24
		mov lsurface,rv(cairo_image_surface_create,CAIRO_FORMAT_ARGB32,__w,__h)
		mov lcr,rv(cairo_create,lsurface) 
		invoke cairo_set_source_rgb,lcr,__rcol,__rcolC,__rcol    
		    finit
		    fild __w
		    fdiv FP8(2.0) 
		    fstp _w2
		    fild __h
		    fstp _h2
		invoke cairo_move_to ,lcr,_w2,FP8(0.0);__rcolC
		invoke cairo_line_to ,lcr,_w2,_h2
		invoke cairo_stroke,lcr                              
		invoke gdk_pixbuf_get_from_surface,lsurface,0,0,__w,__h
	.endp 
	.proc get_fold_end_pixbuf  
		local lsurface:gpointer
		local __w
		local __h
		local _w2:REAL8
		local lcr:gpointer
		local _h2:REAL8
		mov __w, 24
		mov __h, 24
		mov lsurface,rv(cairo_image_surface_create,CAIRO_FORMAT_ARGB32,__w,__h)
		mov lcr,rv(cairo_create,lsurface) 
		invoke cairo_set_source_rgb,lcr,__rcol,__rcolC,__rcol 
		    finit
		    fild __w
		    fdiv FP8(2.0) 
		    fstp _w2
		invoke cairo_move_to ,lcr,_w2,__rcolC
		    fild __w
		    fdiv FP8(2.0) 
		    fstp _w2
		    fild __h
		    fdiv FP8(2.0) 
		    fstp _h2
		invoke cairo_line_to ,lcr,_w2,_h2
		    fild __w
		    fstp _w2
		invoke cairo_line_to ,lcr,_w2,_h2
		invoke cairo_stroke,lcr     
		invoke gdk_pixbuf_get_from_surface,lsurface,0,0,__w,__h
	.endp 
	.proc place_mark , ltb:gpointer,lln:guint,lNmark:gint
		local __iter:GtkTextIter
	.shadow
 
		invoke gtk_text_buffer_get_iter_at_line,ltb,addr __iter,lln
		.if lNmark == fold_plus
		    invoke gtk_source_buffer_create_source_mark,ltb,0,"+",addr __iter
		    invoke gtk_text_mark_set_visible,rax,TRUE
		.elseif lNmark == fold_minus
		    invoke gtk_source_buffer_create_source_mark,ltb,0,"-",addr __iter
			invoke gtk_text_mark_set_visible,rax,TRUE
		.elseif lNmark == fold_vert
		    invoke gtk_source_buffer_create_source_mark,ltb,0,"|",addr __iter
			invoke gtk_text_mark_set_visible,rax,TRUE
		.elseif lNmark == fold_end
		    invoke gtk_source_buffer_create_source_mark,ltb,0,".",addr __iter
			invoke gtk_text_mark_set_visible,rax,TRUE
		.endif
	.endp 
	.proc place_mark_SEx , ltb:gpointer,lln:guint,l_S_mark:gpointer,lNmark:gint,Startiter:gpointer,lv:gpointer 
		local __iter:GtkTextIter
		local priority:gint	
	.shadow
		mov priority,-1
		mov lv,rv(Notebook_Get_Current_Viewer)
		.if rv( gtk_source_view_get_mark_attributes,lv,l_S_mark,0)==0
			.if folding_Attribute_Plus==0
				call Folding_Set_Attributes
			.endif
			.if lNmark == fold_plus
				invoke gtk_source_view_set_mark_attributes,lv,l_S_mark,folding_Attribute_Plus,0
			.elseif lNmark == fold_minus
				invoke gtk_source_view_set_mark_attributes,lv,l_S_mark,folding_Attribute_Minus,0
			.elseif lNmark == fold_vert
				invoke gtk_source_view_set_mark_attributes,lv,l_S_mark,folding_Attribute_Vert,0
			.elseif lNmark == fold_end
				invoke gtk_source_view_set_mark_attributes,lv,l_S_mark,folding_Attribute_End,0
			.endif
		.endif
		invoke gtk_text_buffer_get_iter_at_line,ltb,addr __iter,lln
		invoke gtk_source_buffer_create_source_mark,ltb,0,l_S_mark,Startiter
		invoke gtk_text_mark_set_visible,rax,TRUE
	.endp 
	.proc Folding_Set_Attributes  
		local lpixbuf:gpointer
		mov lpixbuf     ,rv(get_fold_plus_pixbuf)
		mov folding_Attribute_Plus  ,rv(gtk_source_mark_attributes_new)
		invoke gtk_source_mark_attributes_set_pixbuf,folding_Attribute_Plus,lpixbuf

		mov lpixbuf     ,rv(get_fold_minus_pixbuf)
		mov folding_Attribute_Minus  ,rv(gtk_source_mark_attributes_new)
		invoke gtk_source_mark_attributes_set_pixbuf,folding_Attribute_Minus,lpixbuf

	  
		mov lpixbuf     ,rv(get_fold_end_pixbuf)
		mov folding_Attribute_End  ,rv(gtk_source_mark_attributes_new)
		invoke gtk_source_mark_attributes_set_pixbuf,folding_Attribute_End,lpixbuf

		mov lpixbuf     ,rv(get_fold_vert_pixbuf)
		mov folding_Attribute_Vert  ,rv(gtk_source_mark_attributes_new)
		invoke gtk_source_mark_attributes_set_pixbuf,folding_Attribute_Vert,lpixbuf

	.endp 
	.proc create_marks , lv:gpointer
		local lpixbuf:gpointer
		local lmark_attr:gpointer
		;local lv:gpointer
	.shadow
		call Folding_Set_Attributes
		invoke gtk_source_view_set_mark_attributes,lv,str$("+"),folding_Attribute_Plus,0
		invoke gtk_source_view_set_mark_attributes,lv,"-",folding_Attribute_Minus,0
		invoke gtk_source_view_set_mark_attributes,lv,".",folding_Attribute_End,0
		invoke gtk_source_view_set_mark_attributes,lv,"|",folding_Attribute_Vert,0
		
		mov r12,rv(gtk_source_mark_attributes_new	)				
		invoke gtk_source_view_set_mark_attributes,lv, addr cat_indent, r12, 0
		invoke gtk_source_view_set_mark_attributes, lv,addr cat_cont,  r12, 0	
	   invoke g_object_unref, r12
	.endp   
	
		.proc place_mark_S , ltb:gpointer,lln:guint,l_S_mark:gpointer,lNmark:gint
		local lv:gpointer
		local __iter:GtkTextIter
		local priority:gint	
	.shadow
		mov priority,-1
		mov lv,rv(Notebook_Get_Current_Viewer)
		.if rv( gtk_source_view_get_mark_attributes,lv,l_S_mark,0)==0
			.if folding_Attribute_Plus==0
				call Folding_Set_Attributes
			.endif
			.if lNmark == fold_plus
				invoke gtk_source_view_set_mark_attributes,lv,l_S_mark,folding_Attribute_Plus,0
			.elseif lNmark == fold_minus
				invoke gtk_source_view_set_mark_attributes,lv,l_S_mark,folding_Attribute_Minus,0
			.elseif lNmark == fold_vert
				invoke gtk_source_view_set_mark_attributes,lv,l_S_mark,folding_Attribute_Vert,0
			.elseif lNmark == fold_end
				invoke gtk_source_view_set_mark_attributes,lv,l_S_mark,folding_Attribute_End,0
			.endif
		.endif

		invoke gtk_text_buffer_get_iter_at_line,ltb,addr __iter,lln
		invoke gtk_source_buffer_create_source_mark,ltb,0,l_S_mark,addr __iter
		invoke gtk_text_mark_set_visible,rax,TRUE
	.endp 

	.proc on_line_mark_activated  uses r12 ,viewer:gpointer,liter:gpointer,event:gpointer,lbuffer:gpointer
		local ln:guint
		local luter:gpointer
		local lDuterP:gpointer
		local lDuterM:gpointer
		local startiter:_GtkTextIter 
		local enditer:_GtkTextIter
		local ln1:guint
		local plus:gpointer
		local ln_end:guint
		local marksSList:gpointer
		local __CatdStr:gpointer
		local __EndStr:gpointer
		local __DubStr:gpointer
		local __CatdBase:gpointer
	.shadow
		mov __CatdBase,0
		mov luter,rv(gtk_text_iter_copy,liter)
		mov lDuterP,rv(gtk_text_iter_copy,liter)
		mov lDuterM,rv(gtk_text_iter_copy,liter)
		invoke gtk_text_iter_get_line,liter
		mov ln,eax
		mov ln1,eax
		mov marksSList,rv( gtk_source_buffer_get_source_marks_at_iter,lbuffer,liter,0)
		.if marksSList
			 
			mov __CatdStr,rv(g_strdup,rv( gtk_source_mark_get_category,[rax]))
			mov __CatdBase,rax
			.if byte ptr [rax] == "-"
				inc __CatdStr
		 		mov __EndStr,rv(g_strconcat,str$("."),__CatdStr,0)
				invoke gtk_source_buffer_forward_iter_to_source_mark,lbuffer,luter,__EndStr
				.if rax
					invoke gtk_source_buffer_remove_source_marks,lbuffer,liter,liter,0
		 			mov __DubStr,rv(g_strconcat,str$("+"),__CatdStr,0)
		 			@@:
			 		.if rv( gtk_source_buffer_forward_iter_to_source_mark,lbuffer,lDuterP,__DubStr)
			 			.if rv(gtk_text_iter_compare,luter,lDuterP)==1
		 			 		invoke gtk_source_buffer_forward_iter_to_source_mark,lbuffer,luter,__EndStr
		 			 		jmp @B
		 			 	.endif
					.endif
					invoke g_free ,__DubStr			
					mov __DubStr,rv(g_strconcat,str$("-"),__CatdStr,0)
					@@:
			 		.if rv( gtk_source_buffer_forward_iter_to_source_mark,lbuffer,lDuterM,__DubStr)
			 			.if rv(gtk_text_iter_compare,luter,lDuterM)==1
		 			 		invoke gtk_source_buffer_forward_iter_to_source_mark,lbuffer,luter,__EndStr
		 			 		jmp @B
		 			 	.endif
					.endif
					invoke g_free ,__DubStr			
					invoke gtk_text_iter_get_line,luter
					mov ln_end,eax
					inc ln
					inc ln_end
					invoke gtk_text_buffer_get_iter_at_line,lbuffer,addr startiter,ln
					invoke gtk_text_buffer_get_iter_at_line,lbuffer,addr enditer,ln_end
					invoke gtk_text_buffer_apply_tag_by_name,lbuffer,"invisible",addr startiter,addr enditer
					invoke g_free ,__EndStr
			 		mov __EndStr,rv(g_strconcat,str$("+"),__CatdStr,0,0,0,0,0)
					place_mark_S(lbuffer,ln1,__EndStr,fold_plus)
				.endif
			 	invoke g_free ,__EndStr		
				

			.elseif byte ptr [rax] == "+"
				inc __CatdStr
		 		mov __EndStr,rv(g_strconcat,str$("."),__CatdStr,0,0,0,0,0)
				invoke gtk_source_buffer_remove_source_marks,lbuffer,liter,liter,0
				.if marksSList
					invoke gtk_source_buffer_forward_iter_to_source_mark,lbuffer,luter,__EndStr
		 			mov __DubStr,rv(g_strconcat,str$("-"),__CatdStr,0)
		 			@@:
			 		.if rv( gtk_source_buffer_forward_iter_to_source_mark,lbuffer,lDuterP,__DubStr)
			 			.if rv(gtk_text_iter_compare,luter,lDuterP)==1
		 			 		invoke gtk_source_buffer_forward_iter_to_source_mark,lbuffer,luter,__EndStr
		 			 		jmp @B
		 			 	.endif
					.endif
					invoke g_free ,__DubStr			
					mov __DubStr,rv(g_strconcat,str$("+"),__CatdStr,0)
					@@:
			 		.if rv( gtk_source_buffer_forward_iter_to_source_mark,lbuffer,lDuterM,__DubStr)
			 			.if rv(gtk_text_iter_compare,luter,lDuterM)==1
		 			 		invoke gtk_source_buffer_forward_iter_to_source_mark,lbuffer,luter,__EndStr
		 			 		jmp @B
		 			 	.endif
					.endif
					invoke g_free ,__DubStr			
					invoke gtk_text_iter_get_line,luter
					mov ln_end,eax
					inc ln
					inc ln_end

					invoke gtk_text_buffer_get_iter_at_line,lbuffer,addr startiter,ln
					invoke gtk_text_buffer_get_iter_at_line,lbuffer,addr enditer,ln_end
					invoke gtk_text_buffer_remove_tag_by_name,lbuffer,"invisible",addr startiter,addr enditer 		
					invoke g_free ,__EndStr
			 		mov __EndStr,rv(g_strconcat,str$("-"),__CatdStr,0,0,0,0,0)
					place_mark_S(lbuffer,ln1,__EndStr,fold_minus)
				.endif
				invoke g_free ,__EndStr
				
			.elseif byte ptr [rax] == "|"
		;;			invoke printf,str$(<"on_line_mark_activated line=[%d,,%s]",10>),ln,[rax]
			.elseif byte ptr [rax] == "."
		;;			invoke printf,str$(<"on_line_mark_activated line=%d,,%s",10>),ln,[rax]
			.endif

			.endif
		invoke g_free ,__CatdBase

		g_slist_free(marksSList)
		gtk_text_iter_free(luter)
		gtk_text_iter_free(lDuterP)
		gtk_text_iter_free(lDuterM)

	.endp 
	
	.proc folding_processing_TextEx, textbuffer:gpointer,_Line:gint,pBase:gpointer,pText:gpointer,pList:gpointer,_start_Iter:gpointer,_source_view:gpointer
		local tmp:GtkTextIter
		local rule:qword, minfo:qword, cat:qword
		local idx:dword, spos:gint, epos:gint, baseIdx:dword, kind:dword, found:dword
		.shadow
		mov found,0
		mov idx,0
		.if pList==0
		    jmp @@exit
		.endif
		invoke gtk_text_iter_get_line_index,pBase   ; ليست بداية السطر دائماً، انظر الملاحظة 2
		mov baseIdx,eax
		@@rule:
			mov rcx,pList
			mov eax,idx
			cmp eax,[rcx].FoldList.count
			jae @@exit
			imul eax,eax,sizeof FoldRule
			add rax,sizeof FoldList
			add rax,pList
			mov rule,rax
			mov rdx,rax
			invoke g_regex_match,[rdx].FoldRule.regex,pText,0,addr minfo
			.if eax
		@@m:
				invoke g_match_info_fetch_pos,minfo,0,addr spos,addr epos
				invoke gtk_text_iter_assign,addr tmp,pBase
				mov eax,baseIdx
				add eax,spos
				invoke gtk_text_iter_set_line_index,addr tmp,eax
				invoke gtk_source_buffer_iter_has_context_class,textbuffer,addr tmp,addr context_class_comment
				.if eax==0
				    invoke gtk_source_buffer_iter_has_context_class,textbuffer,addr tmp,addr context_class_string
				.endif
				.if eax==0
				    mov rdx,rule
				    mov rax,[rdx].FoldRule.category
				    mov cat,rax
				    mov eax,[rdx].FoldRule.kind
				    mov kind,eax
				    place_mark_SEx(textbuffer,_Line,cat,kind,_start_Iter,_source_view)
				    mov found,1
				.else
				    invoke g_match_info_next,minfo,0
				    test eax,eax
				    jnz @@m
				.endif
			.endif
			invoke g_match_info_free,minfo
			.if found
				jmp @@exit
			.endif
			inc idx
			jmp @@rule
		@@exit:
		xor rax,rax
	.endp	

	
	 .proc get_line_indent0, text:qword, support_tab:byte
		.if rdi == 0
		    mov eax, -1
		    ret
		.endif

		xor ecx, ecx        ; tabs = 0 
		xor edx, edx        ; spaces = 0
		mov rax, rdi        ; pointer to txt

		@@:
		    .if byte ptr [rax] == " "
		        inc edx
		    .elseif byte ptr [rax] == 09h
		        inc ecx
		    .else
		        jmp @F
		    .endif
		    inc rax          
		    jmp @B
		@@:
		.if byte ptr [rax] == 0 || byte ptr [rax] == 0ah || byte ptr [rax] == 0dh
		    mov eax, 65535
		    ret
		.endif
		.if (!sil && ecx > 0) || (edx > 0 && ecx > 0) || (edx >= 65535 || ecx > 32767)
		    mov eax, -1
		    ret
		.endif

		mov eax, ecx
		shl eax, 16
		or  eax, edx
		ret
	.endp
	
	enum IndentTabMode_RefuseTab,IndentTabMode_AllowTabs,IndentTabMode_TabsOnly
	; get_line_indent Win/Linux:
	; text (qword) - مؤشر بداية السطر
	; tab_mode (byte: IndentTabMode_RefuseTab=no tabs, IndentTabMode_AllowTabs=allow tabs, IndentTabMode_TabsOnly=tabs only)
	; allow_mixed (byte: FALSE=forbid mixing, TRUE=allow mixing)
	; tab_width (dword: 0=keep raw counts, >0=convert tabs to spaces using this width)
	.proc get_line_indent1 uses rbx r12 , text:qword, tab_mode:byte, allow_mixed:byte, tab_width:dword, _iter:qword, buffer:qword
	.shadow
		.if text == 0
		    mov eax, -1
		    ret
		.endif
		mov r12, _iter
		mov r8, text         ; r8 = مؤشر القراءة المتحرك في النص
		mov r9d, tab_width  ; r9d = tab_width
		xor r10d, r10d      ; r10d = عدد المسافات الخام (raw spaces)
		xor r11d, r11d      ; r11d = عدد القفزات الخام (raw tabs)
		xor ecx, ecx        ; ecx = العمود البصري المحسوب (visual column)
		@@:
		    mov al, byte ptr [r8]
		    .if al == " "
		        .if tab_mode == IndentTabMode_TabsOnly            ; وضع إجبارية القفز يرفض المسافات
		            mov eax, -1
		            ret
		        .endif
		        inc r10d
		        inc ecx
		    .elseif al == 09h
		        .if tab_mode == IndentTabMode_RefuseTab            ; وضع منع القفز يرفض \t
		            mov eax, -1
		            ret
		        .endif
		        inc r11d
		        .if r9d > 0             ; حساب العمود البصري: col = col + W - (col % W)
		            mov eax, ecx
		            xor edx, edx
		            div r9d             ; edx = col % W
		            mov eax, r9d
		            sub eax, edx        ; eax = W - (col % W)
		            add ecx, eax
		        .endif
		    .else
		        jmp @F
		    .endif
		    inc r8
		    jmp @B
		@@:
		.if al == 0 || al == 0ah || al == 0dh		; 1. التحقق من الأسطر الفارغة أو التي تحتوي على مسافات بيضاء فقط
		    mov eax, 65535
		    ret
		.endif
		.if !allow_mixed && r10d > 0 && r11d > 0		; 2. التحقق من شرط منع الخلط (إذا وجد الاثنان معاً)
		    mov eax, -1
		    ret
		.endif
		.if r9d > 0		; 3. إرجاع النتيجة حسب وضع tab_width
		    .if ecx >= 65535
		        mov eax, -1
		        ret
		    .endif
		    mov ebx, ecx		    ; حفظ العمق المحسوب بالمسافات الصافية
		.else
		    .if r10d >= 65535 || r11d > 32767
		        mov eax, -1
		        ret
		    .endif
		    mov ebx, r11d		    ; حفظ التنسيق المزدوج القديم (Tabs في الأعلى، Spaces في الأسفل)
		    shl ebx, 16
		    or  ebx, r10d
		.endif
		mov rax, r8
		sub rax, text  ; rax = عدد الأحرف الفعلية من بداية السطر
		invoke gtk_text_iter_forward_chars, r12, rax
		invoke gtk_source_buffer_iter_has_context_class, buffer, r12, addr context_class_comment
        .if eax != 0
        	mov eax, 65535            ; السطر يبدأ بتعليق
        .else
			mov eax,ebx
        .endif
		ret
	.endp
