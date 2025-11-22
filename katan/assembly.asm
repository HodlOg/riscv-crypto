.text
.globl katan32_round
katan32_round:
        lw   a3,0(a1) # Load L2
        lw   a4,0(a0) # Load L1

        srli a4,a4,19
        li   a2,0x1FFF
        and  a4,a4,a2
        li   a2,0x7FFFF
        and  a3,a3,a2
        
        # fb = L2[18] ^ L2[7] ^ (L2[12] & L2[10]) ^ (L2[8] & L2[3]) ^ kb
        srli a2,a3,18
        srli a5,a3,7
        xor  a2,a2,a5 # L2[18] ^ L2[7]
        srli a5,a3,12
        srli a6,a3,10
        and  a5,a5,a6 # L2[12] & L2[10]
        srli a6,a3,8
        srli a7,a3,3
        and  a6,a6,a7 # L2[8] & L2[3]
        xor  a2,a2,a5
        xor  a2,a2,a6
        andi a2,a2,1  # get the lsb
        xori a2,a2,1
        
        li   a5,0x1FFF
        slli a6,a4,1
        and  a6,a6,a5
        or   a2,a2,a6
        sw   a2,0(a0)
        
        # fa = L1[12] ^ L1[7] ^ (L1[8] & L1[5]) ^ (L1[3] & IR)
        srli a2,a4,5
        srli a5,a4,12
        srli a6,a4,7
        srli a0,a4,8
        xor  a5,a5,a6
        and  a0,a0,a2
        srli a2,a4,3
        xor  a5,a5,a0
        xor  a5,a5,a2
        
        li   a2,0x7FFFF
        slli a3,a3,1
        and  a4,a3,a2
        andi a5,a5,1
        or   a5,a5,a4
        sw   a5,0(a1)

        ret