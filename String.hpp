#include <iostream>
#ifndef STRING_H
#define STRING_H
class String {
   
public:

    /* Конструкторы */

    // конструктор инициализации
    String() : data_(nullptr), size_(0), capacity_(0) {}
    
    // конструктор инициализации с веделением памяти
    String(const char* str) : data_(nullptr), size_(0), capacity_(0) {
        try
        {
        if (str) {
            size_ = calcLength(str);
            capacity_ = size_ * 2 + 1;
            data_ = new char[capacity_];
            copyString(data_, str);
        }
    }
        catch(const std::bad_alloc& e)
        {
            throw std::runtime_error("Memory allocation failed in String (constructor)::reallocate");
        }
       
    }
    
    // Конструктор копирования
    String(const String& other) : data_(nullptr), size_(0), capacity_(0) {
        try
        {
        if (other.data_) {
            size_ = other.size_;
            capacity_ = other.capacity_;
            data_ = new char[capacity_];
            copyString(data_, other.data_);
        }
        }
        catch(const std::bad_alloc& e)
        {
            throw std::runtime_error("Memory allocation failed in String (constructor)::reallocate");
        }
            
    }

    // Конструктор перемещения
    String(String&& other) noexcept : data_(nullptr), size_(0), capacity_(0) {
        swap(other);
    }


    // Деструктор
    ~String() noexcept{
        delete[] data_;
    }
    
    // Геттеры
    size_t getSize() const { return size_; }
    bool isEmpty() const { return size_ == 0; }
    size_t getCapacity() const { return capacity_; }
    const char* getData() const {return data_ ? data_ : "";}

    /*Операторы*/

    // Оператор присваивания с копированием (copy-and-swap)
    String& operator=(const String& other); 
    
    // Оператор присваивания с перемещением
    String& operator=(String&& other) noexcept ;
    
    // Оператор присваивания для C-строк
    String& operator=(const char* str);
    
    // Оператор доступа по индексу
    char& operator[](size_t index); 
    
    // Оператор доступа по индексу (без изменений)
    const char& operator[](size_t index) const; 

    // оператор конкатенации
    String operator+(const String& other) const;

    // оператор конкатенации (дописывание)
    String& operator+=(const String& other);

    // оператор конкатенации (дописывание) для литералов
    String& operator+=(const char* str);

    // сравнения строк
    bool operator==(const String& other) const;
    bool operator!=(const String& other) const;
    bool operator<(const String& other) const;
    bool operator>(const String& other) const;

    // Для литералов
    bool operator!=(const char* ch) const;
    bool operator==(const char* ch) const;
    bool operator<(const char* ch) const;
    bool operator>(const char* ch) const;
   /* Вспомогательные методы */

    // Метод swap
    void swap(String& other) noexcept; 

    // метод ннахождения длины строки
    size_t calcLength(const char* str) const; 

    // метод копирование данных из строки 
    void copyString(char* newData, const char* oldData) const;

    //метод увелечения capacity
    void reallocate(size_t newCapacity); 
    
    // метод очистки 
    void clear();

    // метод замены символа в строке
    String replace(const char& oldChar, const char& newChar);
    
    private:

    /* Поля */

    char* data_;
    size_t size_;
    size_t capacity_;

};

#endif