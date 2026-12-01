; Twenty questions' variables.
        include "animals_zp0.inc"
AQAT    ds 1                    ; the node the game is at
AQST    ds 1                    ; what it is doing: AQS_
AQPA    ds 1                    ; the animal chosen from the list,
AQPQ    ds 1                    ; and the question
AQNODES ds 1                    ; nodes in the tree
AQKNOWN ds 1                    ; animals it knows
AQKIND  ds 1                    ; the node it is at: a question 0-12, or 128 + an animal
AQP     ds 1                    ; where the next character goes, putting a line together
AQR     ds 1                    ; the recipe in hand
