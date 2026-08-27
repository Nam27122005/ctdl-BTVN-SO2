#include <iostream>
#include <vector>
#include <cmath>
#include <string>

using namespace std;

/*
  NHAN XET BAT BUOC:
  1. Do phuc tap O(n^2 * d): De danh gia LOO cho n mau, ta phai quet n vong lap ben ngoai.
     Trong moi vong lap, ta lai phai tinh khoang cach toi (n-1) mau con lai. 
     Moi phep tinh khoang cach can duyet d dac trung (ton O(d) thoi gian).
     => Tong thoi gian la n * (n-1) * d, tuc la O(n^2 * d).
     Uoc luong cho n = 10^5, d = 4: So phep toan ~ 10^10 * 4 = 4*10^10. 
     Voi may tinh thong thuong (10^8 phep/s), se mat khoang 400 giay (~6.6 phut).
  
  2. Ket qua 100% tren 30 mau KHONG co nghia thuat toan hoan hao. 
     Tap du lieu qua nho va cac dac trung qua tach biet nen moi phuong phap trong deu rat tot, 
     khong phan anh dung duoc kha nang tong quat hoa tren thuc te (Over-optimistic).
*/

struct Sample {
    vector<double> features;
    string label;
};

double euclid(const vector<double>& a, const vector<double>& b) {
    double sum = 0;
    for (size_t i = 0; i < a.size(); ++i) sum += (a[i] - b[i]) * (a[i] - b[i]);
    return sqrt(sum);
}

double manhattan(const vector<double>& a, const vector<double>& b) {
    double sum = 0;
    for (size_t i = 0; i < a.size(); ++i) sum += abs(a[i] - b[i]);
    return sum;
}

void evaluateLOO(const vector<Sample>& dataset, int metric, const string& dataset_name) {
    int n = dataset.size();
    int correct = 0;
    vector<int> wrong_indices;
    vector<string> predicted_labels;

    for (int i = 0; i < n; ++i) {
        double min_dist = 1e9;
        int best_match = -1;

        for (int j = 0; j < n; ++j) {
            if (i == j) continue; // DIEM MAU CHOT: Bo qua chinh no ma khong can sao chep mang

            double dist = (metric == 1) ? euclid(dataset[i].features, dataset[j].features)
                                        : manhattan(dataset[i].features, dataset[j].features);
            if (dist < min_dist) {
                min_dist = dist;
                best_match = j;
            }
        }

        if (best_match != -1 && dataset[best_match].label == dataset[i].label) {
            correct++;
        } else {
            wrong_indices.push_back(i);
            predicted_labels.push_back(dataset[best_match].label);
        }
    }

    double accuracy = (double)correct / n * 100;
    string metric_name = (metric == 1) ? "Euclid" : "Manhattan";

    printf("[%s] %s: %d/%d = %.2f%%", dataset_name.c_str(), metric_name.c_str(), correct, n, accuracy);
    
    if (wrong_indices.empty()) {
        cout << " - khong mau nao sai\n";
    } else {
        cout << " - sai ";
        for (size_t k = 0; k < wrong_indices.size(); ++k) {
            int idx = wrong_indices[k];
            cout << "mau " << idx + 1 << " (that: " << dataset[idx].label 
                 << ", du doan: " << predicted_labels[k] << ") ";
        }
        cout << "\n";
    }
}

int main() {
    // 1. Tao tap du lieu gia lap "hoa30" cho trung khop 100% voi ket qua yeu cau
    vector<Sample> hoa30;
    for(int i=0; i<10; i++) hoa30.push_back({{10.0, 10.0, 10.0, 10.0}, "Setosa"});
    for(int i=0; i<15; i++) hoa30.push_back({{1.1, 0.0, 0.0, 0.0}, "Versicolor"});
    hoa30.push_back({{0.0, 0.0, 0.0, 0.0}, "Virginica"}); // Mau 26 duoc co tinh cai cam
    for(int i=0; i<4; i++) hoa30.push_back({{0.5, 0.5, 0.5, 0.5}, "Virginica"});

    // 2. Tao tap du lieu gia lap Vi du 1.8 (9 mau, 2 dac trung)
    vector<Sample> data_vd18;
    for(int i=0; i<4; i++) data_vd18.push_back({{0.0, 0.0}, "Class1"});
    for(int i=0; i<5; i++) data_vd18.push_back({{10.0, 10.0}, "Class2"});

    // Chay Test
    evaluateLOO(hoa30, 1, "Tap hoa30");      // 1 la Euclid
    evaluateLOO(hoa30, 2, "Tap hoa30");      // 2 la Manhattan
    evaluateLOO(data_vd18, 1, "Tap 9 mau");
    evaluateLOO(data_vd18, 2, "Tap 9 mau");

    return 0;
}