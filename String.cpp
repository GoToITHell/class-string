#include <iostream>
#include "String.hpp"

  /*Операторы*/

    // Оператор присваивания с копированием (copy-and-swap)
    String& String::operator=(const String& other) {
        if (this != &other) {
            String temp(other);  
            swap(temp);         
        }
        return *this;
    }

    // Оператор присваивания с перемещением
    String& String::operator=(String&& other) noexcept {
        if (this != &other) {
            swap(other);
        }
        return *this;
    }
    
     // Оператор присваивания для C-строк
    String& String::operator=(const char* str) {
        String temp(str);  
        swap(temp);       
        return *this;
    }

     // Оператор доступа по индексу
    char& String:: operator[](size_t index) {
        if (index >=size_ || index < 0){
            throw std::out_of_range("Index went beyond the mass");
        }
        return data_[index];
    }

     // Оператор доступа по индексу (без изменений)
    const char& String::operator[](size_t index) const {
    if (index >=size_ || index < 0){
            throw std::out_of_range("Index went beyond the mass");
        }
        return data_[index];
    }

    //опаретор конкатенации
    String String::operator+(const String& other) const{
        try
        {
             String result = String();
            result.capacity_ = capacity_+other.capacity_ + 1;
            result.size_ = size_ + other.size_;
            result.data_ = new char[result.capacity_];

            for (size_t i=0; i< size_; i++){
                result.data_[i] = data_[i];

            }

            for (size_t i = 0; i < other.size_; i++){
            result.data_[size_ + i] = other.data_[i];
            }
        
        result.data_[result.size_] = '\0';
        return result;
        }
         catch(const std::bad_alloc& e)
        {
            throw std::runtime_error("Memory allocation failed in String::reallocate");
        }
        
   
    }

    //опаретор конкатенации (дописывание)
    String& String::operator+=(const String& other){ 

        if (other.size_ == 0) {
            return *this;}

        reallocate((size_+other.size_)*2);

        for (size_t i =0; i<other.size_; i++){
            data_[size_+i] = other.data_[i];
        }

        size_ +=other.size_;
        data_[size_] = '\0';

        return *this;
    }

    // оператор конкатенации (дописывание) для литералов
    String& String::operator+=(const char* str){
        if (calcLength(str)== 0) {
            return *this;}

        size_t sizeLiteral= calcLength(str);
            reallocate((size_+sizeLiteral)*2);

        for (size_t i =0; i<sizeLiteral; i++){
            data_[size_+i] = str[i];
        }

        size_ +=sizeLiteral;
        data_[size_] = '\0';
        
        return *this;
            
    }

    // Метод swap
    void String::swap(String& other) noexcept {
        std::swap(data_, other.data_);
        std::swap(size_, other.size_);
        std::swap(capacity_, other.capacity_);
    }

/* Вспомогательные методы */

    // метод очистки
    void String::clear(){
        delete [] data_;
        size_ = 0;
        capacity_ = 0;
    }

    // метод замены символа в строке
    String String::replace(const char& oldChar, const char& newChar){
        try {
        if (static_cast<int>(newChar) > 127 ){
            throw std::invalid_argument("ERROR: incorrect argument!");
        } 
            String result = String();
            result.capacity_ = capacity_*2 + 1;
            result.size_ = size_;
            result.data_ = new char[result.capacity_];

            for (int i = 0; i < size_; i++){
                result.data_[i] = data_[i];
                if(data_[i] == oldChar){
                    result.data_[i] = newChar;
                    }
                }
            return result;
        }
        catch(const std::bad_alloc& e)
        {
            throw std::runtime_error("Memory allocation failed in String::reallocate");
        }
    }
    
    // метод нахождения длины строки
    size_t String::calcLength(const char* str) const {
        if (!str) return 0;
        size_t len = 0;
        while (str[len] != '\0') {
            len++;
        }
        return len;
    }

    // метод копирование данных из строки 
    void String::copyString(char* newData, const char* oldData) const {
        if (!oldData) return;
        size_t i = 0;
        while (oldData[i] != '\0') {
            newData[i] = oldData[i];
            i++;
        }
        newData[i] = '\0';
    }

    //метод увелечения capacity
     void String::reallocate(size_t newCapacity) {
        if (newCapacity <= capacity_) return;
        try
        {
        char* newData = new char[newCapacity+1];
        if (data_) {
            copyString(newData, data_);
            delete[] data_;
        } else {
            newData[0] = '\0';
        }
        data_ = newData;
        capacity_ = newCapacity;
        }
        catch(const std::bad_alloc& e)
        {
            throw std::runtime_error("Memory allocation failed in String::reallocate");
        }
        
    }

    // сравнение
        bool String::operator==(const String& other) const{
            if (size_ != other.size_){
                return 0;
            }

            for (size_t i =0; i< size_; i++){
                if (data_[i] != other.data_[i]){
                    return 0;
                }
            }
            return 1;

        }

    bool String::operator!=(const String& other) const{

        if (size_ != other.size_){
                return 1;
            }

            for (size_t i =0; i< size_; i++){
                if (data_[i] != other.data_[i]){
                    return 1;
                }
            }
            return 0;

        }

   bool String::operator!=(const char* ch) const{
        size_t chSize = calcLength(ch);
        if (size_ != chSize){
            return 1;
        }

        for (size_t i =0; i< size_; i++){
            if (data_[i] != ch[i]){
                return 1;
            }
        }
        return 1;

    }
    
    bool String::operator==(const char* ch) const{
        size_t chSize = calcLength(ch);
        if (size_ != chSize){
            return 0;
        }

        for (size_t i =0; i< size_; i++){
            if (data_[i] != ch[i]){
                return 0;
            }
        }
        return 1;

    }

    bool String::operator<(const char* ch) const{
        size_t chSize = calcLength(ch);
        if (size_ < chSize){
            return 1;
        }
        return 0;
    }  

    bool String::operator>(const char* ch) const{
        size_t chSize = calcLength(ch);
        if (size_ > chSize){
            return 1;
        }
        return 0;
    }  

    bool String::operator<(const String& other) const{
          if (size_ < other.size_){
                return 1;
            }
            return 0;
    }
    bool String::operator>(const String& other) const{
  if (size_ > other.size_){
                return 1;
            }
            return 0;
    }
    