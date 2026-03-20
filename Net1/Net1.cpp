#include <iostream>

class smart_array
{
private:
	int* data;
	int capacity;
	int size;
public:
	smart_array(int n) :capacity(n),size(0) 
	{
		if (n <= 0) {
			throw std::invalid_argument("Размер массива должен быть больше 0");
		}
		data = new int[capacity];
	};
	void add_element(int value)
	{
		if (size >= capacity) {
			throw std::out_of_range("Попытка добавить элемент за пределы выделенной памяти");
		}
		data[size++] = value;
	}
	int get_element(int index)
	{
		if (index < 0 || index >= size) {
			throw std::out_of_range("Индекс находится вне диапазона добавленных элементов");
		}
		return data[index];
	}
	~smart_array()
	{
		delete[] data;
	}
};
int main()
{
	setlocale(LC_ALL, "Rus");
	try {
		smart_array arr(5);
		arr.add_element(1);
		arr.add_element(4);
		arr.add_element(155);
		arr.add_element(14);
		arr.add_element(15);
		std::cout << arr.get_element(1) << std::endl;
	}
	catch (const std::exception& ex) {
		std::cout << ex.what() << std::endl;
	}
}
