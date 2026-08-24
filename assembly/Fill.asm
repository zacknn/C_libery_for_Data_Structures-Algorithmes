// Turns screen black when key pressed, white otherwise

(CHECK_KEY)
// Read the keyboard
@KBD
D=M         // D = keyboard value (0 if no key)

// If key pressed, go to BLACK
@BLACK
D;JNE       // If D != 0, key is pressed

// If no key, go to WHITE
@WHITE
0;JMP       // Unconditional jump

(BLACK)
// Fill entire screen with black (all 1s)
@SCREEN
D=A         // D = SCREEN (base address, 16384)
@i
M=D         // i = SCREEN (our counter)

(BLACK_LOOP)
@i
D=M         // D = i
@KBD
D=D-A       // D = i - KBD (should be < 0 if we haven't reached KBD)
@CHECK_KEY
D;JGE       // If i >= KBD, done with this frame

// Set current screen word to -1 (all 1s = black)
@i
A=M         // A = i (current address)
M=-1        // RAM[i] = -1 (all bits 1)

// i = i + 1
@i
M=M+1

// Repeat
@BLACK_LOOP
0;JMP

(WHITE)
// Fill entire screen with white (all 0s)
@SCREEN
D=A
@i
M=D         // i = SCREEN

(WHITE_LOOP)
@i
D=M
@KBD
D=D-A
@CHECK_KEY
D;JGE       // If i >= KBD, done

// Set current screen word to 0 (white)
@i
A=M
M=0         // RAM[i] = 0

// i = i + 1
@i
M=M+1

@WHITE_LOOP
0;JMP