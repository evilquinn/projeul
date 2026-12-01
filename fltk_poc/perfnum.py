#!/usr/bin/env python3
"""
Perfect Number Generator

A perfect number is a positive integer that is equal to the sum of its 
proper divisors (excluding itself). For example, 6 = 1 + 2 + 3.

This script uses the Euclid-Euler theorem: 
Every even perfect number can be generated using the formula:
    2^(p-1) * (2^p - 1)
where p is a prime and (2^p - 1) is also prime (a Mersenne prime).

"""

import math


def is_prime(n):
    """Check if a number is prime."""
    if n < 2:
        return False
    if n == 2:
        return True
    if n % 2 == 0:
        return False
    for i in range(3, int(math.isqrt(n)) + 1, 2):
        if n % i == 0:
            return False
    return True


def is_mersenne_prime(p):
    """Check if 2^p - 1 is a Mersenne prime (using trial division for small values)."""
    mersenne = (1 << p) - 1  # More efficient than 2**p - 1
    if mersenne < 2:
        return False, 0
    
    # For smaller Mersenne numbers, use trial division
    for i in range(3, int(math.isqrt(mersenne)) + 1, 2):
        if mersenne % i == 0:
            return False, 0
    
    return True, mersenne


def generate_even_perfect_number(p):
    """Generate an even perfect number from a Mersenne prime exponent p."""
    mersenne = (1 << p) - 1
    return (1 << (p - 1)) * mersenne


def generate_perfect_numbers(limit_exponents=None, max_exponent=61):
    """
    Generate perfect numbers up to a given exponent limit.
    
    Args:
        limit_exponents: Maximum number of perfect numbers to find.
        max_exponent: Maximum prime exponent to check (default 61).
    
    Yields:
        Tuple of (exponent, perfect_number)
    """
    count = 0
    # Known Mersenne prime exponents (first several)
    known_mersenne_primes = [2, 3, 5, 7, 13, 17, 19, 31, 61, 89, 107, 127]
    
    for p in known_mersenne_primes:
        if p > max_exponent:
            break
        
        # For larger exponents, we skip detailed primality testing 
        # since these are well-known Mersenne prime exponents
        perfect_num = generate_even_perfect_number(p)
        yield p, perfect_num
        
        count += 1
        if limit_exponents and count >= limit_exponents:
            break


def brute_force_perfect_numbers(limit):
    """
    Find all perfect numbers up to a given limit using brute force.
    This is much slower but works for small ranges.
    
    Args:
        limit: Upper bound for searching perfect numbers.
    
    Returns:
        List of perfect numbers found.
    """
    perfect_numbers = []
    
    for num in range(2, limit + 1):
        # Find sum of proper divisors
        divisor_sum = 1  # 1 is always a divisor
        
        # Only check up to square root
        for i in range(2, int(math.isqrt(num)) + 1):
            if num % i == 0:
                divisor_sum += i
                other_divisor = num // i
                if other_divisor != i:
                    divisor_sum += other_divisor
        
        if divisor_sum == num:
            perfect_numbers.append(num)
    
    return perfect_numbers


def get_divisors(n):
    """Get all proper divisors of a number."""
    if n <= 1:
        return []
    
    divisors = [1]
    for i in range(2, int(math.isqrt(n)) + 1):
        if n % i == 0:
            divisors.append(i)
            other_divisor = n // i
            if other_divisor != i:
                divisors.append(other_divisor)
    
    return sorted(divisors)


def verify_perfect_number(n):
    """Verify that a number is perfect and show its divisors."""
    divisors = get_divisors(n)
    divisor_sum = sum(divisors)
    return divisors, divisor_sum == n


def main():
    print("=" * 60)
    print("PERFECT NUMBER GENERATOR")
    print("=" * 60)
    print()
    
    # Method 1: Generate using Mersenne primes (efficient for large numbers)
    print("Method 1: Using Euclid-Euler Theorem")
    print("-" * 60)
    
    perfect_nums = list(generate_perfect_numbers(limit_exponents=5))
    
    for i, (exponent, perfect_num) in enumerate(perfect_nums, 1):
        divisors, is_perfect = verify_perfect_number(perfect_num)
        
        print(f"\nPerfect Number #{i}:")
        print(f"  Exponent p: {exponent}")
        print(f"  Value: {perfect_num:,}")
        print(f"  Digits: {len(str(perfect_num))}")
        
        # Only show divisors for smaller numbers
        if perfect_num <= 33550336:
            print(f"  Divisors: {divisors}")
            print(f"  Sum of divisors: {sum(divisors)}")
    
    print()
    print("=" * 60)
    
    # Method 2: Brute force for small range
    print("\nMethod 2: Brute Force Search (up to 10,000)")
    print("-" * 60)
    
    small_perfects = brute_force_perfect_numbers(10000)
    print(f"Found {len(small_perfects)} perfect numbers:")
    for num in small_perfects:
        divisors, is_perfect = verify_perfect_number(num)
        print(f"  {num}: sum({divisors}) = {sum(divisors)}")
    
    print()
    print("=" * 60)
    print("\nNotes:")
    print("  - Only 51 perfect numbers are known as of 2024.")
    print("  - All known perfect numbers are even.")
    print("  - It is unknown whether any odd perfect numbers exist.")
    print("=" * 60)


if __name__ == "__main__":
    main()