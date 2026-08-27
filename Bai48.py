import math

def dist_euclid(u, v):
    return math.sqrt(sum((x - y) ** 2 for x, y in zip(u, v)))

def dist_manhattan(u, v):
    return sum(abs(x - y) for x, y in zip(u, v))

DATA30 = [
    # Setosa (1 - 10)
    ([5.1, 3.5, 1.4, 0.2], "Setosa"), ([4.9, 3.0, 1.4, 0.2], "Setosa"),
    ([4.7, 3.2, 1.3, 0.2], "Setosa"), ([4.6, 3.1, 1.5, 0.2], "Setosa"),
    ([5.0, 3.6, 1.4, 0.2], "Setosa"), ([5.4, 3.9, 1.7, 0.4], "Setosa"),
    ([4.6, 3.4, 1.4, 0.3], "Setosa"), ([5.0, 3.4, 1.5, 0.2], "Setosa"),
    ([4.4, 2.9, 1.4, 0.2], "Setosa"), ([4.9, 3.1, 1.5, 0.1], "Setosa"),
    # Versicolor (11 - 20)
    ([7.0, 3.2, 4.7, 1.4], "Versicolor"), ([6.4, 3.2, 4.5, 1.5], "Versicolor"),
    ([6.9, 3.1, 4.9, 1.5], "Versicolor"), ([5.5, 2.3, 4.0, 1.3], "Versicolor"),
    ([6.5, 2.8, 4.6, 1.5], "Versicolor"), ([6.0, 2.9, 4.5, 1.6], "Versicolor"), # 16
    ([4.9, 2.4, 3.3, 1.0], "Versicolor"), ([6.6, 2.9, 4.6, 1.3], "Versicolor"),
    ([5.2, 2.7, 3.9, 1.4], "Versicolor"), ([5.0, 2.0, 3.5, 1.0], "Versicolor"),
    # Virginica (21 - 30)
    ([6.3, 3.3, 6.0, 2.5], "Virginica"), ([5.8, 2.7, 5.1, 1.9], "Virginica"),
    ([7.1, 3.0, 5.9, 2.1], "Virginica"), ([6.3, 2.9, 5.6, 1.8], "Virginica"),
    ([6.4, 3.1, 5.6, 2.1], "Virginica"), # 25
    ([6.0, 2.7, 5.1, 1.6], "Virginica"), # 26
    ([7.7, 3.8, 6.7, 2.2], "Virginica"),
    ([6.4, 2.8, 5.6, 2.1], "Virginica"), # 28
    ([7.2, 3.0, 5.8, 1.6], "Virginica"),
    ([6.5, 3.0, 5.7, 1.8], "Virginica")  # 30
]

def predict_1nn(target_feat, dataset, dist_fn, skip_idx=-1):
    min_dist = float('inf')
    best_idx = -1
    best_label = ""

    for i, (feat, label) in enumerate(dataset):
        if i == skip_idx:
            continue
        d = dist_fn(target_feat, feat)
        if d < min_dist:
            min_dist = d
            best_idx = i + 1
            best_label = label
    return best_label, best_idx, min_dist

def leave_one_out(dataset, dist_fn):
    correct = 0
    n = len(dataset)
    for i in range(n):
        lbl, _, _ = predict_1nn(dataset[i][0], dataset, dist_fn, skip_idx=i)
        if lbl == dataset[i][1]:
            correct += 1
    return correct, n

if __name__ == "__main__":
    print("--- BÀI 48: KHOẢNG CÁCH MANHATTAN VS EUCLID (PYTHON) ---")
    new_sample = [6.5, 3.0, 5.5, 2.0]

    lbl_e, idx_e, dist_e = predict_1nn(new_sample, DATA30, dist_euclid)
    lbl_m, idx_m, dist_m = predict_1nn(new_sample, DATA30, dist_manhattan)

    corr_e, n = leave_one_out(DATA30, dist_euclid)
    corr_m, _ = leave_one_out(DATA30, dist_manhattan)

    lbl26_m, idx26_m, dist26_m = predict_1nn(DATA30[25][0], DATA30, dist_manhattan, skip_idx=25)

    print(f"\n{'ĐỘ ĐO EUCLID':<35} | {'ĐỘ ĐO MANHATTAN':<35}")
    print("-" * 75)
    print(f"Mẫu mới -> {lbl_e} (Mẫu {idx_e}, d={dist_e:.4f})  | Mẫu mới -> {lbl_m} (Mẫu {idx_m}, d={dist_m:.4f})")
    print(f"LOO Accuracy: {corr_e}/{n} ({corr_e/n*100:.2f}%)          | LOO Accuracy: {corr_m}/{n} ({corr_m/n*100:.2f}%)")
    print(f"Mẫu 26 (LOO): Dự đoán Đúng            | Mẫu 26 (LOO): Sai -> {lbl26_m} (Mẫu {idx26_m}, d={dist26_m:.1f})")