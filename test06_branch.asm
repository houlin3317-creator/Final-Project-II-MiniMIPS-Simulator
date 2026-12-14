# Equal values: beq takes the branch; bne falls through.
li $t0, 5
li $t1, 5
beq $t0, $t1, equal
li $t2, 99
equal:
li $t2, 7
bne $t0, $t1, done
li $t3, 9
done:
