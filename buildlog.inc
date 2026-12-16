.proto g_ptr_array_remove_index,g_ptr_array_new,g_ptr_array_find,g_ptr_array_add,g_match_info_fetch_named,atoi,g_canonicalize_filename,g_regex_replace_literal
    Files_Get_OFile_From_Name proto :gpointer
.data
    build_log_out   gpointer 0          ; GString* لـ stdout
    build_log_err   gpointer 0          ; GString* لـ stderr
    build_log_lock  dq 0                ; GMutex ساكن
    build_log_on    gint 0              ; يستعمله Windows فقط
    empty_s         db 0
    nl_str          db 10,0
    cat_error       db "error",0
    cat_warning     db "warning",0
    err_bufs        gpointer 0          ; GPtrArray فيه الـ buffers التي وُضعت عليها علامات

    ; قواعد التحليل: مجموعات مسمّاة file/line/kind/msg
    rx_gcc  db "^(?<file>.+?):(?<line>\d+)(?::\d+)?:\s*(?<kind>fatal error|[Ee]rror|[Ww]arning)\s*:?\s*(?<msg>.*)$",0
    rx_masm db "^\s*(?<file>.+?)\((?<line>\d+)(?:,\d+)?\)\s*:\s*(?<kind>fatal error|[Ee]rror|[Ww]arning)\s*(?<msg>.*)$",0
    esc_rx   gpointer 0
    esc_pat  db "\x1b\[[0-9\x3b]*[A-Za-z]",0        ; رموز ANSI (\x3b = الفاصلة المنقوطة)
    err_rules gpointer rx_gcc, rx_masm, 0
    err_rx    gpointer 0, 0, 0          ; GRegex مترجمة (كسولاً)
.code
;---------------------------------------------------------------- السجل
.proc build_log_gs , _isErr:gint
.shadow
    .if _isErr
        .if build_log_err==0
            mov build_log_err,rv(g_string_new,0)
        .endif
        mov rax,build_log_err
    .else
        .if build_log_out==0
            mov build_log_out,rv(g_string_new,0)
        .endif
        mov rax,build_log_out
    .endif
    ret
.endp
.proc build_log_append , _s:gpointer, _n:gpointer, _isErr:gint     ; بطول معروف (Linux)
    local _gs:gpointer
.shadow
    invoke g_mutex_lock,addr build_log_lock
    mov _gs,rv(build_log_gs,_isErr)
    invoke g_string_append_len,_gs,_s,_n
    invoke g_mutex_unlock,addr build_log_lock
    ret
.endp
.proc build_log_append_z , _s:gpointer, _isErr:gint                 ; نص منتهٍ بـ NUL (Windows)
    local _gs:gpointer
.shadow
    .if build_log_on==0
        ret
    .endif
    invoke g_mutex_lock,addr build_log_lock
    mov _gs,rv(build_log_gs,_isErr)
    invoke g_string_append,_gs,_s
    invoke g_mutex_unlock,addr build_log_lock
    ret
.endp
.proc build_log_reset
.shadow
    invoke g_mutex_lock,addr build_log_lock
    .if build_log_out
        invoke g_string_truncate,build_log_out,0
    .endif
    .if build_log_err
        invoke g_string_truncate,build_log_err,0
    .endif
    invoke g_mutex_unlock,addr build_log_lock
    ret
.endp
.proc build_log_get                         ; نص جديد = stdout + stderr (حرّره بـ g_free)
    local a:gpointer, b:gpointer, r:gpointer
.shadow
    invoke g_mutex_lock,addr build_log_lock
    lea rax,empty_s
    mov a,rax
    mov b,rax
    mov rax,build_log_out
    .if rax
        mov rax,gpointer ptr [rax]          ; GString.str
        mov a,rax
    .endif
    mov rax,build_log_err
    .if rax
        mov rax,gpointer ptr [rax]
        mov b,rax
    .endif
    mov r,rv(g_strconcat,a,addr nl_str,b,0)
    ;mov r,rv(g_strconcat,a,b,0)
    invoke g_mutex_unlock,addr build_log_lock
    mov rax,r
    ret
.endp
;---------------------------------------------------------------- العلامات
.proc asm_free_cb , p:gpointer
.shadow
    invoke g_free,p
    ret
.endp
.proc asm_error_tooltip , attrs:gpointer, _mark:gpointer, ud:gpointer
.shadow
    invoke g_object_get_data,_mark,str$("msg")
    invoke g_strdup,rax                     ; GTK يحرّر النتيجة
    ret
.endp
.proc asm_errors_setup_view , _view:gpointer    ; استدعِها لكل GtkSourceView عند إنشائه
    local a:gpointer, rgba:GdkRGBA
.shadow
    invoke gtk_source_view_set_show_line_marks,_view,TRUE
    mov a,rv(gtk_source_mark_attributes_new)
    invoke gtk_source_mark_attributes_set_icon_name,a,str$("dialog-error")
    invoke gdk_rgba_parse,addr rgba,str$("rgba(255,0,0,0.20)")
    invoke gtk_source_mark_attributes_set_background,a,addr rgba
    invoke g_signal_connect_data,a,str$("query-tooltip-text"),addr asm_error_tooltip,0,0,0
    invoke gtk_source_view_set_mark_attributes,_view,addr cat_error,a,10
    mov a,rv(gtk_source_mark_attributes_new)
    invoke gtk_source_mark_attributes_set_icon_name,a,str$("dialog-warning")
    invoke gdk_rgba_parse,addr rgba,str$("rgba(255,200,0,0.20)")
    invoke gtk_source_mark_attributes_set_background,a,addr rgba
    invoke g_signal_connect_data,a,str$("query-tooltip-text"),addr asm_error_tooltip,0,0,0
    invoke gtk_source_view_set_mark_attributes,_view,addr cat_warning,a,9
    ret
.endp
.proc asm_errors_clear
    local b:gpointer, it1:GtkTextIter, it2:GtkTextIter
.shadow
    .if err_bufs
        @@:
        mov rax,err_bufs
        .if dword ptr [rax+8]               ; GPtrArray.len
            invoke g_ptr_array_remove_index,err_bufs,0      ; يعيد العنصر المحذوف
            mov b,rax
            invoke gtk_text_buffer_get_bounds,b,addr it1,addr it2
            invoke gtk_source_buffer_remove_source_marks,b,addr it1,addr it2,addr cat_error
            invoke gtk_source_buffer_remove_source_marks,b,addr it1,addr it2,addr cat_warning
            invoke g_object_unref,b
            jmp @B
        .endif
    .endif
    ret
.endp

.proc build_errors_find_ofile , _full:gpointer      ; يعيد OFile* أو 0
    local idx:gpointer, o:gpointer, p:gpointer, c1:gpointer, c2:gpointer, r:gint
.shadow
    mov c1,rv(g_canonicalize_filename,_full,0)
    m2m idx,Current_Prj_OFiles
    .if idx
        @@:
        mov rax,idx
        mov rax,gpointer ptr [rax]
        .if rax
            mov o,rax
            .if [rax].OFile.Path
                mov p,rv(g_build_filename,[rax].OFile.Path,[rax].OFile.FileName,0)
            .else
                mov rax,o
                .if [rax].OFile.Dir
                    mov p,rv(g_build_filename,Current_Prj_Path,[rax].OFile.Dir,[rax].OFile.FileName,0)
                .else
                    mov rax,o
                    mov p,rv(g_build_filename,Current_Prj_Path,[rax].OFile.FileName,0)
                .endif
            .endif
            mov c2,rv(g_canonicalize_filename,p,0)
            invoke g_free,p
            IF @Platform EQ 1
                invoke g_ascii_strcasecmp,c1,c2
            ELSE
                invoke g_strcmp0,c1,c2
            ENDIF
            mov r,eax
            invoke g_free,c2
            .if r==0
                invoke g_free,c1
                mov rax,o
                ret
            .endif
            add idx,sizeof gpointer
            jmp @B
        .endif
    .endif
    invoke g_free,c1
    xor eax,eax
    ret
.endp

.proc build_errors_mark , _file:gpointer, _line:gint, _kind:gpointer, _msg:gpointer
    local full:gpointer, ofile:gpointer, sbuf:gpointer, cat:gpointer
    local it:GtkTextIter, m:gpointer, txtc:gpointer
.shadow
    .if _line==0
        ret
    .endif
    invoke g_path_is_absolute,_file
    .if eax
        mov full,rv(g_strdup,_file)
    .else
        mov full,rv(g_build_filename,Current_Prj_Path,_file,0)
    .endif
    mov ofile,rv(build_errors_find_ofile,full)
    invoke g_free,full
    .if ofile==0
        ret
    .endif
    mov rcx,ofile
    mov rax,[rcx+7*8];.OFile.buffer;[rax].OFile.buffer
    mov sbuf,rax
    .if sbuf==0
        ret
    .endif
    ;mov ofile,rv(Files_Get_OFile_From_Name,full)
    ;invoke g_free,full
    ;.if ofile==0
    ;    ret                                 ; الملف غير مفتوح
    ;.endif
    ; mov sbuf,<GtkSourceBuffer الخاص بهذا الـ OFile>   ← عدّل حسب هيكلك
    .if err_bufs==0
        mov err_bufs,rv(g_ptr_array_new)
    .endif
    invoke g_ptr_array_find,err_bufs,sbuf,0
    .if eax==0
        invoke g_object_ref,sbuf
        invoke g_ptr_array_add,err_bufs,sbuf
    .endif
    dec _line
    invoke gtk_text_buffer_get_iter_at_line,sbuf,addr it,_line
    mov rax,_kind
    mov al,byte ptr [rax]
    or  al,20h
    .if al=="w"
        lea rax,cat_warning
    .else
        lea rax,cat_error
    .endif
    mov cat,rax
    mov m,rv(gtk_source_buffer_create_source_mark,sbuf,0,cat,addr it)
    mov txtc,rv(g_strdup,_msg)
    invoke g_object_set_data_full,m,str$("msg"),txtc,addr asm_free_cb
    ret
.endp
;---------------------------------------------------------------- التحليل
.proc build_errors_try_rules , _l:gpointer      ; eax=1 إن طابق سطراً
    local k:gpointer, mi:gpointer, rx:gpointer
    local f:gpointer, ln:gpointer, kd:gpointer, ms:gpointer
.shadow
    mov k,0
 @rule:
    mov rcx,k
    lea rdx,err_rules
    mov rax,gpointer ptr [rdx+rcx*8]
    test rax,rax
    jz @none
    lea rdx,err_rx
    mov rax,gpointer ptr [rdx+rcx*8]
    mov rx,rax
    .if rx==0
        mov rcx,k
        lea rdx,err_rules
        mov rax,gpointer ptr [rdx+rcx*8]
        mov rx,rv(g_regex_new,rax,0,0,0)
        mov rcx,k
        lea rdx,err_rx
        mov rax,rx
        mov gpointer ptr [rdx+rcx*8],rax
    .endif
    mov mi,0
    invoke g_regex_match,rx,_l,0,addr mi
    .if eax
        mov f, rv(g_match_info_fetch_named,mi,str$("file"))
        mov ln,rv(g_match_info_fetch_named,mi,str$("line"))
        mov kd,rv(g_match_info_fetch_named,mi,str$("kind"))
        mov ms,rv(g_match_info_fetch_named,mi,str$("msg"))
        invoke atoi,ln
        invoke build_errors_mark,f,eax,kd,ms
        invoke g_free,f
        invoke g_free,ln
        invoke g_free,kd
        invoke g_free,ms
        invoke g_match_info_free,mi
        mov eax,1
        ret
    .endif
    invoke g_match_info_free,mi                 ; يجب تحريره حتى عند عدم المطابقة
    inc k
    jmp @rule
 @none:
    xor eax,eax
    ret
.endp
.proc build_errors_process , _ud:gpointer
    local txt:gpointer, lines:gpointer, i:gpointer, clean:gpointer, slen:gpointer
.shadow
    mov build_log_on,0
    invoke asm_errors_clear
    mov txt,rv(build_log_get)
    .if esc_rx==0
        mov esc_rx,rv(g_regex_new,addr esc_pat,0,0,0)
    .endif
    mov slen,-1                                  ; gssize كامل 64 بت
    mov clean,rv(g_regex_replace_literal,esc_rx,txt,slen,0,addr empty_s,0,0)
    invoke g_free,txt
    mov rax,clean
    mov txt,rax
    mov lines,rv(g_strsplit,txt,addr nl_str,-1)
    mov rax,lines
    mov i,rax
    @@:
    mov rax,i
    mov rax,gpointer ptr [rax]
    .if rax
        invoke g_strchomp,rax                   ; يزيل \r
        invoke build_errors_try_rules,rax
        add i,sizeof gpointer
        jmp @B
    .endif
    invoke g_strfreev,lines
    invoke g_free,txt
    xor eax,eax                                 ; FALSE: تُنفَّذ مرة واحدة
    ret
.endp