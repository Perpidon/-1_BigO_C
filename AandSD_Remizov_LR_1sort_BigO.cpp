#include <iostream>
#include <vector>
#include <cstdlib>
#include <ctime>
#include <chrono>

std::vector<int> random_list(int n , int min_val = 0, int max_val = 100){
    std::vector<int> arr(n);
    for (int i = 0; i<n;++i){
        arr[i] = min_val + rand() % (max_val - min_val + 1);
    }
    return arr;
}

std::vector<int> search_duplicates(const std::vector<int>& arr){
    std::vector<int> dublicates;
    int len = arr.size();
    for (int i  = 0; i < len ;i++){
        for(int j = i+1;j<len;j++){
            if (arr[i] == arr[j]){
                dublicates.push_back(arr[j]);
                break;
            }
        }
    }
    return dublicates;
}
int main(){
    srand(static_cast<unsigned int>(time(nullptr)));

    std::vector<int> sizes = {100, 200, 400, 800, 1600};

    for (int n :sizes){
        std::vector<int> arr = random_list(n);

        auto start = std::chrono::high_resolution_clock::now();
        std::vector<int> dublic = search_duplicates(arr);
        auto end  = std::chrono::high_resolution_clock::now();

        std::chrono::duration<double> elapsed = end - start;

        std ::cout << "Размер списка: " << n<< "\n";
        std ::cout << "Количество дубликатов: " << dublic.size()<< "\n";
        std ::cout << "Время поиска: " << elapsed.count()<< " секунд\n";
        std ::cout << "Сложность алгоритма: O(n**2)\n";
        std ::cout << "---------------------------------\n";
    }

    return 0 ;
}