// Computes R2 = R0 * R1
// Algorithm: sum = 0; while (R1 > 0) { sum += R0; R1--; }

// Initialize sum = 0
@sum        // Use a variable called "sum"
M=0         // sum = 0

(LOOP)
// Check if R1 == 0
@R1
D=M         // D = R1
@END
D;JEQ       // If R1 == 0, done

// sum = sum + R0
@sum
D=M         // D = sum
@R0
D=D+M       // D = sum + R0
@sum
M=D         // sum = D (store new sum)

// R1 = R1 - 1
@R1
M=M-1       // Decrement R1

// Repeat
@LOOP
0;JMP

(END)
// Copy sum to R2
@sum
D=M
@R2
M=D

// Terminate
(FINISH)
@FINISH
0;JMP