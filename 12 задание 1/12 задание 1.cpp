#include <iostream>
using namespace std;

template <typename T>

class Deque {
private:
    T* arr;
    int power;
    int d_size;
    int fr_id;
    int bck_id;

    void resize() 
    {
        int newpower = power * 2;
        T* newarr = new T[newpower];
        for (int i = 0; i < d_size; i++) {
            newarr[i] = arr[(fr_id + i) % power];
        }
        delete[] arr;
        arr = newarr;
        fr_id = 0;
        bck_id = d_size;
        power = newpower;
    }

public:
    Deque() : power(2), d_size(0), fr_id(0), bck_id(0) {
        arr = new T[power];
    }

    Deque(const Deque& other) : power(other.power), d_size(other.d_size),
        fr_id(other.fr_id), bck_id(other.bck_id)
    {
        arr = new T[power];
        for (int i = 0; i < d_size; i++)
        {
            arr[i] = other.arr[i];
        }
    }

    ~Deque()
    {
        delete[] arr;
    }

    T& operator[](int index)
    {
        return arr[(fr_id + index) % power];
    }

    const T& operator[](int index) const
    {
        return arr[(fr_id + index) % power];
    }

    void push_back(const T& val)
    {
        if (d_size == power)
        {
            resize();
        }
        arr[bck_id] = val;
        bck_id = (bck_id + 1) % power;
        d_size++;
    }

    void pop_back()
    {
        if (d_size > 0)
        {
            arr[bck_id] = NULL;
            bck_id = (bck_id - 1 + power) % power;
            d_size--;
        }
    }

    void push_front(const T& val)
    {
        if (d_size == power)
        {
            resize();
        }
        fr_id = (fr_id - 1 + power) % power;
        arr[fr_id] = val;
        d_size++;
    }
    void pop_front()
    {
        if (d_size > 0)
        {
            arr[fr_id] = NULL;
            fr_id = (fr_id + 1 + power) % power;
            d_size--;
        }
    }
    T& front()
    {
        return arr[fr_id];
    }

    const T& front() const
    {
        return arr[fr_id];
    }

    T& back()
    {
        return arr[(bck_id - 1 + power) % power];
    }

    const T& back() const
    {
        return arr[(bck_id - 1 + power) % power];
    }

    bool empty() const
    {
        return d_size == 0;
    }

    int size() const
    {
        return d_size;
    }
    int first() const
    {
        return fr_id;
    }
    int last() const
    {
        return bck_id;
    }

    class Iter
    {
    private:
        Deque* deque;
        int index;

    public:
        Iter(Deque* deque, int index) : deque(deque), index(index) {}

        T& operator*()
        {
            return (*deque)[index];
        }

        //декремент и инкремент
        Iter& operator++()
        {
            index++;
            return *this;
        }

        Iter operator++(int)
        {
            Iter temp = *this;
            (*this)++;
            return temp;
        }

        Iter& operator--()
        {
            index--;
            return *this;
        }

        Iter operator--(int)
        {
            Iter temp = *this;
            (*this)--;
            return temp;
        }
        //операторы сравнения
        bool operator==(const Iter& other) const
        {
            return index == other.index;
        }

        bool operator!=(const Iter& other) const
        {
            return !(*this == other);
        }
    };

    Iter begin()
    {
        return Iter(this, 0);
    }
    const Iter begin() const
    {
        return Iter(const_cast<Deque*>(this), 0);
    }

    Iter end()
    {
        return Iter(this, d_size);
    }
    const Iter end() const
    {
        return Iter(const_cast<Deque*>(this), d_size);
    }

};

int main() {
    setlocale(LC_ALL, "ru");

    Deque<int> deque;

    // добавляем все элементы в конец
    deque.push_back(1);
    deque.push_back(2);
    deque.push_back(3);
    deque.push_back(4);
    for (int i = 0; i < deque.size(); i++) {
        cout << deque[i] << " ";
    }
    cout << '\n';
    cout << "айди первого элемента в массиве " << deque.first() << " айди последнего элемента в массиве " << deque.last() << '\n';
    cout << "размер: " << deque.size() << '\n';

    // добавляем 0 в начало
    deque.push_front(0);
    cout << "пушнули 0 в начало:\n";
    for (int i = 0; i < deque.size(); i++) {
        cout << deque[i] << " ";
    }
    cout << '\n';
    cout << "айди первого элемента в массиве " << deque.first() << " айди последнего элемента в массиве " << deque.last() << '\n';
    cout << "размер: " << deque.size() << '\n';

    // добавляем 5 в конец
    deque.push_back(5);
    cout << "пушнули 5 в конец:\n";
    for (int i = 0; i < deque.size(); i++) {
        cout << deque[i] << " ";
    }
    cout << '\n';
    cout << "айди первого элемента в массиве " << deque.first() << " айди последнего элемента в массиве " << deque.last() << '\n';
    cout << "размер: " << deque.size() << '\n';

    // удаляем элемент с начала
    deque.pop_front();
    cout << "удалим элемент с начала:\n";
    for (int i = 0; i < deque.size(); i++) {
        cout << deque[i] << " ";
    }
    cout << '\n';
    cout << "айди первого элемента в массиве " << deque.first() << " айди последнего элемента в массиве " << deque.last() << '\n';
    cout << "размер: " << deque.size() << '\n';

    deque.push_back(6);
    cout << "пушнули 6 в конец:\n";
    for (int i = 0; i < deque.size(); i++) {
        cout << deque[i] << " ";
    }
    cout << '\n';
    cout << "айди первого элемента в массиве " << deque.first() << " айди последнего элемента в массиве " << deque.last() << '\n';
    cout << "размер: " << deque.size() << '\n';

    deque.pop_front();
    cout << "удалим элемент с начала:\n";
    for (int i = 0; i < deque.size(); i++) {
        cout << deque[i] << " ";
    }
    cout << '\n';
    cout << "айди первого элемента в массиве " << deque.first() << " айди последнего элемента в массиве " << deque.last() << '\n';
    cout << "размер: " << deque.size() << '\n';

    deque.push_back(7);
    cout << "пушнули 7 в конец:\n";
    for (int i = 0; i < deque.size(); i++) {
        cout << deque[i] << " ";
    }
    cout << '\n';
    cout << "айди первого элемента в массиве " << deque.first() << " айди последнего элемента в массиве " << deque.last() << '\n';
    cout << "размер: " << deque.size() << '\n';

    return 0;
}