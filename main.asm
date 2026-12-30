
__Development_Phase	EQU 1
include main.inc
option evex:0
	TryRuntime
 	.proc main  ,largc:DWORD, largv:QWORD 
 	.Shadow
		TryInit() 	
		TRY
				gInit()
			.if largc > 1 
				mov rax,largv
				add rax,sizeof gpointer
				mov rax,[rax]
				mov Arg_Project,rax 
			.endif
			InitMainWindow()              
			gtk_main()
			gDestroy()
			@@:
			
	 
		CATCH
			call TryDump
		ENDTRY	
		xor rax,rax
		ret
  	.endp
end
  	
