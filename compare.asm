# Find the absolute difference between 30 and 57
li $t0, 30
li $t1, 57
slt $t2, $t0, $t1
beq $t2, $zero, greater
sub $t3, $t1, $t0
j done
greater:
sub $t3, $t0, $t1
done:
add $t4, $t3, $zero
