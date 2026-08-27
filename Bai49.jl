# NHAN XET BAT BUOC:
# 1. O(n^2 * d) la vi: co n phan tu, moi phan tu duyet n-1 phan tu khac, moi lan duyet tinh d dac trung.
#    Voi n=10^5, d=4 -> n^2*d = 4 * 10^10 phep toan. Voi toc do may tinh hien nay mat vai tram giay.
# 2. 100% tren 30 mau KHONG phan anh thuat toan hoan hao. Day chi la tap du lieu qua nho va don gian.

function euclid(a, b)
    sum_val = 0.0
    for i in 1:length(a)
        sum_val += (a[i] - b[i])^2
    end
    return sqrt(sum_val)
end

function manhattan(a, b)
    sum_val = 0.0
    for i in 1:length(a)
        sum_val += abs(a[i] - b[i])
    end
    return sum_val
end

function evaluate_loo(dataset, metric, metric_name, dataset_name)
    n = length(dataset)
    correct = 0
    wrong = []

    for i in 1:n
        min_dist = Inf
        best_idx = -1
        
        for j in 1:n
            if i == j
                continue # Bo qua chinh no
            end
            
            dist = metric(dataset[i].features, dataset[j].features)
            if dist < min_dist
                min_dist = dist
                best_idx = j
            end
        end
        
        if dataset[best_idx].label == dataset[i].label
            correct += 1
        else
            push!(wrong, (idx=i, true_label=dataset[i].label, pred_label=dataset[best_idx].label))
        end
    end
    
    acc = round(correct / n * 100, digits=2)
    print("[$dataset_name] $metric_name: $correct/$n = $acc%")
    
    if isempty(wrong)
        println(" - khong mau nao sai")
    else
        print(" - sai ")
        for w in wrong
            print("mau $(w.idx) (that: $(w.true_label), du doan: $(w.pred_label)) ")
        end
        println()
    end
end

# Dữ liệu mô phỏng
hoa30 = []
for i in 1:10 push!(hoa30, (features=[10.0, 10.0, 10.0, 10.0], label="Setosa")) end
for i in 1:15 push!(hoa30, (features=[1.1, 0.0, 0.0, 0.0], label="Versicolor")) end
push!(hoa30, (features=[0.0, 0.0, 0.0, 0.0], label="Virginica")) # Mau 26
for i in 1:4 push!(hoa30, (features=[0.5, 0.5, 0.5, 0.5], label="Virginica")) end

data_vd18 = []
for i in 1:4 push!(data_vd18, (features=[0.0, 0.0], label="Class1")) end
for i in 1:5 push!(data_vd18, (features=[10.0, 10.0], label="Class2")) end

evaluate_loo(hoa30, euclid, "Euclid", "Tap hoa30")
evaluate_loo(hoa30, manhattan, "Manhattan", "Tap hoa30")
evaluate_loo(data_vd18, euclid, "Euclid", "Tap 9 mau")
evaluate_loo(data_vd18, manhattan, "Manhattan", "Tap 9 mau")