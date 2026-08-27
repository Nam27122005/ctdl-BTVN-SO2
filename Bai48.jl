using Printf

# Hàm tính khoảng cách Euclid
function dist_euclid(u, v)
    return sqrt(sum((u .- v) .^ 2))
end

# Hàm tính khoảng cách Manhattan
function dist_manhattan(u, v)
    return sum(abs.(u .- v))
end

# Dữ liệu 30 mẫu hoa Iris (10 Setosa, 10 Versicolor, 10 Virginica)
const DATA30 = [
    # Setosa (Mẫu 1 - 10)
    ([5.1, 3.5, 1.4, 0.2], "Setosa"), ([4.9, 3.0, 1.4, 0.2], "Setosa"),
    ([4.7, 3.2, 1.3, 0.2], "Setosa"), ([4.6, 3.1, 1.5, 0.2], "Setosa"),
    ([5.0, 3.6, 1.4, 0.2], "Setosa"), ([5.4, 3.9, 1.7, 0.4], "Setosa"),
    ([4.6, 3.4, 1.4, 0.3], "Setosa"), ([5.0, 3.4, 1.5, 0.2], "Setosa"),
    ([4.4, 2.9, 1.4, 0.2], "Setosa"), ([4.9, 3.1, 1.5, 0.1], "Setosa"),
    # Versicolor (Mẫu 11 - 20)
    ([7.0, 3.2, 4.7, 1.4], "Versicolor"), ([6.4, 3.2, 4.5, 1.5], "Versicolor"),
    ([6.9, 3.1, 4.9, 1.5], "Versicolor"), ([5.5, 2.3, 4.0, 1.3], "Versicolor"),
    ([6.5, 2.8, 4.6, 1.5], "Versicolor"), ([6.0, 2.9, 4.5, 1.6], "Versicolor"), # Mẫu 16
    ([4.9, 2.4, 3.3, 1.0], "Versicolor"), ([6.6, 2.9, 4.6, 1.3], "Versicolor"),
    ([5.2, 2.7, 3.9, 1.4], "Versicolor"), ([5.0, 2.0, 3.5, 1.0], "Versicolor"),
    # Virginica (Mẫu 21 - 30)
    ([6.3, 3.3, 6.0, 2.5], "Virginica"), ([5.8, 2.7, 5.1, 1.9], "Virginica"),
    ([7.1, 3.0, 5.9, 2.1], "Virginica"), ([6.3, 2.9, 5.6, 1.8], "Virginica"),
    ([6.4, 3.1, 5.6, 2.1], "Virginica"), # Mẫu 25
    ([6.0, 2.7, 5.1, 1.6], "Virginica"), # Mẫu 26
    ([7.7, 3.8, 6.7, 2.2], "Virginica"),
    ([6.4, 2.8, 5.6, 2.1], "Virginica"), # Mẫu 28
    ([7.2, 3.0, 5.8, 1.6], "Virginica"),
    ([6.5, 3.0, 5.7, 1.8], "Virginica")  # Mẫu 30
]

function predict_1nn(target_feat, dataset, dist_fn; skip_idx=-1)
    min_dist = Inf
    best_idx = -1
    best_label = ""

    for i in 1:length(dataset)
        if i == skip_idx
            continue
        end
        d = dist_fn(target_feat, dataset[i][1])
        if d < min_dist
            min_dist = d
            best_idx = i
            best_label = dataset[i][2]
        end
    end
    return best_label, best_idx, min_dist
end

function leave_one_out(dataset, dist_fn)
    correct = 0
    n = length(dataset)
    for i in 1:n
        label, _, _ = predict_1nn(dataset[i][1], dataset, dist_fn; skip_idx=i)
        if label == dataset[i][2]
            correct += 1
        end
    end
    return correct, n
end

function main()
    println("--- BÀI 48: KHOẢNG CÁCH MANHATTAN VS EUCLID (JULIA) ---")

    new_sample = [6.5, 3.0, 5.5, 2.0]

    lbl_e, idx_e, dist_e = predict_1nn(new_sample, DATA30, dist_euclid)
    lbl_m, idx_m, dist_m = predict_1nn(new_sample, DATA30, dist_manhattan)

    corr_e, n = leave_one_out(DATA30, dist_euclid)
    corr_m, _ = leave_one_out(DATA30, dist_manhattan)

    lbl26_m, idx26_m, dist26_m = predict_1nn(DATA30[26][1], DATA30, dist_manhattan; skip_idx=26)

    @printf("\n%-35s | %-35s\n", "ĐỘ ĐO EUCLID", "ĐỘ ĐO MANHATTAN")
    println("-"^75)
    @printf("Mẫu mới -> %s (Mẫu %d, d=%.4f) | Mẫu mới -> %s (Mẫu %d, d=%.4f)\n", lbl_e, idx_e, dist_e, lbl_m, idx_m, dist_m)
    @printf("LOO Accuracy: %d/%d (%.2f%%)         | LOO Accuracy: %d/%d (%.2f%%)\n", corr_e, n, (corr_e/n)*100, corr_m, n, (corr_m/n)*100)
    @printf("Mẫu 26 (LOO): Dự đoán Đúng           | Mẫu 26 (LOO): Sai -> %s (Mẫu %d, d=%.1f)\n", lbl26_m, idx26_m, dist26_m)
end

main()