# NHAN XET BAT BUOC:
# 1. Bay tran so: Julia ho tro Int64 va BigInt giup tranh tran so tot hon C++.
# 2. Ung dung: Dung trong ma hoa RSA va thuat toan tim kiem chuoi (Polynomial Hash).

function power_mod(a::Int64, b::Int64, m::Int64)
    res = Int64(1) % m
    a = a % m
    while b > 0
        if (b & 1) == 1
            res = (res * a) % m
        end
        a = (a * a) % m
        b >>= 1
    end
    return res
end

tests = [
    (2, 10, 1000),
    (3, 1000000000000000000, 1000000007),
    (2, 1000000000000000000, 1000000007),
    (123456789, 987654321, 1000000007),
    (5, 0, 7),
    (7, 1, 1)
]

for (a, b, m) in tests
    custom_ans = power_mod(Int64(a), Int64(b), Int64(m))
    builtin_ans = powermod(a, b, m) # Doi chieu voi powermod co san
    status = custom_ans == builtin_ans ? "(KHOP)" : "(LECH)"
    println("a=$a, b=$b, m=$m => ModPow: $custom_ans $status")
end