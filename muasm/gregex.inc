
g_regex_new             proto :VARARG
g_regex_match           proto :VARARG
g_match_info_matches    proto :VARARG
g_match_info_fetch      proto :VARARG
g_match_info_next       proto :VARARG
g_match_info_free       proto :VARARG
g_regex_unref           proto :VARARG
g_free                  proto :VARARG
g_error_free            proto :VARARG
g_match_info_fetch_pos 	proto :VARARG

G_REGEX_DEFAULT             equ 0
G_REGEX_CASELESS            equ 1 shl 0     ; 1 (0x00000001)
G_REGEX_MULTILINE           equ 1 shl 1     ; 2 (0x00000002)
G_REGEX_DOTALL              equ 1 shl 2     ; 4 (0x00000004)
G_REGEX_EXTENDED            equ 1 shl 3     ; 8 (0x00000008)
G_REGEX_ANCHORED            equ 1 shl 4     ; 16 (0x00000010)
G_REGEX_DOLLAR_ENDONLY      equ 1 shl 5     ; 32 (0x00000020)
G_REGEX_UNGREEDY            equ 1 shl 9     ; 512 (0x00000200)
G_REGEX_RAW                 equ 1 shl 11    ; 2048 (0x00000800)
G_REGEX_NO_AUTO_CAPTURE     equ 1 shl 12    ; 4096 (0x00001000)
G_REGEX_OPTIMIZE            equ 1 shl 13    ; 8192 (0x00002000)
G_REGEX_FIRSTLINE           equ 1 shl 18    ; 262144 (0x00040000)
G_REGEX_DUPNAMES            equ 1 shl 19    ; 524288 (0x00080000)
G_REGEX_NEWLINE_CR          equ 1 shl 20    ; 1048576 (0x00100000)
G_REGEX_NEWLINE_LF          equ 1 shl 21    ; 2097152 (0x00200000)
G_REGEX_NEWLINE_CRLF        equ (G_REGEX_NEWLINE_CR or G_REGEX_NEWLINE_LF)
G_REGEX_NEWLINE_ANYCRLF     equ (G_REGEX_NEWLINE_CR or (1 shl 22))
G_REGEX_BSR_ANYCRLF         equ 1 shl 23    ; 8388608 (0x00800000)
G_REGEX_JAVASCRIPT_COMPAT   equ 1 shl 25    ; 33554432 (0x02000000)


