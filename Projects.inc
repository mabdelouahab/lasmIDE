.data
;{ ;		Current_Prj_ ............. data
	Current_Prj_Name			gpointer	0
	Current_Prj_Description		gpointer	0
	Current_Prj_MainFile		gpointer	0
	Current_Prj_PreAssemble		gpointer	0
	Current_Prj_PreAssemble_opt	gpointer	0
	Current_Prj_Assemble		gpointer	0
	Current_Prj_Link			gpointer	0
	Current_Prj_Files			gpointer	0
	Current_Prj_OFiles			gpointer	0
	Current_Prj_NFiles			gint			0
	Current_Prj_ODirs			gpointer	0
	Current_Prj_Dirs			gpointer	0
	Current_Prj_NDirs			gint			0
	Current_Prj_Path			gpointer	0
	Current_Prj_FileName		gpointer	0
	Current_Prj_Assemble_opt	gpointer	0
	Current_Prj_Link_opt		gpointer	0
	Current_Prj_Run_cmd			gpointer	0
;}

OProject STRUCT	
	_Name						gpointer	0
	Description					gpointer	0
	MainFile					gpointer	0
	PreAssemble					gpointer	0
	PreAssemble_opt				gpointer	0
	Assemble					gpointer	0
	Link						gpointer	0 
	Files						gpointer	0
	OFiles						gpointer	0
	NFiles						gint		0
	NDirs						gint		0
	Dirs						gpointer	0	
	Path						gpointer	0
	FileName					gpointer	0
	Assemble_opt				gpointer	0
	Link_opt					gpointer	0
	Run_cmd						gpointer	0
	ODirs						gpointer	0
OProject ENDS


 	Current_Project OProject <>
	TemplateProjectDialog PROTO	
	_PROJECT_FileName	EQU	"/projects/Project.INI"
.DATA
		List_Project		DQ	_NullStr
		List_Project1		DQ	_NullStr
		List_Project2		DQ	_NullStr
		List_Project3		DQ	_NullStr
		List_Project4		DQ	_NullStr
		List_Project5		DQ	_NullStr
		List_Project6		DQ	_NullStr
		List_Project7		DQ	_NullStr
		List_Project8		DQ	_NullStr
		List_Project9		DQ	_NullStr
		Menu_List_Project	DQ	0
		Menu_List_Project1	DQ	0
		Menu_List_Project2	DQ	0
		Menu_List_Project3	DQ	0
		Menu_List_Project4	DQ	0
		Menu_List_Project5	DQ	0
		Menu_List_Project6	DQ	0
		Menu_List_Project7	DQ	0
		Menu_List_Project8	DQ	0
		Menu_List_Project9	DQ	0		
	
	InsertLastProjectMenuList macro
	local m
		 m=1
	 	mov rax,List_Project
	 	.if  byte ptr [rax]
	 		.if Menu_List_Project==0
				mov  Menu_List_Project ,rv( gtk_menu_item_new_with_label ,List_Project)
				invoke gtk_container_add,rv(gtk_builder_get_object,GGtkBuilder,"WMnOpenProjectsubmenu"), Menu_List_Project	 
				invoke gtk_widget_show,  Menu_List_Project
		 		invoke g_signal_connect_data,  Menu_List_Project,"activate",addr MainWindow_callback_Open_Project_From_List,ADDR List_Project,0,0         
	 		.else
	 			invoke gtk_menu_item_set_label,Menu_List_Project,List_Project
	 		.endif
	 	.endif		 
		 repeat 9
		 	mov rax,@CatStr(<List_Project>,%m) 
		 	.if  byte ptr [rax]
		 		.if @CatStr(<Menu_List_Project>,%m)==0
					mov  @CatStr(<Menu_List_Project>,%m) ,rv( gtk_menu_item_new_with_label ,@CatStr(<List_Project>,%m)  );
					invoke gtk_container_add,rv(gtk_builder_get_object,GGtkBuilder,"WMnOpenProjectsubmenu"), @CatStr(<Menu_List_Project>,%m);	 
					invoke gtk_widget_show,  @CatStr(<Menu_List_Project>,%m)
			 		invoke g_signal_connect_data,  @CatStr(<Menu_List_Project>,%m),"activate",addr MainWindow_callback_Open_Project_From_List,ADDR @CatStr(<List_Project>,%m),0,0         
		 		.else
		 			invoke gtk_menu_item_set_label,@CatStr(<Menu_List_Project>,%m),@CatStr(<List_Project>,%m)
		 		.endif
		 	.endif		 
		 	m=m+1
		 endm
	endm


.code
	.proc InsertInProjectList,ProjectStr:gpointer
	local ProjectMenu:	gpointer
	.shadow
		.if ProjectStr==0
			ret
		.endif
		.if byte ptr [ProjectStr]==0
			ret
		.endif
		.if 		rv(g_strcmp0,ProjectStr,List_Project) == 0 
			ret
		.else
			.if 		rv(g_strcmp0,ProjectStr,List_Project1) == 0 
				SwapStr	List_Project,List_Project1
			.else
				.if 	rv(g_strcmp0,ProjectStr,List_Project2) == 0 
					SwapStr	List_Project1,List_Project2
					SwapStr	List_Project,List_Project1
				.else
					.if 	rv(g_strcmp0,ProjectStr,List_Project3) == 0 
						SwapStr	List_Project3,List_Project2
						SwapStr	List_Project1,List_Project2
						SwapStr	List_Project,List_Project1
					.else
						.if 	rv(g_strcmp0,ProjectStr,List_Project4) == 0 
							SwapStr	List_Project3,List_Project4
							SwapStr	List_Project3,List_Project2
							SwapStr	List_Project1,List_Project2
							SwapStr	List_Project,List_Project1
						.else
							.if 	rv(g_strcmp0,ProjectStr,List_Project5) == 0 
								SwapStr	List_Project5,List_Project4
								SwapStr	List_Project3,List_Project4
								SwapStr	List_Project3,List_Project2
								SwapStr	List_Project1,List_Project2
								SwapStr	List_Project,List_Project1
							.else
								.if 	rv(g_strcmp0,ProjectStr,List_Project6) == 0 
									SwapStr	List_Project5,List_Project6
									SwapStr	List_Project5,List_Project4
									SwapStr	List_Project3,List_Project4
									SwapStr	List_Project3,List_Project2
									SwapStr	List_Project1,List_Project2
									SwapStr	List_Project,List_Project1
								.else
									.if 	rv(g_strcmp0,ProjectStr,List_Project7) == 0 
										SwapStr	List_Project7,List_Project6
										SwapStr	List_Project5,List_Project6
										SwapStr	List_Project5,List_Project4
										SwapStr	List_Project3,List_Project4
										SwapStr	List_Project3,List_Project2
										SwapStr	List_Project1,List_Project2
										SwapStr	List_Project,List_Project1
									.else
										.if 	rv(g_strcmp0,ProjectStr,List_Project8) == 0 
											SwapStr	List_Project7,List_Project8
											SwapStr	List_Project7,List_Project6
											SwapStr	List_Project5,List_Project6
											SwapStr	List_Project5,List_Project4
											SwapStr	List_Project3,List_Project4
											SwapStr	List_Project3,List_Project2
											SwapStr	List_Project1,List_Project2
											SwapStr	List_Project,List_Project1
										.else
											.if 	rv(g_strcmp0,ProjectStr,List_Project9) == 0 
												SwapStr	List_Project9,List_Project8
												SwapStr	List_Project7,List_Project8
												SwapStr	List_Project7,List_Project6
												SwapStr	List_Project5,List_Project6
												SwapStr	List_Project5,List_Project4
												SwapStr	List_Project3,List_Project4
												SwapStr	List_Project3,List_Project2
												SwapStr	List_Project1,List_Project2
												SwapStr	List_Project,List_Project1
											.else
												SwapStr	List_Project9,List_Project8
												SwapStr	List_Project7,List_Project8
												SwapStr	List_Project7,List_Project6
												SwapStr	List_Project5,List_Project6
												SwapStr	List_Project5,List_Project4
												SwapStr	List_Project3,List_Project4
												SwapStr	List_Project3,List_Project2
												SwapStr	List_Project1,List_Project2
												SwapStr	List_Project,List_Project1
												m2m	List_Project,ProjectStr		                                                                
											.endif
										.endif
									.endif
								.endif
							.endif
						.endif
					.endif
				.endif
			.endif
		.endif
		InsertLastProjectMenuList
		call SaveProjectsList
		ret
	.endp


	.proc SaveProjectsList
		local _f:QWORD
		local _indx:qword
		local i,ErrorNumber
		invoke fopen,rv(g_build_filename,firstworkingdir,_PROJECT_FileName,0),"w"
		mov _f,rax
		.if _f==0
			invoke __errno_location
			mov eax, dword ptr [rax]      
			mov ErrorNumber, eax     
			invoke strerror, ErrorNumber           
			invoke printf, "Fail to Save Projects List {%s}. Error %d: %s\n",_PROJECT_FileName, ErrorNumber, rax
			mov rax,-1
			ret
		.endif
			Save__Str List_Project
			Save__Str List_Project1
			Save__Str List_Project2
			Save__Str List_Project3
			Save__Str List_Project4
			Save__Str List_Project5
			Save__Str List_Project6
			Save__Str List_Project7
			Save__Str List_Project8
			Save__Str List_Project9
		fclose(_f)
		xor rax,rax
		ret		
	.endp
	.proc LoadProjectsList
		local _f:QWORD
		LOCAL LBuff[LBuff__Len]:BYTE
		LOCAL indxBuff:qword
		LOCAL indxList_Project:qword
		local i,j 		,ErrorNumber
		mov _f,0
		invoke fopen,rv(g_build_filename,firstworkingdir,_PROJECT_FileName,0),"rb"
		mov _f,rax
		.if _f==0
			invoke __errno_location
			mov eax, dword ptr [rax]      
			mov ErrorNumber, eax     
			invoke strerror, ErrorNumber           
			invoke printf, "Fail to Load Projects List {%s}. Error %d: %s\n",_PROJECT_FileName, ErrorNumber, rax
			call SaveProjectsList
			mov rax,-1
			ret
		.endif
		LEA RAX,List_Project
		MOV indxList_Project,RAX
		MOV j,0
		.WHILE (j < 10)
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
			.ELSE
				LEA RAX,_NullStr
			.ENDIF
			MOV RSI,indxList_Project
			MOV QWORD PTR [RSI],RAX
			INC j
			ADD indxList_Project,8
		.ENDW
		fclose(_f)
		xor rax,rax
		ret
	.endp


	.proc Projects_Init_Project	
		.ifline	Current_Prj_Name		,g_free,Current_Prj_Name
		.ifline	Current_Prj_FileName	,g_free,Current_Prj_FileName
		.ifline	Current_Prj_Description	,g_free,Current_Prj_Description
		.ifline	Current_Prj_MainFile	,g_free,Current_Prj_MainFile
		.ifline	Current_Prj_PreAssemble	,g_free,Current_Prj_PreAssemble
		.ifline	Current_Prj_PreAssemble_opt	,g_free,Current_Prj_PreAssemble_opt
		.ifline	Current_Prj_Assemble	,g_free,Current_Prj_Assemble
		.ifline	Current_Prj_Assemble_opt,g_free,Current_Prj_Assemble_opt
		.ifline	Current_Prj_Link		,g_free,Current_Prj_Link
		.ifline	Current_Prj_Path		,g_free,Current_Prj_Path
		.ifline	Current_Prj_Link_opt	,g_free,Current_Prj_Link_opt
		.ifline	Current_Prj_Run_cmd		,g_free,Current_Prj_Run_cmd
		
		mov 	Current_Prj_Name			,0
        	mov 	Current_Prj_FileName		,0
		m2m 	Current_Prj_Description		,0
		mov 	Current_Prj_MainFile			,0
		mov 	Current_Prj_PreAssemble	,0
		mov 	Current_Prj_PreAssemble_opt	,0
		mov 	Current_Prj_Assemble		,0
		mov 	Current_Prj_Link			,0
		mov 	Current_Prj_Files			,0
		mov 	Current_Prj_OFiles			,0
		mov 	Current_Prj_NFiles			,0
		mov 	Current_Prj_Dirs			,0
		mov 	Current_Prj_Path			,0
		mov 	Current_Prj_Assemble_opt	,0
		mov 	Current_Prj_Link_opt		,0
		mov 	Current_Prj_Run_cmd			,0
	.endp
	.proc Projects_Create_New_Empty_Project	,	 PName:gpointer 
    .shadow
        
		m2m 	Current_Prj_Name			,PName
		invoke  g_strconcat,PName,str$(".aprj"),0
		mov 	Current_Prj_FileName		,rax
		m2m 	Current_Prj_Description		,PName
		mov 	Current_Prj_MainFile		,0
		mov 	Current_Prj_PreAssemble		,0
		mov 	Current_Prj_PreAssemble_opt	,0
		mov 	Current_Prj_Assemble		,0
		mov 	Current_Prj_Link			,0
		mov 	Current_Prj_Files			,0
		mov 	Current_Prj_OFiles			,0
		mov 	Current_Prj_NFiles			,0
		mov 	Current_Prj_Dirs			,0
		mov 	Current_Prj_Path			,0
		mov 	Current_Prj_Assemble_opt	,0
		mov 	Current_Prj_Link_opt		,0
		str2m 	Current_Prj_Run_cmd			,"./$EXE"
					
	.endp
	comment @
	.proc Projects_Create_New_temporary_Project2	
		local mainasmfile	:gpointer	 
		local mainincfile	:gpointer	
		 		
         n_template_files	=	2
         
        invoke Projects_Create_New_Empty_Project,"temporaryProject"
        
		m2m 	Current_Prj_Path			,TemporaryProjectPath
		invoke g_chdir, TemporaryProjectPath
		str2m 	Current_Prj_MainFile		,"main.asm"
		str2m 	Current_Prj_Assemble	,"uasm -elf64 $SRC"
		str2m 	Current_Prj_Link			,"gcc -o $EXE $OBJ -fno-pie -no-pie"
		str2m 	Current_Prj_Run_cmd	,"./$EXE"
		mov 	Current_Prj_Files			,rv(g_strsplit,"main.asm;main.inc",";",-1)
		mov		Current_Prj_NFiles	,n_template_files
		
		.DATA
			mainasmfilestr	db	"	include main.inc",0Ah
							db	"	.code",0Ah
							db	"		main PROC SYSTEMV",0Ah
							db	'		invoke 	printf, "Hello World.."',0Ah
							db	"		xor rax,rax",0Ah
							db	"		ret",0Ah
							db	"	main ENDP",0Ah
							db	"	end",0
			mainincfilestr	db	"	include libc.inc",0
		.CODE
		mov		mainasmfile,rv(Files_Create_ASM_File,"main")
		lea 	rcx,mainasmfilestr
		mov		[rax].OFile.Content,rcx
		mov		[rax].OFile.Modified,-1		
		mov		mainincfile,rv(Files_Create_INC_File,"main")
		lea 	rcx,mainincfilestr
		mov		[rax].OFile.Content,rcx
		mov		[rax].OFile.Modified,-1		
		
		mov 	rax	,n_template_files	+1
		mov 	rcx	,sizeof gpointer
		mul 	rcx
		invoke 	g_malloc	,rax
		mov		Current_Prj_OFiles			,rax
		mov 	rcx,rax
		m2m		gpointer ptr [rcx+sizeof gpointer*0],mainasmfile
		m2m		gpointer ptr [rcx+sizeof gpointer*1],mainincfile
		m2m		gpointer ptr [rcx+sizeof gpointer*2],0
		mov 	Current_Prj_NDirs			,0
		mov rdi,0		
     		call 	Projects_Save_Current_Project_And_Files
	    	call    TreeView_Show_Current_Project 
	                   
	.endp	 @
	.proc Projects_Save_Last_Project	 
	   	;invoke Settings_InsertInProjectList	,rv(g_build_filename,Current_Prj_Path,Current_Prj_FileName,0)   
	   	invoke InsertInProjectList			,rv(g_build_filename,Current_Prj_Path,Current_Prj_FileName,0)   
		RET
	.endp	 

	.proc Projects_Load_Project uses r12	,	pprojectFile:gpointer
        local lKeyProject	:gpointer
        local lfiles:gpointer
        local lfile:gpointer
        local OFilesI:gpointer
		local lDir:gpointer
       	local lDirs:gpointer
        local ODirsI:gpointer
		local _err:gpointer
	.shadow
	    	mov _err,0        
 
        	mov lKeyProject     ,rv( g_key_file_new)      
		.if rv(g_key_file_load_from_file,lKeyProject,pprojectFile, 0,addr _err    )
			invoke Projects_Init_Project		   		
			mov Current_Prj_Name					,rv(g_key_file_get_string,	lKeyProject,"Project","Name",0)
			mov Current_Prj_Description				,rv(g_key_file_get_string	,lKeyProject,"Project","Description",0)
			mov Current_Prj_MainFile				,rv( g_key_file_get_string,	lKeyProject,"Project","MainFile",0)
			mov Current_Prj_PreAssemble			,rv( g_key_file_get_string,	lKeyProject,"Project","PreAssemble",0)
			mov Current_Prj_PreAssemble_opt		,rv( g_key_file_get_string,	lKeyProject,"Project","PreAssemble_opt",0)
			mov Current_Prj_Assemble				,rv( g_key_file_get_string,	lKeyProject,"Project","Assemble",0)
			mov Current_Prj_Link						,rv( g_key_file_get_string,	lKeyProject,"Project","Link",0)
			mov Current_Prj_Assemble_opt			,rv( g_key_file_get_string,	lKeyProject,"Project","Assemble_opt",0)
			mov Current_Prj_Link_opt					,rv( g_key_file_get_string,	lKeyProject,"Project","Link_opt",0)
			mov Current_Prj_Run_cmd				,rv( g_key_file_get_string,	lKeyProject,"Project","Run_cmd",0)
			
			mov Current_Prj_Files					,rv(g_key_file_get_string_list,	lKeyProject,"Project","Files",addr Current_Prj_NFiles,0)
			mov Current_Prj_Dirs					,rv(g_key_file_get_string_list	,lKeyProject,"Project","Dirs",addr Current_Prj_NDirs,0)
		
			
			mov Current_Prj_FileName				,rv(g_path_get_basename	,pprojectFile)
			mov Current_Prj_Path					,rv( g_path_get_dirname		,pprojectFile)

			call Projects_Save_Last_Project
		 	;----------- load files
		 	xor rax,rax
			mov eax,Current_Prj_NFiles
			inc rax
			mov rcx,sizeof gpointer
			mul rcx
			mov Current_Prj_OFiles,rv(g_malloc0,rax)
			mov OFilesI,rax
			m2m lfiles,Current_Prj_Files
			.if lfiles
				@Projects_Load_Project_File@:
				mov rax,lfiles
				mov rax,gpointer ptr [rax]
				mov lfile,rax
				.if rax
					invoke Files_Load,lKeyProject,lfile
					
					mov rcx,OFilesI
					mov gpointer ptr [rcx],rax
					
					add OFilesI	,sizeof gpointer 
					add lfiles	,sizeof gpointer   
					 			
					jmp @Projects_Load_Project_File@
				.endif
				mov rcx,OFilesI
				mov gpointer ptr [rcx],0
			.endif	
			;----------- load Dirs
		 	xor rax,rax
			mov eax,Current_Prj_NDirs
			inc rax
			mov rcx,sizeof gpointer
			mul rcx
			mov Current_Prj_ODirs,rv(g_malloc0,rax)
			mov ODirsI,rax
			xor r12,r12
			m2m lDirs,Current_Prj_Dirs
			.if lDirs
				@Projects_Load_Project_Dir@:
				inc r12
				mov rax,lDirs
				mov rax,gpointer ptr [rax]
				mov lDir,rax
				.if rax
					invoke Files_Dir ,lKeyProject,lDir,r12d
					
					mov rcx,ODirsI
					mov gpointer ptr [rcx],rax
					
					add ODirsI	,sizeof gpointer 
					add lDirs	,sizeof gpointer   
					 			
					jmp @Projects_Load_Project_Dir@
				.endif
				mov rcx,ODirsI
				mov gpointer ptr [rcx],0
			.endif	
			
			call Projects_Save_Current_Project
			invoke g_chdir,Current_Prj_Path
	    	invoke g_key_file_free,lKeyProject
		.else
		    lea r12,_err
		    mov r12,[r12]
		    mov r12,QWORD PTR [r12+8]
		   invoke printf,str$(<13,10,"Load Project ERR : {%s}">),r12			
		.endif
    	
	.endp  
	.proto g_strv_builder_new,g_strv_builder_addv,g_strv_builder_add,g_strv_builder_end,g_strv_builder_unref
	.proc Projects_Insert_Dir0 uses rbx	,	lpDirStr:gpointer,	ParentId:gpointer
		local Dbuilder	:gpointer
		local ODbuilder	:gpointer
		local NewOdirr:gpointer
	.shadow

		mov Dbuilder  , rv(g_strv_builder_new)
		mov ODbuilder , rv(g_strv_builder_new)
		.if	Current_Prj_NDirs
			g_strv_builder_addv(Dbuilder, Current_Prj_Dirs);
        	g_strfreev(Current_Prj_Dirs) 
			g_strv_builder_addv(ODbuilder, Current_Prj_ODirs);
        	g_strfreev(Current_Prj_ODirs) 
		.endif
		g_strv_builder_add(Dbuilder, lpDirStr);
		mov Current_Prj_Dirs	,rv(g_strv_builder_end,Dbuilder)  
		g_strv_length(Current_Prj_Dirs) 
		mov Current_Prj_NDirs	,eax   

		mov  NewOdirr,rv(g_malloc0,sizeof ODirsSt)	
		mov rbx,rax
		m2m [rbx].ODirsSt._Name	,lpDirStr
		.if ParentId
			mov rcx,ParentId
			m2m [rbx].ODirsSt.Dir   , [rcx].ODirsSt.Dir
		.else
			mov [rbx].ODirsSt.Dir   ,0
		.endif
		m2m [rbx].ODirsSt.ID   	,Current_Prj_NDirs
		
		g_strv_builder_add(ODbuilder, NewOdirr);
		mov Current_Prj_ODirs	,rv(g_strv_builder_end,ODbuilder)  
		g_strv_builder_unref(Dbuilder)
		g_strv_builder_unref(ODbuilder)
		mov rax,NewOdirr
	.endp  
	.proc Projects_Insert_Dir uses rbx, lpDirStr:gpointer, ParentId:gpointer
		local Dbuilder  :gpointer
		local NewOdirr  :gpointer
		local ParentPath  :gpointer
		local DirPath  :gpointer
	.shadow
		.if ParentId
			mov rbx,ParentId
			mov ParentPath,rv(GetDirsStrForDirById,[rbx].ODirsSt.ID)
		.else
			mov ParentPath,rv(GetDirsStrForDirById,0)
		.endif
		
		mov DirPath,rv(g_build_filename,ParentPath,lpDirStr,0)						
		invoke g_mkdir,DirPath,01c0h
		
		mov Dbuilder, rv(g_strv_builder_new)
		.if Current_Prj_NDirs
		    g_strv_builder_addv(Dbuilder, Current_Prj_Dirs)
		    g_strfreev(Current_Prj_Dirs)
		.endif
		g_strv_builder_add(Dbuilder, lpDirStr)
		mov Current_Prj_Dirs, rv(g_strv_builder_end, Dbuilder)
		g_strv_builder_unref(Dbuilder)

		mov eax, Current_Prj_NDirs
		inc eax
		mov Current_Prj_NDirs, eax

		mov NewOdirr, rv(g_malloc0, sizeof ODirsSt)
		mov rbx, rax
		m2m [rbx].ODirsSt._Name, lpDirStr
		;m2m [rbx].ODirsSt.Dir,   ParentId
		.if ParentId
			mov rcx,ParentId
			m2m [rbx].ODirsSt.Dir   , [rcx].ODirsSt.ID
		.else
			mov [rbx].ODirsSt.Dir   ,0
		.endif
		m2m [rbx].ODirsSt.ID,    Current_Prj_NDirs

		mov eax, Current_Prj_NDirs
		inc eax
		imul rax, sizeof gpointer           
		mov Current_Prj_ODirs, rv(g_realloc, Current_Prj_ODirs, rax)

		mov ecx, Current_Prj_NDirs
		dec ecx                               
		mov rdx, NewOdirr
		mov [rax + rcx*8], rdx               
		inc ecx
		mov gpointer ptr [rax + rcx*8], 0               

		mov rax, NewOdirr
		;g_free(DirPath)
		;g_free(ParentPath)
	.endp
		
	.proc Projects_Insert_File	uses rbx r12,	lOFile:gpointer
		local oldOFiles	:gpointer
		local oldFiles	:gpointer
		local lfiles:gpointer
		local lfile:gpointer
		local OFilesI:gpointer
		local byte_:gpointer		
	.shadow
		m2m oldOFiles,Current_Prj_OFiles
		m2m oldFiles,Current_Prj_Files
		inc Current_Prj_NFiles
	 	xor rax,rax
		mov eax,Current_Prj_NFiles
		add rax,2
		mov rcx,sizeof gpointer
		mul rcx
		mov byte_,rax
		mov Current_Prj_OFiles,rv(g_malloc0,byte_)
		mov Current_Prj_Files ,rv(g_malloc0,byte_)
		mov rcx,oldOFiles
		mov rdx,Current_Prj_OFiles
		mov r8,oldFiles
		mov r9,Current_Prj_Files

		.if rcx
			@@:
			.if gpointer ptr [rcx]
				m2m gpointer ptr [rdx],gpointer ptr [rcx]	
				add rcx	,sizeof gpointer 
				add rdx	,sizeof gpointer   			 			
				m2m gpointer ptr [r9],gpointer ptr [r8]	
				add r8	,sizeof gpointer 
				add r9	,sizeof gpointer   			 			
				jmp @B
			.endif
		.endif	
					
		m2m gpointer ptr [rdx],lOFile
		add rdx	,sizeof gpointer   			 			
		mov gpointer ptr [rdx],0
		mov rcx,lOFile
		m2m gpointer ptr [r9],[rcx].OFile.FileName
		add r9	,sizeof gpointer   			 			
		mov gpointer ptr [r9],0
		.if oldOFiles
		 	invoke g_free,oldFiles
		 	invoke g_free,oldOFiles
		.endif	
	.endp	 
	
	.proc Projects_Load_Last_Project	 
		.if List_Project
			invoke Projects_Load_Project,List_Project
		.endif
	.endp	 
	.proc Projects_Save_Current_Project_Files_Content	,	shift_:gboolean
        local lfiles	:gpointer     
        local _RESPONSE :gint
 	.shadow
        m2m	lfiles,Current_Prj_OFiles
        @@:
    	mov rax,lfiles
		mov rax,gpointer ptr [rax]
    	.if rax
    		.if [rax].OFile.Modified
    			.if shift_
    				invoke Files_Save_Content,rax		;gpointer ptr [rax]
    			.else
					.if	[rax].OFile.NotebookPage
						invoke gtk_notebook_set_current_page,WNotebook,rv(Notebook_Get_N,[rax].OFile.NotebookPage)
					.endif
					mov rax,lfiles
					mov rax,gpointer ptr [rax]
					m2m	_RESPONSE,Helpers_messagebox_YesNoCancel("do you want to save %s",[rax].OFile.FileName)
					.if _RESPONSE==GTK_RESPONSE_CANCEL
						mov rax,-1
						ret
					.endif
    				.if _RESPONSE== GTK_RESPONSE_YES
						mov rax,lfiles
						invoke Files_Save_Content,gpointer ptr [rax]
					.endif
					mov rax,lfiles
					mov rax,gpointer ptr [rax]
					.if	[rax].OFile.NotebookPage
						invoke gtk_notebook_remove_page,WNotebook,rv(Notebook_Get_N,[rax].OFile.NotebookPage)
						mov rax,lfiles
						mov rax,gpointer ptr [rax]
						mov [rax].OFile.NotebookPage,0
					.endif
				.endif
		   	.endif
			add lfiles,sizeof gpointer    			
    		jmp @B
    	.endif 
    	xor rax,rax      		
	.endp	 
	
	.proc Projects_Save_Current_Project	  	uses r12 rbx 
        local lfiles	:gpointer     
        local lDirs	:gpointer     
        local FullPName	:gpointer
        local lKeyProject	:gpointer
        local _err:gpointer

               
       	;create dir
    	invoke g_mkdir,Current_Prj_Path,01c0h

        mov lKeyProject     ,rv( g_key_file_new)
        
		Helpers_SaveKeyString Current_Prj_Name			,	lKeyProject,"Project","Name"	,Current_Prj_Name
		Helpers_SaveKeyString Current_Prj_Description		,lKeyProject,"Project","Description",Current_Prj_Description
		Helpers_SaveKeyString Current_Prj_MainFile			,lKeyProject,"Project","MainFile"	,Current_Prj_MainFile
		Helpers_SaveKeyString Current_Prj_PreAssemble		,lKeyProject,"Project","PreAssemble",Current_Prj_PreAssemble
		Helpers_SaveKeyString Current_Prj_PreAssemble_opt, 	lKeyProject,"Project","PreAssemble_opt"	,Current_Prj_PreAssemble_opt
		Helpers_SaveKeyString Current_Prj_Assemble			,lKeyProject,"Project","Assemble"	,Current_Prj_Assemble
		Helpers_SaveKeyString Current_Prj_Link				,lKeyProject,"Project","Link",Current_Prj_Link
		;Helpers_SaveKeyString Current_Prj_Path				,lKeyProject,"Project","Path"	,Current_Prj_Path
		Helpers_SaveKeyString Current_Prj_Assemble_opt		,lKeyProject,"Project","Assemble_opt"	,Current_Prj_Assemble_opt
		Helpers_SaveKeyString Current_Prj_Link_opt			,lKeyProject,"Project","Link_opt"	,Current_Prj_Link_opt
		Helpers_SaveKeyString Current_Prj_Run_cmd			,lKeyProject,"Project","Run_cmd",Current_Prj_Run_cmd
		
		
		invoke g_key_file_set_string_list,lKeyProject,"Project","Files",Current_Prj_Files,Current_Prj_NFiles
		;.if Current_Prj_NDirs
		invoke g_key_file_set_string_list,	lKeyProject,"Project","Dirs",Current_Prj_Dirs,Current_Prj_NDirs
 		;.endif
        m2m	lfiles,Current_Prj_OFiles
		.if lfiles
			 @@:
			 mov rax,lfiles
			 mov rax,gpointer ptr [rax]
			 .if rax
				Helpers_SaveKeyString_RAX [rax].OFile._Name 				,lKeyProject ,[rax].OFile.FileName,"Name",[rax].OFile._Name
				Helpers_SaveKeyString_RAX [rax].OFile.Description 			,lKeyProject ,[rax].OFile.FileName,"Description",[rax].OFile.Description
				Helpers_SaveKeyString_RAX [rax].OFile.ProgrammingLanguage 	,lKeyProject ,[rax].OFile.FileName,"ProgrammingLanguage",[rax].OFile.ProgrammingLanguage
				Helpers_SaveKeyString_RAX [rax].OFile.StyleScheme 			,lKeyProject ,[rax].OFile.FileName,"StyleScheme",[rax].OFile.StyleScheme
				Helpers_SaveKeyString_RAX [rax].OFile.icon 					,lKeyProject ,[rax].OFile.FileName,"icon",[rax].OFile.icon
				Helpers_SaveKeyinteger_RAX [rax].OFile.DirID 				,lKeyProject ,[rax].OFile.FileName,"DirID",[rax].OFile.DirID
				Helpers_SaveKeyString_RAX [rax].OFile.Content 				,lKeyProject ,[rax].OFile.FileName,"Content",[rax].OFile.Content
				Helpers_SaveKeyString_RAX [rax].OFile.LangID 				,lKeyProject ,[rax].OFile.FileName,"LangID",[rax].OFile.LangID
				add lfiles,sizeof gpointer    			
				jmp @B
			 .endif       		
		.endif
        m2m	lDirs,Current_Prj_ODirs
		.if lDirs
			 @@:
			 mov rax,lDirs
			 mov rax,gpointer ptr [rax]
			 .if rax
		;	 printf("[rax].ODirsSt._Name %s;\n",[rax].ODirsSt._Name)
comment &	&

				Helpers_SaveKeyString_RAX 	[rax].ODirsSt.Path 				,lKeyProject ,[rax].ODirsSt._Name,"Path"	,[rax].ODirsSt.Path
				Helpers_SaveKeyInteger_RAX 	[rax].ODirsSt.Dir 				,lKeyProject ,[rax].ODirsSt._Name,"DirID"	,[rax].ODirsSt.Dir
				Helpers_SaveKeyInteger_RAX 	[rax].ODirsSt.ID 				,lKeyProject ,[rax].ODirsSt._Name,"ID"		,[rax].ODirsSt.ID

				add lDirs,sizeof gpointer    			
				jmp @B
			 .endif       		
		.endif
    	;save to file
    	mov FullPName,rv(g_build_filename,Current_Prj_Path,Current_Prj_FileName,0)
		mov _err,0 
    	invoke g_key_file_save_to_file,lKeyProject,FullPName,addr _err
        .if rax==0
            lea r12,_err
            mov r12,[r12]
            mov r12,QWORD PTR [r12+8]
            invoke printf,str$(<13,10,"Fail to save Key File {%s}">),r12
            ret
        .endif
    	invoke g_free,FullPName
    	
	.endp	 
	.proc Projects_Save_Current_Project_And_Files	, 	shift_:gboolean
    .shadow	
 		invoke Projects_Save_Current_Project				 	
		invoke Projects_Save_Current_Project_Files_Content	,shift_

	.endp	 
	.proc Projects_Close_Current_Project	,		shift_:gboolean
        local lfiles	:gpointer
		local lofile 	:gpointer
		local lfname	:gpointer
		local lfilename	:gpointer

    .shadow
        .if 	Current_Prj_FileName==0
 		xor rax,rax
	       	ret
        .endif
		invoke Projects_Save_Current_Project_And_Files,shift_
		.if rax==0
			m2m	lfiles,Current_Prj_OFiles
			.if lfiles
				@@:
				mov rax,lfiles
				mov rax,gpointer ptr [rax]
				.if rax
					mov rcx,rax
					mov lofile,rax
					
					m2m lfname		,[rcx].OFile._Name 	
					m2m lfilename	,[rcx].OFile.FileName
					.if [rcx].OFile.NotebookPage
						mov rax,[rcx].OFile.NotebookPage
						invoke gtk_notebook_remove_page,WNotebook,rv(Notebook_Get_N,rax)
					.endif
	 				mov rax,lofile
	 				.if [rax].OFile.buffer
	 					lea rax,[rax].OFile.buffer
						invoke g_clear_object,rax 
	 				.endif								  
					invoke g_free,lofile
					invoke g_free,lfname
					;invoke g_free,lfilename	; free with  g_strfreev,Current_Prj_Files					
					add lfiles,sizeof gpointer    			
					jmp @B
				.endif 
				invoke g_free,Current_Prj_OFiles
			.endif
			.if Current_Prj_Files
				invoke g_strfreev,Current_Prj_Files
				mov Current_Prj_Files,0
			.endif		
			.if Current_Prj_Dirs
				invoke g_strfreev,Current_Prj_Dirs
				mov Current_Prj_Dirs,0
			.endif			
			Projects_Init_Project()	
			xor rax,rax
		.endif
		    
	.endp	 
	.proc Projects_Create_New_Project_From_Template	   
		local prjname:gpointer
		local prjpath:gpointer
		local FilesL:gpointer
		local FullPNameext:gpointer
		local FullPName:gpointer
		local newContent:gpointer
		local newFileName:gpointer
		local FullnewFileName:gpointer				
		local kf:gpointer				
		local FilesL0:gpointer
		local FilesN:gpointer
		local _err:gpointer

		TemplateProjectDialog()
		.if WTemplateProjectDialog_RetValue
	    		mov prjname,rv( user_input_box,".Input the Project Name:","From Template")
		     	.if rax
		    		invoke Projects_Close_Current_Project,0
		    		.if rax==0
					mov prjpath,rv(g_build_filename,ProjectsPath,prjname,0)
					g_chdir(ProjectsPath)
					invoke g_mkdir,prjname,01c0h;prjpath
					invoke g_chdir,prjpath
					mov kf,rv( g_key_file_new)
					invoke g_key_file_load_from_file,kf,WTemplateProjectDialog_RetValue, 0,0   
					g_key_file_set_string(	kf,"Project","Name",prjname)	
											
					mov FullPName,rv(g_build_filename,prjpath,prjname,0)
					mov FullPNameext,rv(  g_strconcat,FullPName,str$(".aprj"),0)
					mov FilesL,rv(g_key_file_get_string_list,	kf,"Project","Files",addr FilesN,0)
					.if FilesL
						mov FilesL0,rax
				    	 @@:
						mov rax,FilesL
						mov rax,gpointer ptr [rax]
						.if rax
							mov newFileName,rax
							mov FullnewFileName,rv(g_build_filename,prjpath,newFileName,0)							
						IF 		@Platform EQ 1	;	Win64
							invoke CloseHandle,rv(CreateFileA,FullnewFileName,80000000h,0,0,1,80h,0)
						ELSEIF 	@Platform EQ 3	;	ELF64
							invoke _close,rv(_open,FullnewFileName,O_WRONLY or O_CREAT , S_IRWXU or S_IRWXG or S_IRWXO)	
						ENDIF
							mov newContent,rv(g_key_file_get_string,	kf,newFileName,"Content",0)							
							invoke g_file_set_contents,FullnewFileName,newContent,-1,0	
							g_key_file_remove_key(kf,newFileName,"Content",0)															
							g_free(newContent)
							g_free(FullnewFileName)					
							add FilesL,sizeof gpointer    			
							jmp @B
						.endif       		
					.endif
					mov _err,0 
					invoke g_key_file_save_to_file,kf,FullPNameext,addr _err
				   	invoke g_key_file_free,kf	
				   	g_strfreev(FilesL0)
				   	g_free(prjpath)
				   	g_free(FullPName)
					invoke TreeView_Clear
					invoke Projects_Load_Project,FullPNameext
					invoke TreeView_Show_Current_Project
					invoke g_free,FullPNameext
		    		.endif
		    	.endif		
		.endif
	.endp	 
	.proc Projects_Create_New_Template_From_Current_Project uses r12	 
		local prjname:gpointer
		local prjpath:gpointer
		local FilesL:gpointer
		local FullPNameext:gpointer
		local FullPName:gpointer
		local newContent:gpointer
		local newFileName:gpointer
		local FullnewFileName:gpointer				
		local kf:gpointer				
		local FilesL0:gpointer
		local FilesN:gpointer
		local _err:gpointer
		
		local Descript:gpointer

		.if Current_Prj_FileName==0
			ret
		.endif
    		mov prjname,rv( user_input_box,".Input the Project Template Name:","Save As  Template")
	     	.if rax
	     		mov Descript,rv( user_input_box,".Input the  Template Description:","Save As  Template")
			mov prjpath,rv(g_build_filename,Current_Prj_Path,Current_Prj_FileName,0)
			mov kf,rv( g_key_file_new)
			mov _err,0
			invoke g_key_file_load_from_file,kf,prjpath, 0,addr _err
			.if rax
				invoke g_free,prjpath
 				mov prjpath,rv(g_build_filename,TemplatesPath,prjname,0)
				mov FullPName	,rv( g_strconcat,prjpath,str$(".atmpl"),0)
				mov _err,0
				invoke g_key_file_save_to_file,kf,FullPName,addr _err
  				invoke g_key_file_set_string,kf,"Project","Name",prjname
				invoke g_key_file_set_string,kf,"Project","Description",Descript
				mov FilesL,rv(g_key_file_get_string_list,	kf,"Project","Files",addr FilesN,0)
				.if FilesL
					mov FilesL0,rax
			    	 @@:
					mov rax,FilesL
					mov rax,gpointer ptr [rax]
					.if rax
						mov newFileName,rax
						mov FullnewFileName,rv(g_build_filename,Current_Prj_Path,newFileName,0)							
						invoke g_file_get_contents,FullnewFileName,addr newContent,0,0	
						invoke g_key_file_set_string,kf,newFileName,"Content",newContent
						g_free(FullnewFileName)					
						g_free(newContent)					
						add FilesL,sizeof gpointer    			
						jmp @B
					.endif       		
				.endif
				mov _err,0
				invoke g_key_file_save_to_file,kf,FullPName,addr _err
			   	invoke g_key_file_free,kf	
 				g_free(prjpath)
 				g_free(FullPName)	
 				xor rax,rax		
			.else
				lea r12,_err
				mov r12,[r12]
				mov r12,QWORD PTR [r12+8]
				invoke printf,str$(<13,10,"g_key_file_load_from_file -----  ERR : {%s}">),r12			
			.endif
	    	.endif		
	.endp	 
