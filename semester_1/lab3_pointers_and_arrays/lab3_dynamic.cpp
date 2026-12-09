#include <iostream>
#include <random>

void fill_array(int* arr, int n, int mode) {
    if (mode == 1) {
        std::cout << "Enter " << n << " elements:\n";
        for (int i = 0; i < n; i++) {
            std::cin >> arr[i];
        }
    } else {
        int min_val, max_val;
        std::cout << "Enter random range (min max): ";
        std::cin >> min_val >> max_val;

        if (min_val > max_val) {
            int temp = min_val;
            min_val = max_val;
            max_val = temp;
        }

        std::random_device rd;
        std::mt19937 gen(rd());
        std::uniform_int_distribution<int> dist(min_val, max_val);

        for (int i = 0; i < n; i++) {
            arr[i] = dist(gen);
        }
    }
}

void print_array(const int* arr, int n) {
    for (int i = 0; i < n; i++) {
        std::cout << arr[i] << " ";
    }
    std::cout << "\n";
}

int main() {
    int n;
    std::cout << "Enter array length: ";
    std::cin >> n;

    if (n <= 0) {
        std::cout << "Error: array length must be positive\n";
        return 1;
    }

    int mode;
    std::cout << "Enter 1 for manual input or 2 for random: ";
    std::cin >> mode;

    if (mode != 1 && mode != 2) {
        std::cout << "Error: invalid input mode\n";
        return 1;
    }

    int* arr = new int[n];
    fill_array(arr, n, mode);

    std::cout << "Original array:\n";
    print_array(arr, n);

    int a, b;
    std::cout << "Enter segment [a, b]: ";
    std::cin >> a >> b;

    if (a > b) {
        std::cout << "Error: invalid segment (a must be <= b)\n";
        delete[] arr;
        return 1;
    }

    int pos = 0;
    for (int i = 0; i < n; i++) {
        if (arr[i] < a || arr[i] > b) {
            int temp = arr[i];
            for (int j = i; j > pos; j--) {
                arr[j] = arr[j - 1];
            }
            arr[pos] = temp;
            pos++;
        }
    }

    std::cout << "Transformed array:\n";
    print_array(arr, n);

    delete[] arr;
    return 0;
}
