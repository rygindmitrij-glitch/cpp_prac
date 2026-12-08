#include <iostream>
#include <stdexcept>
#include <type_traits>
#include <cmath>
#include <typeinfo>
using namespace std;

template <typename T>

DynamicArray<T>:: DynamicArray(int size){
        size_ = size;
        data_ = new T[size_]{};
    }

    template <typename T>
    double DynamicArray<T>:: distance(const DynamicArray<T>& other) const{
        if constexpr (!is_arithmetic_v<T>){
            throw bad_typeid();
        } else{
            if (size_ != other.size_){
                throw invalid_argument("размеры массивов разные");
            }
            double sum = 0.0;

            for (int i = 0; i < size_; i++){
                double difference = static_cast<double>(data_[i]) - static_cast<double>(other.data_[i]);

                sum += difference * difference;
            }
            return sqrt(sum);
        }
    }

    template <typename T>
    bool DynamicArray<T>::operator==(const DynamicArray& other) const{
        if (size_ != other.size_) return false;
        for (int i = 0; i < size_; i++)
        {
            if (data_[i] != other.data_[i])return false;
            
        }
        return true;  
    }

    template <typename T>
    bool DynamicArray<T>::operator!=(const DynamicArray& other) const{
        return !(*this == other);
    }

    template <typename T>
    DynamicArray<T>& DynamicArray<T>::operator+=(const DynamicArray<T>& other) {
        add(other);
        return *this;
    }   

    template <typename T>
    DynamicArray<T>& DynamicArray<T>::operator-=(const DynamicArray<T>& other) {
        sub(other);
        return *this;
    }

    template <typename T>
    DynamicArray<T>& DynamicArray<T>::operator+=(T value) {
        for (int i = 0; i < size_; i++)
        {
            set(i, data_[i] + value);
        }
        
        return *this;
    }

    template <typename T>
    DynamicArray<T>& DynamicArray<T>::operator-=(T value) {
        for (int i = 0; i < size_; i++)
        {
            set(i, data_[i] - value);
        }
        
        return *this;
    }

    template <typename T>
    T* DynamicArray<T>::begin(){
        return data_;
    }

    template <typename T>
    T* DynamicArray<T>::end(){
        return (data_ + size_);
    }

    template <typename T>
    const T* DynamicArray<T>::begin() const {
        return data_;
    }

    template <typename T>
    const T* DynamicArray<T>::end() const {
        return data_ + size_;
    }

    template <typename T>
    typename DynamicArray<T>::ElementProxy DynamicArray<T>::operator[](int i) {
        if (i < 0 || i >= size_) {
            throw out_of_range("такого индекса в массиве нет");
        }
        return ElementProxy(*this, i);
    }


    template <typename T>
    const T& DynamicArray<T>::operator[](int i) const {
        if (i < 0 || i >= size_)
            {
                throw out_of_range("такого индекса в массиве нет");
            }
            return data_[i];
    }

    template <typename T>
    void DynamicArray<T>:: printsize (){
        cout << size_ << "\n";
    }
    template <typename T>
    DynamicArray<T>:: ~DynamicArray(){
        delete[] data_;
    }

    template <typename T>
    void DynamicArray<T>:: printValues (){
        for (int i = 0; i < size_; i++){
            cout << data_[i]<<" ";
        }
        cout << "\n";
    }

    template <typename T>
    void DynamicArray<T>:: set (int i, T value){
        if (i < 0 || i >= size_)
        {
            throw out_of_range("такого индекса в массиве нет");
        }
        if constexpr (is_integral_v<T>) {
            if (value > 100 || value < -100){
                throw invalid_argument("такое значение не может быть записано в массив");
            }
        }
        data_[i] = value;
    }

    template <typename T>
    T DynamicArray<T>:: get(int i){
        if (i < 0 || i >= size_)
        {
            throw out_of_range("такого индекса в массиве нет");
        }
        return data_[i];
    }

    template <typename T>
    DynamicArray<T>:: DynamicArray (const DynamicArray<T>& other){
        size_ =  other.size_;
        data_ = new T[size_]{};
        for (int i = 0; i < size_; i++)
        {
            data_[i] = other.data_[i];
        }
    }

    template <typename T>
    DynamicArray<T>& DynamicArray<T>::operator=(const DynamicArray<T>& other) {
        if (this == &other) {
            return *this;
        }

        T* newData = new T[other.size_]{};
        try {
            for (int i = 0; i < other.size_; i++) {
                newData[i] = other.data_[i];
            }
        } catch (...) {
            delete[] newData;
            throw;
        }

        delete[] data_;
        data_ = newData;
        size_ = other.size_;
        return *this;
    }

    template <typename T>
    DynamicArray<T>::DynamicArray(DynamicArray<T>&& other) noexcept {
        data_ = other.data_;
        size_ = other.size_;

        other.data_ = nullptr;
        other.size_ = 0;
    }

    template <typename T>
    DynamicArray<T>& DynamicArray<T>::operator=(DynamicArray<T>&& other) noexcept {
        if (this == &other) {
            return *this;
        }

        delete[] data_;
        data_ = other.data_;
        size_ = other.size_;

        other.data_ = nullptr;
        other.size_ = 0;
        return *this;
    }

    template <typename T>
    void DynamicArray<T>:: add(T value){
        if constexpr (is_integral_v<T>) {
            if (value > 100 || value < -100){
                throw invalid_argument("такое значение не может быть записано в массив");
            }
        }
        T* dataVREM = 0;
        dataVREM = new T[size_ + 1]{};
        for (int i = 0; i < size_; i++)
        {
            dataVREM[i] = data_[i];

        }
        dataVREM[size_] = value;
        delete[] data_;
        data_ = dataVREM;
        size_++;
    }

    template <typename T>
    void DynamicArray<T>:: add(const DynamicArray<T>& other){
        if (other.size_ > size_)
        {
            for (int i = 0; i < size_; i++)
            {
                data_[i] += other.data_[i];
            }
            
        } else {
            for (int i = 0; i < other.size_; i++)
            {
                data_[i] += other.data_[i];
            }
        }
        
    }

    template <typename T>
    void DynamicArray<T>:: sub(const DynamicArray<T>& other){
        if (other.size_ > size_)
        {
            for (int i = 0; i < size_; i++)
            {
                data_[i] -= other.data_[i];
            }
            
        } else {
            for (int i = 0; i < other.size_; i++)
            {
                data_[i] -= other.data_[i];
            }
        }
        
    }
