# NHAN XET: 
# Neu bo gioi han n <= 18 va |ai| <= 10 thi ket qua co the vuot qua 10^18.
# Voi Python, kieu int la BigInt nen no co the xu ly cac con so hang van chu so ma khong bi loi tran so.
# Trong khi do C++ se bi sai soan hoan toan neu khong cai dat BigInt thu cong.

def max_product_On(arr):
    if not arr:
        return 0
        
    max_so_far = arr[0]
    max_ending_here = arr[0]
    min_ending_here = arr[0]
    
    for i in range(1, len(arr)):
        x = arr[i]
        
        if x < 0:
            max_ending_here, min_ending_here = min_ending_here, max_ending_here
            
        max_ending_here = max(x, max_ending_here * x)
        min_ending_here = min(x, min_ending_here * x)
        
        max_so_far = max(max_so_far, max_ending_here)
        
    return max_so_far

def max_product_On2(arr):
    if not arr:
        return 0
        
    max_so_far = arr[0]
    
    for i in range(len(arr)):
        current_product = 1
        for j in range(i, len(arr)):
            current_product *= arr[j]
            max_so_far = max(max_so_far, current_product)
            
    return max_so_far

tests = [
    [2, 3, -2, 4],
    [-2, 0, -1],
    [-2, 3, -4],
    [0, -3, 0, -2, 0],
    [-1, -2, -3, 0, 1],
    [2, -5, -2, -4, 3]
]

for test in tests:
    res_On = max_product_On(test)
    res_On2 = max_product_On2(test)
    khop = " (KHOP)" if res_On == res_On2 else " (LECH)"
    
    print(f"Mang: {test}")
    print(f" -> Ket qua O(n):   {res_On}")
    print(f" -> Doi chieu O(n^2): {res_On2}{khop}\n")
    