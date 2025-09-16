#include <iostream>
#include <vector>
#include <cstdlib>
#include <ctime>
#include <chrono>
#include <algorithm>

std::vector<int> random_list(int n , int min_val = 0, int max_val = 100){
    std::vector<int> arr(n);
    for (int i = 0; i<n;++i){
        arr[i] = min_val + rand() % (max_val - min_val + 1);
    }
    return arr;
}

int count_even(const std::vector<int>& arr){
    int count = 0;
    for (int i : arr){
        if (i%2 ==0){
            count ++;
        }
    }
    return count;
}

int count_odd(const std::vector<int>& arr){
    int count = 0;
    for (int i : arr){
        if (i%2 !=0){
            count ++;
        }
    }
    return count;
}

int main(){
    srand(static_cast<unsigned int>(time(nullptr)));

    std::vector<int> sizes = {100, 200, 400, 800, 1600};

    for (int n :sizes){
        std::vector<int> arr = random_list(n);

        auto start = std::chrono::high_resolution_clock::now();
        int even_1 = count_even(arr);
        int odd_1 = count_odd(arr);
        auto end  = std::chrono::high_resolution_clock::now();

        std::chrono::duration<double> elapsed_1 = end - start;

        
        auto start2 = std::chrono::high_resolution_clock::now();
        int even_2 = std::count_if(arr.begin(), arr.end(), [](int i ){return i % 2 ==0 ;});
        int odd_2 = std::count_if(arr.begin(), arr.end(), [](int i ){return i % 2 !=0 ;});
        auto end2  = std::chrono::high_resolution_clock::now();

        std::chrono::duration<double> elapsed_2 = end2 - start2;

        std ::cout << "Размер списка: " << n<< "\n";
        std::cout << "Подсчет через цикл: " << "четные = " << even_1 << ", нечентные = "<< odd_1 << ", время = " << elapsed_1.count()<< " секунд\n";
        std::cout << "Подсчет через count_if : " << "четные = " << even_2 << ", нечентные = "<< odd_2 << ", время = " << elapsed_2.count()<< " секунд\n";
       std ::cout << "--------------------------------------------\n";
    }

    return 0 ;
}