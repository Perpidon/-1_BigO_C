#include <iostream>
#include <vector>
#include <cstdlib>
#include <ctime>
#include <chrono>
#include <algorithm>

//генерация случайного списка чисел
std::vector<int> random_list(int n , int min_val = 0, int max_val = 100){
    std::vector<int> arr(n);
    for (int i = 0; i<n;++i){
        arr[i] = min_val + rand() % (max_val - min_val + 1);
    }
    return arr;
}

std::vector<int> deleting_elements(const std::vector<int>& arr, int dell_num){
    std::vector<int> new_list;
    for (int num: arr){
        if (num != dell_num){
            new_list.push_back(num);
        }
    }
    return new_list;

}

std::vector<int> deleting_elements_remove_if(std::vector<int>& arr, int dell_num){
    auto it = std::remove_if(arr.begin(), arr.end(),[dell_num](int num){return num ==dell_num;});
    arr.erase(it, arr.end());
    return arr;
}

void draw_bar(const std::string& label, double value, double max_value, int width = 50) {
    int bar_len = static_cast<int>((value / max_value) * width);
    if (bar_len == 0) bar_len = 1;
    std::cout << label << " (" << value << " ceк): "
              << std::string(bar_len, '#') << "\n";
}

int main(){
    srand(static_cast<unsigned int>(time(nullptr)));

    std::vector<int> sizes = {1000, 10000, 100000};

    for (int n :sizes){
        std::vector<int> arr = random_list(n);
        int count = arr.size();
        auto start = std::chrono::high_resolution_clock::now();
        std::vector<int> new_list = deleting_elements(arr,18);
        auto end  = std::chrono::high_resolution_clock::now();

        std::chrono::duration<double> time = end - start;

        auto start_2= std::chrono::high_resolution_clock::now();
        std::vector<int> new_list_2 = deleting_elements_remove_if(arr,18);
        auto end_2  = std::chrono::high_resolution_clock::now();

        std::chrono::duration<double> time_2 = end_2 - start_2;

        std ::cout << "Размер списка: " << n<< "\n";
        std ::cout << "Количество удаленных элементов: " << count - new_list.size()<< "\n";
        std ::cout << "Время работы простого метода: " << time.count()<< " секунд\n";
        std ::cout << "Время работы оптимизированного метода: " << time_2.count()<< " секунд\n";
        std ::cout << "Сложность алгоритма: O(n)\n";
        std ::cout << "---------------------------------\n";

        // Визуализация времени
        double max_time = std::max(time.count(), time_2.count());
        std::cout << "Визуализация времени (пропорциональные полоски):\n";
        draw_bar("Просто метод          ", time.count(), max_time);
        draw_bar("Оптимизированный метод", time_2.count(), max_time);
        std::cout << "---\n";
    }

    return 0 ;
}