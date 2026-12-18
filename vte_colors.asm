
	.proc Init_VteControls, b:gpointer
		local w:gpointer
		local _c:GdkRGBA
		.shadow
		movsd xmm0, Settings_VTE_BG_red
		movsd _c.red, xmm0
		movsd xmm0, Settings_VTE_BG_green
		movsd _c.green, xmm0
		movsd xmm0, Settings_VTE_BG_blue
		movsd _c.blue, xmm0
		movsd xmm0, Settings_VTE_BG_alpha
		movsd _c.alpha, xmm0
		mov w, rv(gtk_builder_get_object, b, "BG_color")
		invoke gtk_color_chooser_set_rgba, w, addr _c
		movsd xmm0, Settings_VTE_cursor_red
		movsd _c.red, xmm0
		movsd xmm0, Settings_VTE_cursor_green
		movsd _c.green, xmm0
		movsd xmm0, Settings_VTE_cursor_blue
		movsd _c.blue, xmm0
		movsd xmm0, Settings_VTE_cursor_alpha
		movsd _c.alpha, xmm0
		mov w, rv(gtk_builder_get_object, b, "cursor_color")
		invoke gtk_color_chooser_set_rgba, w, addr _c
		mov w, rv(gtk_builder_get_object, b, "cursor_shape")
		invoke gtk_combo_box_set_active, w, Settings_VTE_cursor_shape
		mov w, rv(gtk_builder_get_object, b, "cursor_blnkMode")
		invoke gtk_combo_box_set_active, w, Settings_VTE_cursor_blnkMode
	.endp
	.proc read_color_btn, b:gpointer, _name:gpointer, pc:gpointer
		local btn:gpointer
		.shadow
		mov btn, rv(gtk_builder_get_object, b, _name)
		invoke gtk_color_chooser_get_rgba, btn, pc
	.endp
	.proc draw_checker_and_text, cr:gpointer, w:sdword, h:sdword, sample:gpointer
		local x:sdword, y:sdword
		local _dx:real8, dy:real8, ty:real8
	.shadow
		mov y, 0
		.while 1
		    mov eax, y
		    .break .if eax >= h
		    mov x, 0
		    .while 1
		        mov eax, x
		        .break .if eax >= w
		        mov eax, x
		        shr eax, 3
		        mov ecx, y
		        shr ecx, 3
		        add eax, ecx
		        test eax, 1
		        .if ZERO?
		            cairo_set_source_rgb(cr, FP8(0.22), FP8(0.24), FP8(0.28))
		        .else
		            cairo_set_source_rgb(cr, FP8(0.78), FP8(0.80), FP8(0.84))
		        .endif
		        cvtsi2sd xmm0, x
		        movsd _dx, xmm0
		        cvtsi2sd xmm1, y
		        movsd dy, xmm1
		        cairo_rectangle(cr, _dx, dy, FP8(8.0), FP8(8.0))
		        cairo_fill(cr)
		        add x, 8
		    .endw
		    add y, 8
		.endw
		cairo_select_font_face(cr, "Monospace", 0, 1)
		cairo_set_font_size(cr, FP8(15.0))
		cairo_set_source_rgba(cr, FP8(1.0), FP8(0.90), FP8(0.35), FP8(0.95))
		cvtsi2sd xmm0, h
		mulsd    xmm0, FP8(0.62)
		movsd    ty, xmm0
		cairo_move_to(cr, FP8(12.0), ty)
		cairo_show_text(cr, sample)
	.endp
	.proc on_draw_vte_bg_preview, widget:gpointer, cr:gpointer, b:gpointer
		local w:sdword, h:sdword
		local wd:real8, hd:real8
		local _c:GdkRGBA
		.shadow
		mov w, rvI4(gtk_widget_get_allocated_width, widget)
		mov h, rvI4(gtk_widget_get_allocated_height, widget)
		draw_checker_and_text(cr, w, h, "MOV RAX, [RSP+16]")

		invoke read_color_btn, b, "BG_color", addr _c
		cvtsi2sd xmm0, w
		movsd wd, xmm0
		cvtsi2sd xmm0, h
		movsd hd, xmm0
		cairo_set_source_rgba(cr, _c.red, _c.green, _c.blue, _c.alpha)
		cairo_rectangle(cr, FP8(0.0), FP8(0.0), wd, hd)
		cairo_fill(cr)
		mov rax, FALSE
	.endp
	.proc on_draw_vte_cursor_preview, widget:gpointer, cr:gpointer, b:gpointer
		local w:sdword, h:sdword, shape:sdword, shape_cmb:gpointer
		local wd:real8, hd:real8, y25:real8, y50:real8, y64:real8, y72:real8
		local _c:GdkRGBA
		.shadow
		mov w, rvI4(gtk_widget_get_allocated_width, widget)
		mov h, rvI4(gtk_widget_get_allocated_height, widget)
		cvtsi2sd xmm0, w
		movsd wd, xmm0
		cvtsi2sd xmm0, h
		movsd hd, xmm0

		movsd xmm0, hd
		mulsd xmm0, FP8(0.25)
		movsd y25, xmm0
		movsd xmm0, hd
		mulsd xmm0, FP8(0.50)
		movsd y50, xmm0
		movsd xmm0, hd
		mulsd xmm0, FP8(0.64)
		movsd y64, xmm0
		movsd xmm0, hd
		mulsd xmm0, FP8(0.72)
		movsd y72, xmm0

		cairo_set_source_rgb(cr, FP8(0.10), FP8(0.11), FP8(0.14))
		cairo_rectangle(cr, FP8(0.0), FP8(0.0), wd, hd)
		cairo_fill(cr)

		cairo_select_font_face(cr, "Monospace", 0, 1)
		cairo_set_font_size(cr, FP8(16.0))
		cairo_set_source_rgb(cr, FP8(0.90), FP8(0.92), FP8(0.95))
		cairo_move_to(cr, FP8(14.0), y64)
		cairo_show_text(cr, "abc_123")

		invoke read_color_btn, b, "cursor_color", addr _c

		mov shape_cmb, rv(gtk_builder_get_object, b, "cursor_shape")
		mov shape, rvI4(gtk_combo_box_get_active, shape_cmb)

		cairo_set_source_rgba(cr, _c.red, _c.green, _c.blue, _c.alpha)
		.if shape == 1
			cairo_rectangle(cr, FP8(50.0), y25, FP8(2.5), y50)
		.elseif shape == 2
			cairo_rectangle(cr, FP8(50.0), y72, FP8(10.0), FP8(3.0))
		.else
			cairo_rectangle(cr, FP8(50.0), y25, FP8(10.5), y50)
		.endif
		cairo_fill(cr)
		mov rax, FALSE
	.endp
	.proc on_vte_bg_color_set, widget:gpointer, user_data:gpointer
		local area:gpointer
		local _c:GdkRGBA
		.shadow
		invoke gtk_color_chooser_get_rgba, widget, addr _c

		movsd xmm0, _c.red
		movsd Settings_VTE_BG_red, xmm0
		movsd vte_background.red, xmm0
		movsd xmm0, _c.green
		movsd Settings_VTE_BG_green, xmm0
		movsd vte_background.green, xmm0
		movsd xmm0, _c.blue
		movsd Settings_VTE_BG_blue, xmm0
		movsd vte_background.blue, xmm0
		movsd xmm0, _c.alpha
		movsd Settings_VTE_BG_alpha, xmm0
		movsd vte_background.alpha, xmm0

	IF @Platform EQ ELF64
		.if WTerminal
			invoke vte_terminal_set_color_background, WTerminal, addr vte_background
		.endif
	ENDIF
		mov area, rv(gtk_builder_get_object, user_data, "vte_bg_preview")
		invoke gtk_widget_queue_draw, area
	.endp

	.proc on_vte_cursor_color_set, widget:gpointer, user_data:gpointer
		local area:gpointer
		local _c:GdkRGBA
		.shadow
		invoke gtk_color_chooser_get_rgba, widget, addr _c

		movsd xmm0, _c.red
		movsd Settings_VTE_cursor_red, xmm0
		movsd vte_color_cursor.red, xmm0
		movsd xmm0, _c.green
		movsd Settings_VTE_cursor_green, xmm0
		movsd vte_color_cursor.green, xmm0
		movsd xmm0, _c.blue
		movsd Settings_VTE_cursor_blue, xmm0
		movsd vte_color_cursor.blue, xmm0
		movsd xmm0, _c.alpha
		movsd Settings_VTE_cursor_alpha, xmm0
		movsd vte_color_cursor.alpha, xmm0

	IF @Platform EQ ELF64
		.if WTerminal
			invoke vte_terminal_set_color_cursor, WTerminal, addr vte_color_cursor
		.endif
	ENDIF
		mov area, rv(gtk_builder_get_object, user_data, "vte_cursor_preview")
		invoke gtk_widget_queue_draw, area
	.endp

	.proc on_vte_cursor_shape_changed, widget:gpointer, user_data:gpointer
		local area:gpointer
		.shadow
		invoke gtk_combo_box_get_active, widget
		test eax, eax
		js @F
		mov Settings_VTE_cursor_shape, eax
	IF @Platform EQ ELF64
		.if WTerminal
			invoke vte_terminal_set_cursor_shape, WTerminal, Settings_VTE_cursor_shape
		.endif
	ENDIF
		mov area, rv(gtk_builder_get_object, user_data, "vte_cursor_preview")
		invoke gtk_widget_queue_draw, area
	@@:
	.endp

	.proc on_vte_cursor_blink_changed, widget:gpointer, user_data:gpointer
		.shadow
		invoke gtk_combo_box_get_active, widget
		test eax, eax
		js @F
		mov Settings_VTE_cursor_blnkMode, eax
	IF @Platform EQ ELF64
		.if WTerminal
			invoke vte_terminal_set_cursor_blink_mode, WTerminal, Settings_VTE_cursor_blnkMode
		.endif
	ENDIF
	@@:
	.endp

