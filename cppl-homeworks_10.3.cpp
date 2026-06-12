#include <iostream>

template <typename T>
class UniquePtr 
{
public:
    // Конструктор, принимающий сырой указатель
    explicit UniquePtr(T* ptr = nullptr) : m_ptr(ptr) {}

    // Запрещаем копирующий конструктор и оператор присваивания
    UniquePtr(const UniquePtr&) = delete;
    UniquePtr& operator=(const UniquePtr&) = delete;

    // Перегрузка оператора * для получения объекта
    T& operator*() const 
    {
        return *m_ptr;
    }

    // Метод release, который освобождает владение и возвращает сырой указатель
    T* release() 
    {
        T* temp = m_ptr;
        m_ptr = nullptr; // Устанавливаем указатель в nullptr, чтобы избежать двойного освобождения
        return temp;
    }

    // Деструктор
    ~UniquePtr() 
    {
        delete m_ptr; // Освобождаем ресурс, если он был выделен
    }

private:
    T* m_ptr; // Указатель на управляемый объект
};

// Пример использования
int main()
{
    UniquePtr<int> ptr(new int(42));

    std::cout << *ptr << std::endl; // Выводит 42

    int* rawPtr = ptr.release(); // Освобождаем владение и получаем сырой указатель
    std::cout << *rawPtr << std::endl; // Выводит 42

    delete rawPtr; // Необходимо вручную освободить память, так как UniquePtr больше не управляет ею

    return 0;
}