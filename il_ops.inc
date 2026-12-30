diff --git a/Notebook.inc b/Notebook.inc
index 28bc417..c4e3c6d 100644
--- a/Notebook.inc
+++ b/Notebook.inc
@@ -695,7 +695,7 @@ include folding.inc
 			.endif
 		xor rax,rax
 	.endp		
-	.proc On_Buffer_Highlight_Updated77, buffer:gpointer,_start_Iter:gpointer,_end_Iter:gpointer,user_data:gpointer
+	.proc On_Buffer_Highlight_Updated77 uses rbx, buffer:gpointer,_start_Iter:gpointer,_end_Iter:gpointer,user_data:gpointer
 		local line:gint, line2:gint,indent:sdword, tab_width:dword
 		local iter:GtkTextIter, iter1:GtkTextIter, LText:gpointer
 		local cls:qword,iter0:GtkTextIter, iter2:GtkTextIter, nl:sdword
diff --git a/Projects.inc b/Projects.inc
index 6350a6c..b8e1cf8 100644
--- a/Projects.inc
+++ b/Projects.inc
@@ -395,7 +395,7 @@ OProject ENDS
 		RET
 	.endp	 
 
-	.proc Projects_Load_Project	,	pprojectFile:gpointer
+	.proc Projects_Load_Project uses r12	,	pprojectFile:gpointer
         local lKeyProject	:gpointer
         local lfiles:gpointer
         local lfile:gpointer
@@ -500,7 +500,7 @@ OProject ENDS
     	
 	.endp  
 	.proto g_strv_builder_new,g_strv_builder_addv,g_strv_builder_add,g_strv_builder_end,g_strv_builder_unref
-	.proc Projects_Insert_Dir0	,	lpDirStr:gpointer,	ParentId:gpointer
+	.proc Projects_Insert_Dir0 uses rbx	,	lpDirStr:gpointer,	ParentId:gpointer
 		local Dbuilder	:gpointer
 		local ODbuilder	:gpointer
 		local NewOdirr:gpointer
@@ -898,7 +898,7 @@ comment &	&
 		    	.endif		
 		.endif
 	.endp	 
-	.proc Projects_Create_New_Template_From_Current_Project	 
+	.proc Projects_Create_New_Template_From_Current_Project uses r12	 
 		local prjname:gpointer
 		local prjpath:gpointer
 		local FilesL:gpointer
diff --git a/TreeView.inc b/TreeView.inc
index 2bee813..bb37f9a 100644
--- a/TreeView.inc
+++ b/TreeView.inc
@@ -57,7 +57,7 @@
 
 .data
 	PopUp_Menu_For_Directory_iter GtkTreeIter <>
-  	.proc TreeView_Show_PopUp_Menu_For_Directory 	,treeview:gpointer, event:gpointer,  userdata:gpointer
+  	.proc TreeView_Show_PopUp_Menu_For_Directory uses r12 r14 rbx 	,treeview:gpointer, event:gpointer,  userdata:gpointer
 
         local menu:gpointer
         local menuitem:gpointer
@@ -221,7 +221,7 @@
 	
      .endp   
      TreeView_Show_Directory proto  :gpointer ;,:gpointer
-    .proc TreeView_PopUp_Menu_Project_Add_New_Directory	, _menuitem:gpointer,  _userdata:gpointer
+    .proc TreeView_PopUp_Menu_Project_Add_New_Directory uses r12 rbx	, _menuitem:gpointer,  _userdata:gpointer
         local ldir:gpointer
         local lOdir:gpointer
     .shadow
@@ -267,7 +267,7 @@
    	.endp   
  			TreeView_Show_File proto OFile__:gpointer,__DirIter:gpointer 
   	
-    .proc TreeView_PopUp_Menu_Directory_Add_New_Files_Type	, _menuitem:gpointer,  _userdata:gpointer
+    .proc TreeView_PopUp_Menu_Directory_Add_New_Files_Type uses rbx	, _menuitem:gpointer,  _userdata:gpointer
         local of:gpointer
         local pLabel:gpointer
     .shadow
diff --git a/files.inc b/files.inc
index 4e09c5b..4a9ddcf 100644
--- a/files.inc
+++ b/files.inc
@@ -151,7 +151,7 @@
 	@@exit:
 		mov rax,list
 	.endp
-	.proc Free_FoldList, pList:gpointer
+	.proc Free_FoldList uses rbx, pList:gpointer
 		local i:dword
 		.shadow
 		mov rax,pList
@@ -196,19 +196,19 @@
 		.endif
 		xor rax, rax
 	.endp
-	.proc GetDirsStr0 uses rbx rsi rdi ,dID:gint
+	.proc GetDirsStr0 uses rbx rsi rdi r12 ,dID:gint
 		LOCAL pRes:gpointer
 		LOCAL pTemp:gpointer
 	.shadow
 		mov pRes, 0
-		mov edi, dID
+		mov r12d, dID
 	@@:
-		.if edi
-			invoke FindDirByID, edi
+		.if r12d
+			invoke FindDirByID, r12d
 			.if rax
 				mov rbx, rax                
 				mov rsi, [rbx].ODirsSt._Name
-				mov edi, [rbx].ODirsSt.Dir   
+				mov r12d, [rbx].ODirsSt.Dir   
 				.if rsi==0
 					jmp @B
 				.endif
@@ -226,23 +226,23 @@
 		mov rax, pRes
 	.endp
 	
-	.proc GetDirsStr2 uses rbx rsi rdi ,pOFile:gpointer
+	.proc GetDirsStr2 uses rbx rsi rdi r12 ,pOFile:gpointer
 		LOCAL pRes:gpointer
 		LOCAL pTemp:gpointer
 		local pPath:gpointer
 	.shadow
 		mov rax, pOFile
 		.if rax && [rax].OFile.DirID 
-			xor rdi,rdi  
-			mov di,[rax].OFile.DirID
+			xor r12,r12  
+			mov r12w,[rax].OFile.DirID
 	 		mov pRes, 0
 		@@:
-			.if edi
-				invoke FindDirByID, edi
+			.if r12d
+				invoke FindDirByID, r12d
 				.if rax
 					mov rbx, rax                
 					mov rsi, [rbx].ODirsSt._Name
-					mov edi, [rbx].ODirsSt.Dir   
+					mov r12d, [rbx].ODirsSt.Dir   
 					.if rsi==0
 						jmp @B
 					.endif
@@ -268,23 +268,23 @@
 			mov pPath, rv(g_build_filename, Current_Prj_Path, [rax].OFile.FileName, 0)
 		.endif
 	.endp
-	.proc GetDirsStr uses rbx rsi rdi, pOFile:gpointer
+	.proc GetDirsStr uses rbx rsi rdi r12, pOFile:gpointer
 		LOCAL pRes:gpointer
 		LOCAL pTemp:gpointer
 		LOCAL pPath:gpointer
 	.shadow
 		mov rax, pOFile
 		.if [rax].OFile.DirID   
-			xor rdi,rdi
-			mov di, [rax].OFile.DirID       
+			xor r12,r12
+			mov r12w,[rax].OFile.DirID       
 			mov pRes, 0
 		@@:
-			.if edi
-				invoke FindDirByID, edi
+			.if r12d
+				invoke FindDirByID, r12d
 				.if rax
 					mov rbx, rax                
 					mov rsi, [rbx].ODirsSt._Name
-					mov edi, [rbx].ODirsSt.Dir   
+					mov r12d, [rbx].ODirsSt.Dir   
 					.if rsi == 0
 						jmp @B
 					.endif
@@ -312,38 +312,22 @@
 		mov rax, pPath                     
 	.endp
 	
-	.proc GetDirsStrForDirById uses rbx rsi rdi, DId:gint
-		LOCAL pRes:gpointer
-		LOCAL pTemp:gpointer
+	.proc GetDirsStrForDirById uses rbx, DId:gint
+		LOCAL pRel:gpointer
 		LOCAL pPath:gpointer
 	.shadow
-		@@:
-		.if edi
-			invoke FindDirByID, DId
-			.if rax
-				mov rbx, rax                
-				mov rsi, [rbx].ODirsSt._Name
-				mov edi, [rbx].ODirsSt.Dir   
-				.if rsi == 0
-					jmp @B
-				.endif
-				.if pRes == 0
-					mov pRes, rv(g_build_filename, Current_Prj_Path, rsi, 0);rv(g_strdup, rsi)
-				.else
-					mov pTemp, rv(g_build_filename, rsi, pRes, 0)
-					invoke g_free, pRes
-					mov rax, pTemp
-					mov pRes, rax
-				.endif
-				jmp @B
-			.endif
+		mov pRel, rv(GetDirsStr0, DId)
+		.if pRel
+			mov pPath, rv(g_build_filename, Current_Prj_Path, pRel, 0)
+			invoke g_free, pRel
 		.else
-			mov rax,Current_Prj_Path 
+			mov pPath, rv(g_strdup, Current_Prj_Path)
 		.endif
+		mov rax, pPath
 	.endp
 	
 ;إنشاء ملف حسب قائمة أنواع الملفات
-	.proc Files_Create_FT_File,FName	:gpointer,FTypeName		:gpointer,ExtStr	:gpointer
+	.proc Files_Create_FT_File uses r12,FName	:gpointer,FTypeName		:gpointer,ExtStr	:gpointer
         local FFileName	:gpointer
         local __str_	:gpointer
 	.shadow
@@ -531,12 +515,12 @@ ODirsSt STRUCT
 	ODirs						gpointer	0
 ODirsSt ENDS
 @
-	.proc Files_Dir uses r12,lKeyProject	:gpointer ,Dir_Key_	:gpointer,D_Id	:dword
+	.proc Files_Dir uses rbx r12,lKeyProject	:gpointer ,Dir_Key_	:gpointer,D_Id	:dword
 	local lng_ID:gpointer
 	.shadow		
         invoke g_malloc0,sizeof ODirsSt    
         mov rbx,rax  
-		m2m [rbx].ODirsSt._Name					,Dir_Key_
+		mov [rbx].ODirsSt._Name,rv(g_strdup,Dir_Key_)
 		mov [rbx].ODirsSt.Dir					,rvI4(g_key_file_get_integer,	lKeyProject,Dir_Key_,"DirID",0)
 		mov [rbx].ODirsSt.ID					,rvI4(g_key_file_get_integer,	lKeyProject,Dir_Key_,"ID",0)
 		.if  [rbx].ODirsSt.ID==0
@@ -546,7 +530,7 @@ ODirsSt ENDS
 		mov rax,rbx
 	.endp	 
 
-	.proc Files_Load,lKeyProject	:gpointer ,file_Key_	:gpointer
+	.proc Files_Load uses r12 rbx,lKeyProject	:gpointer ,file_Key_	:gpointer
 	local lng_ID:gpointer
 	.shadow		
         invoke g_malloc0,sizeof OFile    
diff --git a/mainwindow.wedg b/mainwindow.wedg
index 2174866..ef703f6 100644
--- a/mainwindow.wedg
+++ b/mainwindow.wedg
@@ -34,7 +34,7 @@ menu_settings_highlight gpointer 0
 
 .code
 
-	.proc InitMainWindow  
+	.proc InitMainWindow uses r12  
 		local WMnQuit:gpointer ; 
 		local WMnNewFile:gpointer 
 		local position:gpointer
