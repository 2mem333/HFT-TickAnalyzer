    .text
    .globl update_stats_math
    .type update_stats_math, @function

# update_stats_math(Stats* s, double delta, double newPrice)
# rdi = s
# xmm0 = delta
# xmm1 = newPrice

update_stats_math:
    # s->lastPrice = newPrice (offset 64)
    movsd   %xmm1, 64(%rdi)

    # s->sumDelta += delta (offset 32)
    movsd   32(%rdi), %xmm2
    addsd   %xmm0, %xmm2
    movsd   %xmm2, 32(%rdi)

    # s->sumDeltaSq += delta * delta (offset 40)
    movapd  %xmm0, %xmm3
    mulsd   %xmm0, %xmm3
    movsd   40(%rdi), %xmm4
    addsd   %xmm3, %xmm4
    movsd   %xmm4, 40(%rdi)

    # s->avgDelta = sumDelta / totalPriceChanges (offset 48)
    mov     76(%rdi), %eax #totalPriceChanges offset 76
    cvtsi2sd %eax, %xmm5
    divsd   %xmm5, %xmm2
    movsd   %xmm2, 48(%rdi)

    # s->rms = sqrt(sumDeltaSq / totalPriceChanges) (offset 56)
    divsd   %xmm5, %xmm4
    sqrtsd  %xmm4, %xmm6
    movsd   %xmm6, 56(%rdi)

    ret
