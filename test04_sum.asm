# Sum 1 through 10
li $t0, 1
li $t1, 0
li $t2, 11
loop:
add $t1, $t1, $t0
addi $t0, $t0, 1
bne $t0, $t2, loop
