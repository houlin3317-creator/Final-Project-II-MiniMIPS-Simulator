# Attempt writes to $zero with three instructions.
li $zero, 99
li $t0, 7
add $zero, $t0, $t0
addi $zero, $zero, 1
add $t1, $zero, $t0
