#pragma once
#include <vector>
#include <iostream>
#include <algorithm>

struct AbleInventory {
	virtual void Print() const = 0;
	virtual int GetPrice() const = 0;
	virtual ~AbleInventory() = default;
};

template<typename T>
bool compareItemsByPrice(const T& a, const T& b) {
	return a.GetPrice() < b.GetPrice();
}

template<typename T>
class Inventory
{
private:
	T* m_pItems = nullptr;
	int m_Capacity;
	int m_Size;
public:
	Inventory(int capacity=10) {
		m_Capacity = capacity;
		m_pItems = new T[capacity];
		m_Size = 0;
	}
	~Inventory() {
		delete[] m_pItems;
		m_pItems = nullptr;
	}

	void AddItem(const T& item) {
		if (m_Capacity < m_Size) {
			std::cout << "가방이 가득 찼습니다\n";
			return;
		}
		m_pItems[m_Size] = item;
		m_Size++;
	}
	void RemoveLastItem() {
		m_Size--;
	}
	int GetSize() const { return m_Size; }
	int GetCapacity() const { return m_Capacity; }
	void PrintAllItems() const {
		for (int i = 0; i < m_Size; i++) {
			m_pItems[i].Print();
		}
	}

	void Assign(const Inventory<T>& other) {
		if (this == &other) return;
		m_Capacity = other.m_Capacity;
		m_Size = other.m_Size;
		delete[] m_pItems;
		m_pItems = new T[m_Capacity];
		for (int i = 0; i < m_Size; ++i) {
			m_pItems[i] = other.m_pItems[i];
		}
		std::cout << "인벤토리 복사 완료" << std::endl;
	}
	Inventory(const Inventory<T>& other) {
		Assign(other);
	}	
	void Resize(int newCapacity) {
		if (m_Size > newCapacity) m_Size = newCapacity;
		T* newArray = new T[newCapacity];
		for (int i = 0; i < m_Size; ++i) {
			newArray[i] = m_pItems[i];
		}
		delete[] m_pItems;
		m_pItems = newArray;
		m_Capacity = newCapacity;
	}
	void SortItems(){
		std::sort(m_pItems, m_pItems + m_Size, compareItemsByPrice<T>);
	}
};

