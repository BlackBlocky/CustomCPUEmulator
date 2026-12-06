# Get two numbers
ADDI s0, zero, 10
ADDI s1, zero, 8

# s1 = -s1
NOT s1, s1
ADDI s1, s1, 1

# s0 - s1
ADD s0, s0, s1


ADDI s2, zero, 0
SLOWI s3, 123
ADD s5, s3, s0
SLOWI t0, 11
SLOWI t1, 22

RMODE 3
SLOWI t0, 20
SB t0, 0
SLOWI t0, 17
SB t0, 1
SLOWI t0, 37
SB t0, 2
SLOWI t0, 49
SB t0, 3

SLOWI t0, 20
SB t0, 0x10
SLOWI t0, 27
SB t0, 0x11
SLOWI t0, 35
SB t0, 0x12
SLOWI t0, 49
SB t0, 0x13

SLOWI t0, 0x10
