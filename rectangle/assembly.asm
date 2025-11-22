.text
.globl rectangle_round
rectangle_round:
        lw   a3, 0(a0)
        lw   a4, 4(a0)
        
        # AddRoundKey
        xor  a1, a1, a3
        xor  a2, a2, a4
        
                        # a1: [A1][A0]        # use to keep a0 till step 6
                        # a2: [A3][A2]        # use to keep a2 till 8
        srli a3, a1, 16 # a3: [0000][A1]      # use to keep a1 till 8
        srli a4, a2, 16 # a4: [0000][A3]      # use to keep a3 till 5
        not  a5, a3     # a5: [1111][~A1=T1] till 5
        and  a7, a5, a1 # a7: [A1][T2=~A1&A0]
        or   a6, a4, a5 # a6: [0000][T5=T1|A3] till 6
        xor  a6, a6, a1 # a6: [...][T6=A0⊕T5] till 12
        xor  a5, a4, a2 # a5: [...][T3=A2⊕A3] till 9
        xor  a1, a7, a5 # a1: [...][B0=T2⊕T3] a1=B0
        xor  a3, a3, a2 # a3: [...][T8=A1⊕A2] till 11
        xor  a2, a2, a6 # a2: [...][B1=A2⊕T6] a2=B1
        and  a4, a5, a6 # a4: [...][T9=T3&T6] till 10
        xor  a4, a4, a3 # a4: [...][B3=T8⊕T9] a4=B3
        or   a3, a3, a1 # a3: [...][T11=B0|T8]
        xor  a3, a3, a6 # a3: [...][B2=T6⊕T11] a3=B2

        # mask B0-B3 to ensure upper 16 bits are zero before rotation
        # probably we dont need to mask all of them but then keep track of upper part
        li   t2, 0xFFFF
        and  a1, a1, t2
        and  a2, a2, t2
        and  a3, a3, t2
        and  a4, a4, t2

        # C1 = B1 <<< 1 (a2)
        slli t0, a2, 1
        srli t1, a2, 15 # Shift right 16-1
        and  t0, t0, t2
        or   a2, t0, t1 # Combine for C1

        # C2 = B2 <<< 12 (a3)
        slli t0, a3, 12
        srli t1, a3, 4  # right 16-12
        and  t0, t0, t2
        or   a3, t0, t1

        # C3 = B3 <<< 13 (a4)
        slli t0, a4, 13
        srli t1, a4, 3  # right 16-13
        and  t0, t0, t2
        or   a4, t0, t1

        # [C1][C0] -> result in a1
        slli t0, a2, 16
        or   a1, a1, t0 # c0|(c1<<16)

        # [C3][C2] -> result in a3
        slli t0, a4, 16
        or   a3, a3, t0 # C2|(C3<<16)

        sw   a1, 0(a0)
        sw   a3, 4(a0)

        ret
