; Drag and drop inside the project tree: move a file or a folder into a folder
	.DATA
		TreeView_DnD_Name		db		"LASM_TREE_ROW",0
		align 8
		TreeView_DnD_Entry		gpointer offset TreeView_DnD_Name	; GtkTargetEntry
								dd		2, 0						; GTK_TARGET_SAME_WIDGET, info
		TreeView_DnD_Src		gpointer 0		; OFile* or ODirsSt*
		TreeView_DnD_SrcType	gpointer 0		; "F" or "D"
		TreeView_DnD_DstPath	gpointer 0		; GtkTreePath* of the target row
		TreeView_DnD_DstID		gint	0		; 0 = project root
	.CODE
	gtk_drag_finish		proto :gpointer, :dword, :dword, :dword
	TreeView_DnD_Move	proto :gpointer
	TreeView_DnD_Refresh	proto :gpointer
	TreeView_DnD_On_Motion	proto :gpointer, :gpointer, :gint, :gint, :dword, :gpointer
	TreeView_DnD_On_Drop	proto :gpointer, :gpointer, :gint, :gint, :dword, :gpointer
	TreeView_Show_Current_Project	proto
	TreeView_Clear		proto

	.proc TreeView_DnD_Init , pTree:gpointer
	.shadow
		invoke gtk_tree_view_enable_model_drag_source,pTree,256,addr TreeView_DnD_Entry,1,4	; button 1, GDK_ACTION_MOVE
		invoke gtk_tree_view_enable_model_drag_dest,pTree,addr TreeView_DnD_Entry,1,4
		invoke g_signal_connect_data,pTree,str$("drag-motion"),addr TreeView_DnD_On_Motion,0,0,0
		invoke g_signal_connect_data,pTree,str$("drag-drop"),addr TreeView_DnD_On_Drop,0,0,0
	.endp

	; returns 1 if the selected row may be dropped on the row at (x,y)
	.proc TreeView_DnD_Check uses rbx r12 , pTree:gpointer, x:gint, y:gint
		local lModel:gpointer
		local lIter:GtkTreeIter
		local lPos:gint
		local lType:gpointer
		local lData:gpointer
	.shadow
		.if TreeView_DnD_DstPath
			invoke gtk_tree_path_free,TreeView_DnD_DstPath
			mov TreeView_DnD_DstPath,0
		.endif
		;---------- source = selected row
		invoke gtk_tree_selection_get_selected,TreeView_Selection,addr lModel,addr lIter
		.if eax==0
			jmp @@no
		.endif
		invoke gtk_tree_model_get,lModel,addr lIter,TreeView_TYPE_COLUMN,addr lType,TreeView_DATA_COLUMN,addr lData,-1
		mov rax,lType
		.if byte ptr [rax]=="P"
			jmp @@no
		.endif
		m2m TreeView_DnD_SrcType,lType
		m2m TreeView_DnD_Src,lData
		;---------- target = project or folder
		invoke gtk_tree_view_get_dest_row_at_pos,pTree,x,y,addr TreeView_DnD_DstPath,addr lPos
		.if eax==0
			jmp @@no
		.endif
		invoke gtk_tree_model_get_iter,lModel,addr lIter,TreeView_DnD_DstPath
		invoke gtk_tree_model_get,lModel,addr lIter,TreeView_TYPE_COLUMN,addr lType,TreeView_DATA_COLUMN,addr lData,-1
		mov rax,lType
		.if byte ptr [rax]=="F"
			jmp @@no
		.elseif byte ptr [rax]=="P"
			mov TreeView_DnD_DstID,0
		.else
			mov rax,lData
			m2m TreeView_DnD_DstID,[rax].ODirsSt.ID
		.endif
		;---------- already there, or a folder into itself / its own children
		mov rbx,TreeView_DnD_Src
		mov rax,TreeView_DnD_SrcType
		.if byte ptr [rax]=="F"
			movzx eax,[rbx].OFile.DirID
			.if eax==TreeView_DnD_DstID
				jmp @@no
			.endif
		.else
			mov eax,[rbx].ODirsSt.Dir
			.if eax==TreeView_DnD_DstID
				jmp @@no
			.endif
			mov r12d,TreeView_DnD_DstID
			.while r12d
				.if r12d==[rbx].ODirsSt.ID
					jmp @@no
				.endif
				invoke FindDirByID,r12d
				.break .if !rax
				mov r12d,[rax].ODirsSt.Dir
			.endw
		.endif
		mov eax,1
		ret
	@@no:
		xor eax,eax
	.endp

	gdk_drag_status		proto :gpointer, :dword, :dword
	.proc TreeView_DnD_On_Motion , pTree:gpointer, context:gpointer, x:gint, y:gint, time_:dword, udata:gpointer
	.shadow
		.if rv(TreeView_DnD_Check,pTree,x,y)
			invoke gtk_tree_view_set_drag_dest_row,pTree,TreeView_DnD_DstPath,2	; INTO_OR_BEFORE
			invoke gdk_drag_status,context,4,time_
		.else
			invoke gtk_tree_view_set_drag_dest_row,pTree,0,2
			invoke gdk_drag_status,context,0,time_
		.endif
		mov rax,1
	.endp

	.proc TreeView_DnD_On_Drop , pTree:gpointer, context:gpointer, x:gint, y:gint, time_:dword, udata:gpointer
		local lDone:gint
	.shadow
		mov lDone,0
		.if rv(TreeView_DnD_Check,pTree,x,y)
			invoke TreeView_DnD_Move,pTree
			mov lDone,eax
		.endif
		invoke gtk_drag_finish,context,lDone,0,time_
		mov rax,1
	.endp

	; moves on disk first, then updates and saves the project
	.proc TreeView_DnD_Move uses rbx , pTree:gpointer
		local lName:gpointer
		local lOld:gpointer
		local lNew:gpointer
		local lDstDir:gpointer
		local lOk:gint
	.shadow
		mov lOk,0
		mov rbx,TreeView_DnD_Src
		mov rax,TreeView_DnD_SrcType
		.if byte ptr [rax]=="F"
			.if [rbx].OFile.Path
				msgbox "This file is outside the project folder and cannot be moved"
				xor eax,eax
				ret
			.endif
			m2m lName,[rbx].OFile.FileName
		.else
			m2m lName,[rbx].ODirsSt._Name
		.endif
		.if rv(g_strrstr,lName,"/")
			msgbox "{%s} contains a path and cannot be moved" , lName
			xor eax,eax
			ret
		.endif
		mov rax,TreeView_DnD_SrcType
		.if byte ptr [rax]=="F"
			mov lOld,rv(GetDirsStr,rbx)
		.else
			mov lOld,rv(GetDirsStrForDirById,[rbx].ODirsSt.ID)
		.endif
		mov lDstDir,rv(GetDirsStrForDirById,TreeView_DnD_DstID)
		mov lNew,rv(g_build_filename,lDstDir,lName,0)
		; the project may list folders that are missing on disk: create them
		invoke g_mkdir_with_parents,lDstDir,1EDh		; 0755
		mov rax,TreeView_DnD_SrcType
		.if byte ptr [rax]=="D"
			invoke g_mkdir_with_parents,lOld,1EDh
		.endif
		; rename() silently replaces an existing file, so test first
		.if rv(g_file_test,lNew,16)		; G_FILE_TEST_EXISTS
			msgbox "{%s} already exists" , lNew
		.else
			invoke g_file_test,lOld,16
			.if eax==0
				msgbox "{%s} not found on disk" , lOld
			.else
			; no rv() in .elseif: the macro would emit the call inside the branch above
			invoke g_rename,lOld,lNew
			.if eax
				msgbox "cannot move to {%s}" , lNew
			.else
				mov lOk,1
			.endif
			.endif
		.endif
		invoke g_free,lOld
		invoke g_free,lNew
		invoke g_free,lDstDir
		.if lOk
			mov rax,TreeView_DnD_SrcType
			.if byte ptr [rax]=="F"
				mov eax,TreeView_DnD_DstID
				mov [rbx].OFile.DirID,ax
			.else
				m2m [rbx].ODirsSt.Dir,TreeView_DnD_DstID
			.endif
			invoke Projects_Save_Current_Project
			invoke TreeView_DnD_Refresh,pTree
		.endif
		mov eax,lOk
	.endp

	; rebuild the tree, keeping the expanded folders (ODirsSt.NDirs holds the flag)
	.proc TreeView_DnD_Refresh uses rbx r12 , pTree:gpointer
		local lPath:gpointer
	.shadow
		xor r12,r12
		.while r12d < Current_Prj_NDirs
			mov rax,Current_Prj_ODirs
			mov rbx,[rax+r12*8]
			mov lPath,rv(gtk_tree_model_get_path,WProjectTreeStore,addr [rbx].ODirsSt._Iter)
			mov [rbx].ODirsSt.NDirs,rvI4(gtk_tree_view_row_expanded,pTree,lPath)
			invoke gtk_tree_path_free,lPath
			inc r12d
		.endw
		invoke TreeView_Clear
		invoke TreeView_Show_Current_Project
		; open the project node and the target folder
		mov lPath,rv(gtk_tree_model_get_path,WProjectTreeStore,addr TreeView_Project_Iter)
		invoke gtk_tree_view_expand_row,pTree,lPath,0
		invoke gtk_tree_path_free,lPath
		xor r12,r12
		.while r12d < Current_Prj_NDirs
			mov rax,Current_Prj_ODirs
			mov rbx,[rax+r12*8]
			mov eax,[rbx].ODirsSt.ID
			.if [rbx].ODirsSt.NDirs || eax==TreeView_DnD_DstID
				mov lPath,rv(gtk_tree_model_get_path,WProjectTreeStore,addr [rbx].ODirsSt._Iter)
				invoke gtk_tree_view_expand_to_path,pTree,lPath
				invoke gtk_tree_path_free,lPath
			.endif
			inc r12d
		.endw
	.endp
