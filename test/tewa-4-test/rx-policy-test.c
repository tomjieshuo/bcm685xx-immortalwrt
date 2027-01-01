/* SPDX-License-Identifier: GPL-2.0-or-later */
#include <assert.h>
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>

#define BCM6856_DSPTCHR_WAN_VIQ_NORM 6U
#define BCM6856_DSPTCHR_WAN_VIQ_EXCL 13U
#define BCM6856_DSPTCHR_WAN_VIQ_MASK ((1U << 6) | (1U << 13))
/* Simulate a common Linux macro to catch naming collisions. */
#define current get_current()
#include "bcm6856_pon_rx_policy.h"

int main(void)
{
	unsigned int v, n, epon, data, base;
	const unsigned int upper[] = {0, 0xffff0000U, 0xa5a50000U};
	for (n=0; n<sizeof(upper)/sizeof(upper[0]); n++)
		for (v=0; v<65536U; v++)
			for (epon=0; epon<2; epon++)
				for (data=0; data<2; data++) {
					base=upper[n]|v;
					unsigned int out=bcm6856_pon_rx_vq_mask(base,epon,data);
					assert((out & ~BCM6856_DSPTCHR_WAN_VIQ_MASK) ==
					       (base & ~BCM6856_DSPTCHR_WAN_VIQ_MASK));
					assert(out & (1U<<13));
					assert(!!(out & (1U<<6)) == (!epon || data));
					assert(out == bcm6856_pon_rx_vq_mask(out,epon,data));
				}
	puts("TEWA 4-test RX VIQ policy: all 786432 cases passed");
	return 0;
}
