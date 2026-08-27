import sys

def main():
    # Đọc toàn bộ dữ liệu từ bàn phím/luồng nhập chuẩn
    input_data = sys.stdin.read().split()
    if not input_data:
        return

    n = int(input_data[0])
    first_val = int(input_data[1])

    total_sum = first_val
    min_val = first_val
    max_val = first_val

    # Duyệt từng số tiếp theo
    for i in range(2, n + 1):
        val = int(input_data[i])
        total_sum += val
        if val < min_val:
            min_val = val
        if val > max_val:
            max_val = val

    avg = total_sum / n

    # In kết quả chuẩn 4 chữ số thập phân
    print(f"{total_sum} {avg:.4f} {min_val} {max_val}")

if __name__ == "__main__":
    main()