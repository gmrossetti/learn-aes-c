#include "sbox.h"

#include <stdint.h>
#include <stdbool.h>

const uint8_t *aes_box()
{
	static uint8_t sbox[256];
    static bool initialized = false;

    if (initialized)
	{
		return sbox;
	}

	uint8_t p = 1, q = 1;
	
	/* loop invariant: p * q == 1 in the Galois field */
	do {
		/* multiply p by 3 */
		p = p ^ (p << 1) ^ (p & 0x80 ? 0x1B : 0);

		/* divide q by 3 (equals multiplication by 0xf6) */
		q ^= q << 1;
		q ^= q << 2;
		q ^= q << 4;
		q ^= q & 0x80 ? 0x09 : 0;

		/* compute the affine transformation */
		uint8_t xformed = q ^ ROTL8(q, 1) ^ ROTL8(q, 2) ^ ROTL8(q, 3) ^ ROTL8(q, 4);

		sbox[p] = xformed ^ 0x63;
	} while (p != 1);

	/* 0 is a special case since it has no inverse */
	sbox[0] = 0x63;

	initialized = true;
	return sbox;
}

const uint8_t *aes_box_inv()
{
	static uint8_t sbox_inv[256];
    static bool initialized = false;

    if (initialized)
	{
		return sbox_inv;
	}

	const uint8_t *sbox = aes_box();

	for (int i = 0; i < 256; i++)
	{
		const uint8_t y = sbox[i];
		sbox_inv[y] = i;
	}

	initialized = true;
	return sbox_inv;
}