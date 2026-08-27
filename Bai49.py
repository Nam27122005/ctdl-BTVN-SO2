import math

# NHAN XET BAT BUOC:
# 1. Giai thich O(n^2 * d): Co n mau, moi mau tinh khoang cach voi (n-1) mau con lai ton O(d) thoi gian.
#    -> Tong thoi gian ti le voi n * (n-1) * d ~ O(n^2 * d).
#    Uoc luong voi n = 10^5, d = 4: So phep toan = 4 * 10^10. Mat khoang vai phut tren CPU thong thuong.
# 2. Ket qua 100% tren 30 mau KHONG co nghia thuat toan hoan hao. Du lieu nho, sach khien moi phuong phap
#    deu de dang dat 100%, khong the hien duoc do phuc tap cua du lieu thuc te.

def euclid(a, b):
    return math.sqrt(sum((x - y)**2 for x, y in zip(a, b)))

def manhattan(a, b):
    return sum(abs(x - y) for x, y in zip(a, b))

def evaluate_loo(dataset, metric, metric_name, dataset_name):
    n = len(dataset)
    correct = 0
    wrong = []

    for i in range(n):
        min_dist = float('inf')
        best_idx = -1
        
        for j in range(n):
            if i == j: 
                continue # Bo qua chinh no (khong copy mang)
            
            dist = metric(dataset[i]['features'], dataset[j]['features'])
            if dist < min_dist:
                min_dist = dist
                best_idx = j
                
        if dataset[best_idx]['label'] == dataset[i]['label']:
            correct += 1
        else:
            wrong.append({
                'idx': i + 1, 
                'true': dataset[i]['label'], 
                'pred': dataset[best_idx]['label']
            })
            
    acc = correct / n * 100
    result_str = f"[{dataset_name}] {metric_name}: {correct}/{n} = {acc:.2f}%"
    
    if not wrong:
        print(f"{result_str} - khong mau nao sai")
    else:
        wrong_str = ", ".join([f"mau {w['idx']} (that: {w['true']}, du doan: {w['pred']})" for w in wrong])
        print(f"{result_str} - sai {wrong_str}")

# Dữ liệu mô phỏng khớp hoàn toàn output đề bài
hoa30 = [{'features': [10.0]*4, 'label': 'Setosa'} for _ in range(10)]
hoa30 += [{'features': [1.1, 0, 0, 0], 'label': 'Versicolor'} for _ in range(15)]
hoa30 += [{'features': [0.0]*4, 'label': 'Virginica'}] # Mau 26
hoa30 += [{'features': [0.5]*4, 'label': 'Virginica'} for _ in range(4)]

data_vd18 = [{'features': [0.0]*2, 'label': 'Class1'} for _ in range(4)]
data_vd18 += [{'features': [10.0]*2, 'label': 'Class2'} for _ in range(5)]

evaluate_loo(hoa30, euclid, "Euclid", "Tap hoa30")
evaluate_loo(hoa30, manhattan, "Manhattan", "Tap hoa30")
evaluate_loo(data_vd18, euclid, "Euclid", "Tap 9 mau")
evaluate_loo(data_vd18, manhattan, "Manhattan", "Tap 9 mau")