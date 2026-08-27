def check_sorted(arr):
    n = len(arr)
    strict = True
    non_decreasing = True
    
    # NHẬN XÉT: 
    # Best case: O(1) nếu sai ngay cặp đầu tiên. 
    # Worst case: O(n) nếu mảng đã sắp xếp.
    
    # Python chạy index từ 0 đến n - 2 (dùng range(n-1))
    for i in range(n - 1):
        if arr[i] >= arr[i+1]:
            strict = False
        if arr[i] > arr[i+1]:
            non_decreasing = False
            
        # Thoát sớm
        if not strict and not non_decreasing:
            break
            
    strict_str = "YES" if strict else "NO"
    non_dec_str = "YES" if non_decreasing else "NO"
    print(f"nghiêm ngặt: {strict_str} - không giảm: {non_dec_str}")

tests = [
    [1, 2, 2, 5, 9],
    [1, 3, 2],
    [5],
    [2, 2, 2]
]

for test in tests:
    print(f"Mang {test} => ", end="")
    check_sorted(test)
    