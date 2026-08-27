using Printf

function main()
    # Đọc tất cả các từ từ luồng nhập
    tokens = split(read(stdin, String))
    if isempty(tokens)
        return
    end

    n = parse(Int, tokens[1])
    first_val = parse(Int, tokens[2])

    total_sum = first_val
    min_val = first_val
    max_val = first_val

    for i in 3:(n + 1)
        val = parse(Int, tokens[i])
        total_sum += val
        if val < min_val
            min_val = val
        end
        if val > max_val
            max_val = val
        end
    end

    avg = total_sum / n

    @printf("%d %.4f %d %d\n", total_sum, avg, min_val, max_val)
end

main()