import math
import time

def is_prime(num):
    if num < 2: return False
    if num in (2, 3): return True
    if num % 2 == 0 or num % 3 == 0: return False
    for i in range(5, int(math.isqrt(num)) + 1, 6):
        if num % i == 0 or num % (i + 2) == 0: return False
    return True

def method1(n, print_list):
    start_time = time.time()
    count = 0
    total_sum = 0
    primes = []
    
    for i in range(2, n + 1):
        if is_prime(i):
            count += 1
            total_sum += i
            if print_list: primes.append(i)
            
    duration_ms = (time.time() - start_time) * 1000
    
    if print_list:
        print(f"{' '.join(map(str, primes))} ({count} so) [Cach 1: {duration_ms:.2f} ms]")
    else:
        tong_str = f", Tong = {total_sum}" if n == 1000000 else ""
        print(f"So luong = {count}{tong_str} [Cach 1: {duration_ms:.2f} ms]")

def method2(n, print_list):
    start_time = time.time()
    is_prime_arr = [True] * (n + 1)
    is_prime_arr[0] = is_prime_arr[1] = False
    
    for p in range(2, math.isqrt(n) + 1):
        if is_prime_arr[p]:
            for i in range(p * p, n + 1, p):
                is_prime_arr[i] = False

    count = 0
    total_sum = 0
    primes = []
    for p in range(2, n + 1):
        if is_prime_arr[p]:
            count += 1
            total_sum += p
            if print_list: primes.append(p)
            
    duration_ms = (time.time() - start_time) * 1000
    
    if print_list:
        print(f"{' '.join(map(str, primes))} ({count} so) [SANG: {duration_ms:.2f} ms]")
    else:
        tong_str = f", Tong = {total_sum}" if n == 1000000 else ""
        print(f"So luong = {count}{tong_str} [SANG: {duration_ms:.2f} ms]")

tests = [30, 100, 1000, 10000, 100000, 1000000]
for n in tests:
    print(f"--- Test n = {n} ---")
    method1(n, n == 30)
    method2(n, n == 30)
    print()