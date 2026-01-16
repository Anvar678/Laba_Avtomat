#pragma once

template <typename T>
class myVec
{
public:
    // Типы
    typedef T* iterator;
    typedef const T* const_iterator;

    // Конструкторы и деструктор
    myVec() : data(nullptr), capacity(0), sz(0)
    {
    }

    myVec(int initialSize, const T& initialValue = T())
        : data(nullptr), capacity(0), sz(0)
    {
        assign(initialSize, initialValue);
    }

    // Копирующий конструктор
    myVec(const myVec& other) : data(nullptr), capacity(0), sz(0)
    {
        if (other.sz > 0)
        {
            capacity = other.sz;
            sz = other.sz;
            data = new T[capacity];
            for (int i = 0; i < sz; i++)
                data[i] = other.data[i];
        }
    }

    // Оператор копирующего присваивания
    myVec& operator=(const myVec& other)
    {
        if (this != &other)
        {
            delete[] data;
            data = nullptr;
            capacity = 0;
            sz = 0;

            if (other.sz > 0)
            {
                capacity = other.sz;
                sz = other.sz;
                data = new T[capacity];
                for (int i = 0; i < sz; i++)
                    data[i] = other.data[i];
            }
        }
        return *this;
    }

    ~myVec()
    {
        delete[] data;
    }

    
    void push_back(const T& value)
    {
        if (sz >= capacity)
            resize_capacity();
        data[sz] = value;
        sz++;
    }

    void pop_back()
    {
        if (sz > 0)
            sz--;
    }

    void assign(int newSize, const T& value)
    {
        delete[] data;
        sz = newSize;
        capacity = newSize;
        if (newSize > 0)
        {
            data = new T[capacity];
            for (int i = 0; i < sz; i++)
                data[i] = value;
        }
        else
        {
            data = nullptr;
        }
    }

    void clear()
    {
        sz = 0;
    }

    void resize(int newSize, const T& value = T())
    {
        if (newSize < sz)
        {
            sz = newSize;
        }
        else if (newSize > sz)
        {
            if (newSize > capacity)
            {
                // Увеличиваем capacity до newSize
                int newCapacity = newSize;
                T* newData = new T[newCapacity];
                for (int i = 0; i < sz; i++)
                    newData[i] = data[i];
                delete[] data;
                data = newData;
                capacity = newCapacity;
            }
            // Заполняем новые элементы
            for (int i = sz; i < newSize; i++)
                data[i] = value;
            sz = newSize;
        }
    }

    // Доступ к элементам
    T& operator[](int index)
    {
        return data[index];
    }

    const T& operator[](int index) const
    {
        return data[index];
    }

    T& at(int index)
    {
        return data[index];
    }

    const T& at(int index) const
    {
        return data[index];
    }

    T* get_data()
    {
        return data;
    }

    //Информация о контейнере
    int size() const
    {
        return sz;
    }

    int capacity_size() const
    {
        return capacity;
    }

    bool empty() const
    {
        return sz == 0;
    }

    //Итераторы
    iterator begin()
    {
        return data;
    }

    const_iterator begin() const
    {
        return data;
    }

    iterator end()
    {
        return data + sz;
    }

    const_iterator end() const
    {
        return data + sz;
    }

private:
    T* data;
    int capacity;
    int sz;

    void resize_capacity()
    {
        int newCapacity = (capacity == 0) ? 1 : capacity * 2;
        T* newData = new T[newCapacity];
        for (int i = 0; i < sz; i++)
            newData[i] = data[i];
        delete[] data;
        data = newData;
        capacity = newCapacity;
    }
};
