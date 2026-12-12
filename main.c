#define PRIME 1		/* true  = Prime     */
#define COMPOSITE 0	/* false = Composite */

/* Convenience typedef for unsigned 64-bit integers. */
typedef unsigned long long u64;

/**** PROTOTYPES***** / 
/*
 * Calculates the modular exponent of the given "base" raised to the power of
 * "exp" and of modulo "mod": base ^ exp % mod.
 *
 * The modulus must be at least two and the base at least one, otherwise the
 * behaviour is undefined.
 */
u64 modpow(u64 base, const u64 exp, const u64 mod);

/*
 * Divides the given number by two, rounding down. A simple software
 * implementation for right shifting by one.
 */
u64 halve(const u64 number);

/**** FUNCTION IMPLEMENTATION ****/
/*
 * Perform one round of Miller-Rabin tests on the primality of the given
 * number and using the given witness number as the base. The number to be
 * tested must be an odd number at least three, and the witness must be a
 * positive number smaller than the number being tested. Otherwise the
 * behaviour is undefined.
 *
 * The result of the test is either PRIME or COMPOSITE (the return value). If
 * the test says COMPOSITE, the number being tested is guaranteed to be a
 * composite number (no false negatives). However, a result of PRIME does not
 * mean the number being tested is a prime number (false positives are
 * possible).
 */
 int miller_rabin_round(const u64 number, const u64 witness)
{
	u64 p = number - 1;

	if (modpow(witness, p, number) != 1)
		return COMPOSITE;

	for (;;) {
		if (p & 1)
			return PRIME;
		p = halve(p);
		const u64 result = modpow(witness, p, number);

		if (result == 1)
			continue;
		else if (result == number - 1)
			return PRIME;
		else
			return COMPOSITE;
	}
}
