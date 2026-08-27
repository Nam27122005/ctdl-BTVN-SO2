function solve(n::Int)
    LLONG_MAX_VAL = 9223372036854775807
    f = Int64(1)
    
    for i in 1:n
        if f > div(LLONG_MAX_VAL, i)
            exact_val = factorial(big(n))
            # Sửa $n! thành $(n)! để không bị lỗi UndefVarError
            println("TRAN SO ($(n)! = $exact_val > $LLONG_MAX_VAL)")
            return
        end
        f *= i
    end
    println(f)
end

tests = [0, 5, 20, 21]
for n in tests
    spacing = n < 10 ? "  => " : " => "
    print("n = $n$spacing")
    solve(n)
end