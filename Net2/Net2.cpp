#include <iostream>
#include <stdexcept>

class smart_array {
private:
    int* data;
    int capacity;
    int current_size;

public:
    smart_array(int size) : capacity(size), current_size(0) {
        if (size <= 0) throw std::invalid_argument("Size must be > 0");
        data = new int[capacity];
    }

    smart_array(const smart_array& other)
        : capacity(other.capacity), current_size(other.current_size)
    {
        data = new int[capacity];
        for (int i = 0; i < current_size; i++) {
            data[i] = other.data[i];
        }
    }

    smart_array& operator=(const smart_array& other) {
        if (this != &other) {
            int* new_data = new int[other.capacity];

            for (int i = 0; i < other.current_size; i++) {
                new_data[i] = other.data[i];
            }

            delete[] data;

            data = new_data;
            capacity = other.capacity;
            current_size = other.current_size;
        }
        return *this;
    }


    void add_element(int value) {
        if (current_size >= capacity)
            throw std::out_of_range("Array overflow");

        data[current_size++] = value;
    }

    int get_element(int index) const {
        if (index < 0 || index >= current_size)
            throw std::out_of_range("Invalid index");

        return data[index];
    }

    ~smart_array() {
        delete[] data;
    }
};

int main()
{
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
	smart_array arr(5);
	arr.add_element(1);
	arr.add_element(4);
	arr.add_element(155);

	smart_array new_array(2);
	new_array.add_element(44);
	new_array.add_element(34);

    new_array = arr;
}
