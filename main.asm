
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
			
xor rax,rax
open_chooser_dialog(rax, GTK_FILE_CHOOSER_ACTION_SELECT_FOLDER, FALSE)
xor rax,rax
comment @
open_chooser_dialog(rax, GTK_FILE_CHOOSER_ACTION_OPEN, TRUE);• اختيار ملفات متعددة:
xor rax,rax
open_chooser_dialog(rax, GTK_FILE_CHOOSER_ACTION_SELECT_FOLDER, FALSE);• اختيار مجلد واحد:
xor rax,rax
open_chooser_dialog(rax, GTK_FILE_CHOOSER_ACTION_SELECT_FOLDER, TRUE);• اختيار مجلدات متعددة:
@
			
			          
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
  	
