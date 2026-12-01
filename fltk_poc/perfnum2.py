"""
Perfect Number Generator

A perfect number is a positive integer that is equal to the sum of its 
proper divisors (excluding itself). For example:
- 6 = 1 + 2 + 3
- 28 = 1 + 2 + 4 + 7 + 14
"""


def is_perfect(number):
    """Check if a number is perfect."""
    if number < 2:
        return False
    
    # Find all proper divisors
    divisors = [1]  # 1 is always a divisor for numbers > 1
    
    for i in range(2, int(number ** 0.5) + 1):
        if number % i == 0:
            divisors.append(i)
            if i != number // i:  # Avoid adding the square root twice
                divisors.append(number // i)
    
    return sum(divisors) == number


def generate_perfect_numbers(limit):
    """Generate all perfect numbers up to a given limit."""
    return [n for n in range(1, limit + 1) if is_perfect(n)]


def generate_perfect_numbers_euclid_euler(count):
    """
    Generate the first 'count' perfect numbers using the Euclid-Euler theorem.
    
    A number is even and perfect if and only if it has the form:
    2^(p-1) * (2^p - 1), where 2^p - 1 is a Mersenne prime.
    """
    from math import gcd
    
    def is_prime(n):
        """Check if a number is prime."""
        if n < 2:
            return False
        if n == 2:
            return True
        if n % 2 == 0:
            return False
        for i in range(3, int(n ** 0.5) + 1, 2):
            if n % i == 0:
                return False
        return True
    
    def is_mersenne_prime(p):
        """Check if 2^p - 1 is prime (Mersenne prime)."""
        mersenne = (2 ** p) - 1
        return is_prime(mersenne)
    
    perfect_numbers = []
    p = 2  # Start with the first prime number
    
    while len(perfect_numbers) < count:
        if is_mersenne_prime(p):
            perfect_number = (2 ** (p - 1)) * ((2 ** p) - 1)
            perfect_numbers.append(perfect_number)
        
        # Find next prime
        p += 1
        while not is_prime(p):
            p += 1
    
    return perfect_numbers


def main():
    """Main function to demonstrate perfect number generation."""
    
    print("=" * 60)
    print("PERFECT NUMBER GENERATOR")
    print("=" * 60)
    
    # Method 1: Brute force up to a limit
    print("\n--- Method 1: Checking numbers up to 10,000 ---\n")
    limit = 10000
    perfects = generate_perfect_numbers(limit)
    print(f"Perfect numbers up to {limit}:")
    for num in perfects:
        # Show the divisors for verification
        divisors = [1] if num > 1 else []
        for i in range(2, int(num ** 0.5) + 1):
            if num % i == 0:
                divisors.append(i)
                if i != num // i:
                    divisors.append(num // i)
        divisors.sort()
        print(f"  {num} = {' + '.join(map(str, divisors))}")
    
    # Method 2: Using Euclid-Euler theorem
    print("\n--- Method 2: First 4 perfect numbers (Euclid-Euler) ---\n")
    count = 4
    perfects_euclid = generate_perfect_numbers_euclid_euler(count)
    print(f"The first {count} perfect numbers:")
    for i, num in enumerate(perfects_euclid, 1):
        print(f"  {i}. {num:,}")
    
    # Note about large perfect numbers
    print("\n--- Note ---")
    print("The 5th perfect number is 33,550,336 (quite large!)")
    print("Perfect numbers are very rare and grow exponentially.")
    print("As of now, only 51 perfect numbers are known.")


if __name__ == "__main__":
    main()