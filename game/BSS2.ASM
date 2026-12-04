; GAME uninitialised DGROUP tail BSS2 (DGROUP D52Ah-D5B0h).
;
; C0L's BSSEND segment: 134 bytes of runtime workspace with no public symbols.

.286

DGROUP GROUP BSS2

BSS2 SEGMENT BYTE PUBLIC 'BSSEND'
    ORG 0
    db 134 dup (0)
BSS2 ENDS

    END
