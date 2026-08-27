def solve(n):
    LLONG_MAX_VAL = 9223372036854775807
    f = 1
    for i in range(1, n + 1):
        # Kiểm tra điều kiện tràn mô phỏng
        if f > LLONG_MAX_VAL // i:
            # Python tự nhân không giới hạn nên ta tính thẳng luôn để lấy chuỗi exact
            exact_val = 1
            for j in range(1, n + 1): exact_val *= j
            print(f"TRAN SO ({n}! = {exact_val} > {LLONG_MAX_VAL})")
            return
        f *= i
    print(f)

tests = [0, 5, 20, 21]
for n in tests:
    print(f"n = {n}{'  => ' if n < 10 else ' => '}", end="")
    solve(n)