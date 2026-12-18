
	.code
	IF  @Platform EQ ELF64
		vte_terminal_new                proto :vararg
		vte_terminal_spawn_async        proto :vararg
		vte_terminal_spawn_sync         proto :vararg
		vte_terminal_set_mouse_autohide proto :vararg
		vte_terminal_feed				proto :vararg
 	ENDIF

  
    
    Cap_Exited_PROTO  TYPEDEF PROTO :vararg;:gpointer,:gint,:gpointer
    Cap_Exited_T      TYPEDEF PTR Cap_Exited_PROTO
    Cap_Started_PROTO TYPEDEF PROTO :vararg;:gpointer,:gpointer,:gpointer,:gpointer
    Cap_Started_T     TYPEDEF PTR Cap_Started_PROTO
.data
    spawn_capture   gint 0              ; علَم لمرة واحدة: التالي يُلتقط
    cap_pending     gint 0              ; 3 = stdout + stderr + خروج العملية
    cap_status      gint 0
    cap_exited_fn   Cap_Exited_T  0
    cap_started_fn  Cap_Started_T 0
    cap_buf         db 4096 dup(?)
.code
.proc cap_feed_vte , _b:gpointer, _n:gpointer   ; \n -> \r\n ثم VTE
    local tmp:gpointer
.shadow
    mov rax,_n
    shl rax,1
    add rax,1
    invoke g_malloc0,rax
    mov tmp,rax
    mov rdi,rax
    mov rsi,_b
    mov rcx,_n
    .if rcx
        @@:
        mov al,byte ptr [rsi]
        .if al==10
            mov byte ptr [rdi],13
            inc rdi
        .endif
        mov byte ptr [rdi],al
        inc rdi
        inc rsi
        dec rcx
        jnz @B
    .endif
    sub rdi,tmp
    mov rax,rdi
    invoke vte_terminal_feed,WTerminal,tmp,rax;rdi
    invoke g_free,tmp
    ret
.endp
.proc cap_part_done
.shadow
    dec cap_pending
    .if cap_pending==0
        .if cap_exited_fn!=0
            invoke cap_exited_fn,0,cap_status,0     ; بنفس توقيع child-exited
        .endif
    .endif
    ret
.endp
.proc cap_io_cb , _ch:gpointer, _cond:gint, _isErr:gint
    local nread:gpointer, e:gpointer, _st:gint
.shadow
    @@:
    mov nread,0
    mov e,0
    invoke g_io_channel_read_chars,_ch,addr cap_buf,4096,addr nread,addr e
    mov _st,eax
    .if e
        invoke g_error_free,e
    .endif
    .if nread
        invoke cap_feed_vte,addr cap_buf,nread
        invoke build_log_append,addr cap_buf,nread,_isErr
    .endif
    .if _st==1                               ; G_IO_STATUS_NORMAL: تابع القراءة
        jmp @B
    .endif
    .if _st==3                               ; G_IO_STATUS_AGAIN: انتظر الحدث التالي
        mov eax,1
        ret
    .endif
    invoke g_io_channel_unref,_ch           ; EOF/ERROR: يُغلق الـ fd عند آخر unref
    invoke cap_part_done
    xor eax,eax                             ; FALSE: أزل المصدر
    ret
.endp
.proc cap_child_cb , _pid:gint, _status:gint, _d:gpointer
.shadow
    mov eax,_status
    mov cap_status,eax
    invoke cap_part_done
    ret
.endp
.proc spawn_run_capture , _argv:gpointer, _started:gpointer, _exited:gpointer, _hid:gpointer
    local pid:gint, fout:gint, ferr:gint, e:gpointer, _ch:gpointer
.shadow
    m2m cap_exited_fn,_exited
    m2m cap_started_fn,_started
    .if _hid
        mov rax,_hid
        mov gpointer ptr [rax],0            ; لا signal handler هنا
    .endif
    invoke build_log_reset
    mov e,0
    invoke g_spawn_async_with_pipes,Current_Prj_Path,_argv,0,G_SPAWN_SEARCH_PATH or G_SPAWN_DO_NOT_REAP_CHILD,0,0,addr pid,0,addr fout,addr ferr,addr e
    .if eax==0
        .if cap_started_fn
            invoke cap_started_fn,0,0,e,0   ; نفس معالجة الفشل في assemble_CallBack
        .endif
        .if e
            invoke g_error_free,e
        .endif
        xor eax,eax
        ret
    .endif
    mov cap_pending,3
    mov cap_status,0
    mov _ch,rv(g_io_channel_unix_new,fout)
    invoke g_io_channel_set_close_on_unref,_ch,TRUE
    invoke g_io_channel_set_encoding,_ch,0,0
    invoke g_io_channel_set_flags,_ch,2,0            ; G_IO_FLAG_NONBLOCK
    invoke g_io_add_watch,_ch,25,addr cap_io_cb,0    ; IN|ERR|HUP ، المعامل 0 = stdout
    mov _ch,rv(g_io_channel_unix_new,ferr)
    invoke g_io_channel_set_close_on_unref,_ch,TRUE
    invoke g_io_channel_set_encoding,_ch,0,0
    invoke g_io_channel_set_flags,_ch,2,0
    invoke g_io_add_watch,_ch,25,addr cap_io_cb,1    ; 1 = stderr
    invoke g_child_watch_add,pid,addr cap_child_cb,0
    .if cap_started_fn
        invoke cap_started_fn,0,pid,0,0
    .endif
    mov eax,1
    ret
.endp	
	
	
.code
   .proc appstrv , v__:gpointer,s__:gpointer
		local v__ind:gpointer
		local v__i:gpointer
 	.shadow
		m2m v__ind,v__
		mov v__i,0
 
		xor rax,rax
		.if v__ind
		    @@:
		    mov rcx,v__ind
		    .if gpointer ptr [rcx]
		       add v__ind,sizeof gpointer
		       inc v__i
		       jmp @B 
		    .endif
		.endif
		.if	v__i
			add v__i,2
			mov rax,v__i
			mov rcx,sizeof gpointer
			mul rcx
			invoke g_malloc0,rax
			mov rdx,rax
			mov rcx,v__
		    @@:
		    .if gpointer ptr [rcx]	
		    	mov r10,gpointer ptr [rcx]	    	
		    	mov gpointer ptr [rax],r10	    	
		       add rcx,sizeof gpointer
		       add rax,sizeof gpointer
		       jmp @B 
		    .endif
	    	mov r10,s__	    	
	    	mov gpointer ptr [rax],r10	
	    	add rax,sizeof gpointer   
	    	mov gpointer ptr [rax],0 
	    	mov rax,rdx	
		.else
			xor rax,rax
		.endif
		ret
	.endp 
	    
    
	.DATA
    	spawn_run_handler_id		gulong	0	
    .CODE
IF 		@Platform EQ 1	;	Win64
    .proc spawn_run , spawn_launch:gpointer,spawn_function:QWORD,exited_function:QWORD,H_function:QWORD
        local io_channelOut:gpointer
        local error:gpointer
	.shadow
     ;   @@:
	;	.if m_bRunThread
	;		jmp @B
	;	.endif
		.if	spawn_function
			m2m m_lpProcessStartedCallBack,spawn_function
		.endif	
		.if	exited_function
			m2m m_lpProcessExitedCallBack,exited_function 
		.endif	
		mov rax,H_function
		w_terminal_StartChildProcess(spawn_launch,eax)
	.endp

    .proc spawn_run_ex2 ,spawn_launch:gpointer,spawn_launch_opt:gpointer,spawn_function:gpointer,spawnerr_function:gpointer, H_function:gpointer
    .shadow
        .if spawn_launch==0
            ret
        .endif
         @@:
        .if spawn_launch_opt
		    w_terminal_Init_Output_From_StdOut()
		    w_terminal_Get_Output_From_StdOut(spawn_launch)
		    spawn_launch_optExLoop:
		        mov rax,spawn_launch_opt
		        mov rax,gpointer ptr [rax]
		        .if rax
		        	.if byte ptr [rax]
			            ;-----------------------------------------------------------
			            w_terminal_Add_Space_To_Buf_StdOut()
			            w_terminal_LaunchAndGetOutput(rax)
			            ;--------------------------------------------------------------                             
		        	.endif  
			        add spawn_launch_opt,sizeof gpointer
			        jmp spawn_launch_optExLoop
		        .endif  
            @@:
			.if m_bRunThread
				jmp @B
			.endif
			w_terminal_Initialisation()
			spawn_run(addr w_terminal_lastOutputStdOut,spawn_function,spawnerr_function,H_function)       
        .else
        	w_terminal_Initialisation()
        	spawn_run(spawn_launch,spawn_function,spawnerr_function,H_function) 
        .endif
    .endp 

ELSEIF 	@Platform EQ 3	;	ELF64
		Terminal_PrintV macro str___@
		 	invoke vte_terminal_feed,WTerminal,str___@,-1   	
		endm
		Terminal_Print_Line macro str___@
		 	invoke vte_terminal_feed,WTerminal,str$(<13,10,str___@>),-1 
		endm
		Terminal_Print_LineL macro str___@
		 	invoke vte_terminal_feed,WTerminal,str$(<13,10,str___@,13,10>),-1 
		endm
		Terminal_Print macro str___@
		 	invoke vte_terminal_feed,WTerminal,str$(str___@),-1 
		endm


    .proc spawn_run , spawn_launch:gpointer,spawn_function:QWORD,exited_function:QWORD,H_function:QWORD
        local io_channelOut:gpointer
        local error:gpointer
	.shadow
	    .if spawn_capture
        mov spawn_capture,0
        invoke spawn_run_capture,spawn_launch,spawn_function,exited_function,H_function
        ret
    .endif
		    mov error,0
		    mov spawn_run_handler_id,0
			.if exited_function 
				.if H_function
					invoke g_signal_connect_data,WTerminal ,str$("child-exited"),exited_function,0,0,0
					mov rcx,H_function
					mov gpointer ptr [rcx],rax
				.endif
			.endif

			mov WTerminal_child_pid,0
		  ;  invoke vte_terminal_spawn_sync ,WTerminal,0,0,spawn_launch,0,G_SPAWN_SEARCH_PATH or G_SPAWN_DO_NOT_REAP_CHILD,\
		  ;  								0,0,addr WTerminal_child_pid,0,  addr error  
		    invoke vte_terminal_spawn_async,WTerminal,0,0,spawn_launch,0,G_SPAWN_SEARCH_PATH or G_SPAWN_DO_NOT_REAP_CHILD,\
		    								0,0,0,-1,0,spawn_function,0			 		
    .endp 
  
    ;   how to use spawn_run_ex2:
    ;   .data
    ;       argstr01    db  'gcc -o out main.o ',0
    ;       argstr02    db  'pkg-config --cflags --libs gtk+-3.0',0
    ;       argstr03    db  'pkg-config --cflags --libs cairo',0
    ;       argv        gpointer argstr02,argstr03,0
    ;   .code
    ;       invoke spawn_run_ex2,addr argstr01,addr argv,addr callback_stdout_wach,addr callback_stderr_wach
    ;       mov exitcode,rax
    .proc spawn_run_ex2 ,spawn_launch:gpointer,spawn_launch_opt:gpointer,spawn_function:gpointer,spawnerr_function:gpointer, H_function:gpointer
        local pspawn_launch_opt:gpointer
        local argcp:gpointer
        local argvp:gpointer
        local argcpopt:gpointer
        local argvpopt:gpointer
        local argcpt:gpointer
        local argvpt:gpointer
        local argvects:gpointer
        local argvectsindex:gpointer
        local argvptindex:gpointer
        local error:gpointer
        local standard_output:gpointer
        local standard_error:gpointer
        local exit_status:gpointer
        local retv:gpointer
        local errstr:gpointer

    .shadow
        .if spawn_launch==0
            ret
        .endif
        mov argcp,0
        mov argcpopt,0
        mov argcpt,0
        mov error,0

        invoke g_shell_parse_argv,spawn_launch,addr argcp,addr argvp,addr error
        .if rax==0
            mov rax,error
            invoke printf,str$(<13,10,"g_shell_parse_argv error[%d]:{%s}">),QWORD PTR [rax],QWORD PTR [rax+8]
            xor rax,rax
            ret        
        .endif
        .if argcp ==0
            ret
        .endif        
        invoke g_malloc0,2048
        mov argvpt,rax
        mov argvptindex,rax
        
        mov rcx,argvp
        @@:
		    mov rdx,gpointer ptr [rcx]
		    mov gpointer ptr [rax],rdx
		    add rcx,sizeof gpointer
		    add rax,sizeof gpointer
		    dec argcp
		    cmp argcp,0
        jne @B

        mov gpointer ptr [rax],0
        mov argvptindex,rax   
        .if spawn_launch_opt
            invoke g_malloc0,16*(sizeof gpointer)
            mov argvects,rax
            mov argvectsindex,rax
            mov gpointer ptr [rax],0
        spawn_launch_optExLoop:
            mov rax,spawn_launch_opt
            mov rax,gpointer ptr [rax]
            .if rax
                mov pspawn_launch_opt,rax
                    ;-----------------------------------------------------------
                    mov error,0
                    mov standard_output,0
                    invoke g_spawn_command_line_sync,pspawn_launch_opt,addr standard_output,addr standard_error,addr exit_status,addr error
                    .if rax==0
                        mov rax,error
                        mov rcx,QWORD PTR [rax+8]
                        mov errstr,rcx
                       invoke printf,str$(<13,10,"g_spawn_command_line_sync error[%d]:{%s}">),QWORD PTR [rax],errstr
                       invoke vte_terminal_feed,WTerminal,errstr,-1 
                        xor rax,rax
                        ret        
                    .endif 
                    mov rax,standard_error
                    .if byte ptr [rax]
						invoke vte_terminal_feed,WTerminal,str$(<13,10,"OPT ERR:">),-1                    	
						invoke vte_terminal_feed,WTerminal,standard_error,-1 
                    .endif
                    mov error,0
                    invoke g_shell_parse_argv,standard_output,addr argcpopt,addr argvpopt,addr error
                    .if rax==0
                        mov rax,error
                         mov rcx,QWORD PTR [rax+8]
                        mov errstr,rcx
                       invoke vte_terminal_feed,WTerminal,str$(<13,10,"OPT ERR:">),-1 
                       invoke vte_terminal_feed,WTerminal,errstr,-1 
                       xor rax,rax
                        ret        
                    .endif
                    mov rcx,argvpopt
                    mov rax,argvectsindex
                    mov gpointer ptr [rax],rcx
                    mov gpointer ptr [rax+sizeof gpointer],0
                    add argvectsindex,sizeof gpointer
                    mov rax,argvptindex
                    .if argcpopt
                        mov rcx,argvpopt
                        @@:
                        mov rdx,gpointer ptr [rcx]
                        mov gpointer ptr [rax],rdx
                        add rcx,sizeof gpointer
                        add rax,sizeof gpointer
                        dec argcpopt
                        cmp argcpopt,0
                        jne @B
                    .endif
                    mov gpointer ptr [rax],0
                    mov argvptindex,rax
                    ;--------------------------------------------------------------                             
                add spawn_launch_opt,sizeof gpointer
                jmp spawn_launch_optExLoop
            .endif  
            mov retv,rv( spawn_run,argvpt ,spawn_function,spawnerr_function,H_function)
            mov rax,argvects
            mov argvectsindex,rax            
            @@:
            mov rax,argvectsindex
            mov rax,gpointer ptr [rax]
            .if rax
                invoke g_strfreev,rax                                      
                add argvectsindex,sizeof gpointer
                jmp @B
            .endif     
            invoke g_free,argvects
         .else
            mov retv,rv( spawn_run,argvpt ,spawn_function,spawnerr_function,H_function)
        .endif                
        invoke g_free,argvpt
        mov rax,retv
        ret 
        
 
    .endp

     
ENDIF