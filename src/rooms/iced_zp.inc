; Iced or hot's variables: the network's (src/maths/net.inc) and the room's.
NMAXW   = 17                    ; 4 hidden x 3, then 5
rngL    ds 1
rngH    ds 1
nh      ds 1
nshift  ds 1
w2base  ds 1
n2      ds 1
WL      ds NMAXW
WH      ds NMAXW
XB      ds 3
HID     ds 5
DHL     ds 4
DHH     ds 4
dol     ds 1
doh     ds 1
tt      ds 1
outp    ds 1
acc0    ds 1
acc1    ds 1
acc2    ds 1
wi      ds 1
ti      ds 1
cnt     ds 1
jj      ds 1
kk      ds 1
wb      ds 1
inp     ds 2
rs      ds 16                   ; the room's state: see iced.inc
NUMBUF  = DHL                   ; 8 bytes for numbers turned into text, between jobs
