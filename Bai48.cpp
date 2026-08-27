#include <iostream>
#include <vector>
#include <string>
#include <cmath>
#include <functional>
#include <iomanip>

using namespace std;

struct Sample {
    vector<double> feat;
    string label;
};

double dist_euclid(const vector<double>& u, const vector<double>& v) {
    double sum = 0;
    for (size_t i = 0; i < u.size(); ++i) sum += (u[i] - v[i]) * (u[i] - v[i]);
    return sqrt(sum);
}

double dist_manhattan(const vector<double>& u, const vector<double>& v) {
    double sum = 0;
    for (size_t i = 0; i < u.size(); ++i) sum += abs(u[i] - v[i]);
    return sum;
}

vector<Sample> DATA30 = {
    // Setosa (1 - 10)
    {{5.1, 3.5, 1.4, 0.2}, "Setosa"}, {{4.9, 3.0, 1.4, 0.2}, "Setosa"},
    {{4.7, 3.2, 1.3, 0.2}, "Setosa"}, {{4.6, 3.1, 1.5, 0.2}, "Setosa"},
    {{5.0, 3.6, 1.4, 0.2}, "Setosa"}, {{5.4, 3.9, 1.7, 0.4}, "Setosa"},
    {{4.6, 3.4, 1.4, 0.3}, "Setosa"}, {{5.0, 3.4, 1.5, 0.2}, "Setosa"},
    {{4.4, 2.9, 1.4, 0.2}, "Setosa"}, {{4.9, 3.1, 1.5, 0.1}, "Setosa"},
    // Versicolor (11 - 20)
    {{7.0, 3.2, 4.7, 1.4}, "Versicolor"}, {{6.4, 3.2, 4.5, 1.5}, "Versicolor"},
    {{6.9, 3.1, 4.9, 1.5}, "Versicolor"}, {{5.5, 2.3, 4.0, 1.3}, "Versicolor"},
    {{6.5, 2.8, 4.6, 1.5}, "Versicolor"}, {{6.0, 2.9, 4.5, 1.6}, "Versicolor"}, // 16
    {{4.9, 2.4, 3.3, 1.0}, "Versicolor"}, {{6.6, 2.9, 4.6, 1.3}, "Versicolor"},
    {{5.2, 2.7, 3.9, 1.4}, "Versicolor"}, {{5.0, 2.0, 3.5, 1.0}, "Versicolor"},
    // Virginica (21 - 30)
    {{6.3, 3.3, 6.0, 2.5}, "Virginica"}, {{5.8, 2.7, 5.1, 1.9}, "Virginica"},
    {{7.1, 3.0, 5.9, 2.1}, "Virginica"}, {{6.3, 2.9, 5.6, 1.8}, "Virginica"},
    {{6.4, 3.1, 5.6, 2.1}, "Virginica"}, // 25
    {{6.0, 2.7, 5.1, 1.6}, "Virginica"}, // 26
    {{7.7, 3.8, 6.7, 2.2}, "Virginica"},
    {{6.4, 2.8, 5.6, 2.1}, "Virginica"}, // 28
    {{7.2, 3.0, 5.8, 1.6}, "Virginica"},
    {{6.5, 3.0, 5.7, 1.8}, "Virginica"}  // 30
};

tuple<string, int, double> predict_1nn(const vector<double>& target, const vector<Sample>& dataset, 
                                      function<double(const vector<double>&, const vector<double>&)> dist_fn, 
                                      int skip_idx = -1) {
    double min_dist = 1e18;
    int best_idx = -1;
    string best_label = "";

    for (size_t i = 0; i < dataset.size(); ++i) {
        if ((int)i == skip_idx) continue;
        double d = dist_fn(target, dataset[i].feat);
        if (d < min_dist) {
            min_dist = d;
            best_idx = i + 1;
            best_label = dataset[i].label;
        }
    }
    return {best_label, best_idx, min_dist};
}

pair<int, int> leave_one_out(const vector<Sample>& dataset, 
                             function<double(const vector<double>&, const vector<double>&)> dist_fn) {
    int correct = 0;
    int n = dataset.size();
    for (int i = 0; i < n; ++i) {
        auto [lbl, idx, d] = predict_1nn(dataset[i].feat, dataset, dist_fn, i);
        if (lbl == dataset[i].label) correct++;
    }
    return {correct, n};
}

int main() {
    cout << "--- BAI 48: KHOANG CACH MANHATTAN VS EUCLID (C++) ---\n";
    vector<double> new_sample = {6.5, 3.0, 5.5, 2.0};

    auto [lbl_e, idx_e, dist_e] = predict_1nn(new_sample, DATA30, dist_euclid);
    auto [lbl_m, idx_m, dist_m] = predict_1nn(new_sample, DATA30, dist_manhattan);

    auto [corr_e, n] = leave_one_out(DATA30, dist_euclid);
    auto [corr_m, _] = leave_one_out(DATA30, dist_manhattan);

    auto [lbl26_m, idx26_m, dist26_m] = predict_1nn(DATA30[25].feat, DATA30, dist_manhattan, 25);

    cout << "\n" << left << setw(38) << "DO DO EUCLID" << " | " << setw(38) << "DO DO MANHATTAN" << "\n";
    cout << string(80, '-') << "\n";
    cout << "Mau moi -> " << lbl_e << " (Mau " << idx_e << ", d=" << fixed << setprecision(4) << dist_e << ")  | "
         << "Mau moi -> " << lbl_m << " (Mau " << idx_m << ", d=" << dist_m << ")\n";
    cout << "LOO Accuracy: " << corr_e << "/" << n << " (" << setprecision(2) << (double)corr_e/n*100 << "%)          | "
         << "LOO Accuracy: " << corr_m << "/" << n << " (" << (double)corr_m/n*100 << "%)\n";
    cout << "Mau 26 (LOO): Du doan Dung            | "
         << "Mau 26 (LOO): Sai -> " << lbl26_m << " (Mau " << idx26_m << ", d=" << setprecision(1) << dist26_m << ")\n";

    return 0;
}