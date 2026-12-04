; PIZZA uninitialised DGROUP tail BSS2 (DGROUP 3337h-33C0h).
;
; C0L's BSSEND segment: 137 bytes (0x89) of runtime workspace with no
; public symbols.

.286

DGROUP GROUP BSS2

BSS2 SEGMENT BYTE PUBLIC 'BSSEND'
    ORG 0
    db 137 dup (0)
BSS2 ENDS

    END
