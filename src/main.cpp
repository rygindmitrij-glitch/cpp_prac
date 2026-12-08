#include "DynamicArray.h"
#include <iostream>
#include <stdexcept>
#include <new>
#include <typeinfo>
#include <string>
#include <utility>
using namespace std;

void showStorageIdentity(DynamicArray<int> received, const int* originalData) {
    cout << (received.begin() == originalData) << "\n";
}

int main () {
    DynamicArray<int> arr(4);
    arr.printValues();
    DynamicArray<int> copy(arr);
    cout << (arr != copy) << "\n";
    cout << (arr == copy) << "\n";
    arr.set (2,100);
    cout << (arr != copy) << "\n";
    cout << (arr == copy) << "\n";
    arr.printValues();
    DynamicArray<int> vtoroy(2);
    vtoroy.set (1,100);
    vtoroy.set (0,100);
    arr.sub(vtoroy);
    arr.printValues();
    arr.add(vtoroy);
    arr.printValues();
    copy.printValues();
    cout << arr.get(2) << "\n";
    arr.add(99);
    arr.printsize();
    arr.printValues();

    try {
        arr.get(99);
    } catch (const out_of_range& error){
        cout << error.what() << "\n";
    }

    try{
        arr.set(1,101);
    } catch (const invalid_argument& error){
        cout << error.what() << "\n";
    }

    try{
        throw bad_alloc{};
    } catch (const bad_alloc& error){
        cout << error.what() << "\n";
    }

    DynamicArray<string> words(2);
    words.set(0, "привет");
    words.set(1, "мир");
    words.printValues();
    cout << words << "\n";

    DynamicArray<double> A(2);
    DynamicArray<double> B(2);
    A.set(0, 3.0);
    A.set(1, 4.0);
    cout << A.distance(B) << "\n";
    DynamicArray<double> C(1);

    try{
        A.distance(C);
    } catch (const invalid_argument& error){
        cout << error.what() << "\n";
    }

    try{
        words.distance(words);
    } catch (const bad_typeid& error){
        cout << error.what() << "\n";
    }

    copy += vtoroy;
    cout << copy << "\n";

    copy -= vtoroy;
    cout << copy << "\n";

    copy += 5;
    cout << copy << "\n";

    copy -= 5;
    cout << copy << "\n";

    for (auto& x : copy) {
        x = 7;
    }
    cout << copy << "\n";

    cout << arr[2] << "\n";

    try {
        arr[99];
    } catch (const out_of_range& error){
        cout << error.what() << "\n";
    }

    arr[0] = 45;
    cout << arr[0] << "\n";

    try {
        arr[0] = 101;
    } catch (const invalid_argument& error) {
        cout << error.what() << "\n";
    }
    cout << arr[0] << "\n";

    arr[1] = arr[0];
    cout << arr[1] << "\n";

    const DynamicArray<int>& view = copy;

    for (const auto& x : view) {
        cout << x << " ";
    }
    cout << "\n";

    DynamicArray<int> source(2);
    source.set(0, 10);
    source.set(1, 20);

    DynamicArray<int> moved(std::move(source));

    cout << moved << "\n";
    source.printsize();

    DynamicArray<int> target(1);
    target.set(0, 7);
    DynamicArray<int> donor(2);
    donor.set(0, 30);
    donor.set(1, 40);

    cout << target << "\n";
    target = std::move(donor);
    cout << target << "\n";
    donor.printsize();

    DynamicArray<int> sample(2);
    sample.set(0, 11);
    sample.set(1, 22);
    const int* originalData = sample.begin();

    cout << "Тот же адрес после копирования: ";
    showStorageIdentity(sample, originalData);
    cout << "Исходный массив после копирования: " << sample << "\n";

    cout << "Тот же адрес после перемещения: ";
    showStorageIdentity(std::move(sample), originalData);
    cout << "Размер источника после перемещения: ";
    sample.printsize();

    DynamicArray<int> assigned(1);
    assigned = moved;
    cout << "После копирующего присваивания: " << assigned << "\n";
    moved.set(0, 50);
    cout << "Копия после изменения источника: " << assigned << "\n";

}
