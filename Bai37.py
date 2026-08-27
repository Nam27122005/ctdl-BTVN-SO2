import sys

# Lệnh này ép Python xuất chữ ra terminal theo chuẩn tiếng Việt (UTF-8)
sys.stdout.reconfigure(encoding='utf-8')

def count_elements(arr):
    chan = 0
    le = 0
    am = 0
    
    # Duyệt mảng 1 lần duy nhất
    for x in arr:
        if x % 2 == 0:
            chan += 1
        else:
            le += 1
            
        if x < 0:
            am += 1
            
    print(f"chẵn {chan}, lẻ {le}, âm {am}")

# Các test case tự động chạy
test_cases = [
    [3, -1, 0, 8, -7, 5, -2, 6],
    [0, 0, 0],
    [-2, -4, -6, -8]
]

for test in test_cases:
    count_elements(test)