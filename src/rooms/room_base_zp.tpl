; The common part of a room's variables: room_base.tpl's. 37 bytes.
ZZROOM  ds 1                    ; 0 the help page, 1 the room
ZZHALF  ds 1                    ; help: half lines drawn. Room: the line in hand, 0 to build, 1 its left half next, 2 its right
ZZDIRTY ds 2                    ; the lines asked for: line n is bit n & 7 of byte n >> 3
ZZLN    ds 1                    ; the line in hand
ZZJOB   ds 1                    ; what the work is doing
ZZK     ds 1                    ; the clear's column
ZZT     ds 2                    ; scratch
ZZRNG   ds 2                    ; the shift register
ZZNUM   ds 2                    ; a number for QQDec
ZZLINE  ds 24                   ; the line in hand
