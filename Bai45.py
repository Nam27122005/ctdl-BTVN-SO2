# NHAN XET BAT BUOC:
# 1. Bay tran so: Python tu dong ho tro so nguyen lon (BigInt) nen khong lo tran so khi m > 3*10^9.
# 2. Ung dung: Dung trong ma hoa RSA va Ham bam da thuc (Polynomial Rolling Hash).

def power_mod(a, b, m):
    res = 1 % m  # Tra ve 0 neu m = 1
    a %= m
    while b > 0:
        if b & 1:
            res = (res * a) % m
        a = (a * a) % m
        b >>= 1
    return res

tests = [
    (2, 10, 1000),
    (3, 1000000000000000000, 1000000007),
    (2, 1000000000000000000, 1000000007),
    (123456789, 987654321, 1000000007),
    (5, 0, 7),
    (7, 1, 1)
]

for a, b, m in tests:
    custom_ans = power_mod(a, b, m)
    builtin_ans = pow(a, b, m) # Dung pow co san de doi chieu
    status = "(KHOP)" if custom_ans == builtin_ans else "(LECH)"
    print(f"a={a}, b={b}, m={m} => ModPow: {custom_ans} {status}")