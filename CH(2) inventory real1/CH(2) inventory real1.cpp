#include <iostream>
#include <string>
#include <vector>
#include <algorithm>
class Item;
bool compareItemsByPrice(const Item& a, const Item& b);


template<typename T>

class Inventory
{
	T* pItems;
	int size_ = 0;
	int capacity_;
public:
	
	Inventory(const Inventory<T>& other)
	{
		capacity_ = other.capacity_;
		size_ = other.size_;
		pItems = new T[capacity_];
		if (other.pItems != nullptr)
		{
			for (int i = 0; i < size_; ++i)
			{
				pItems[i] = other.pItems[i];
			}
		}
	}
	Inventory(int capacity = 10)
	{
		capacity_ = capacity;
		if (capacity_ <= 0)
		{
			this->capacity_ = 1;
		}
		pItems = new T[capacity_];
	}
	~Inventory()
	{
		delete[] pItems;
		pItems = nullptr;
	}
	void AddItem(const T& item)
	{
		if (size_ < capacity_)
		{
			pItems[size_] = item;
			++size_;
		}
		else
		{
			std::cout << std::endl << "doubled your inventory!!! Now capacity:";
			Resize(capacity_ *2);
			std::cout << GetCapacity();
			pItems[size_] = item;
			++size_;
		}
	}
	void RemoveLastItem()
	{
		if (size_ > 0)
		{
			--size_;
		}
		else
		{
			std::cout << std::endl << "your inventory already empty";
			return;
		}
	}
	int GetSize()
	{
		return size_;
	}
	int GetCapacity()
	{
		return capacity_;
	}
	void PrintAllItem() const
	{
		for (int i = 0; i < size_; ++i)
		{
			std::cout << std::endl << "[name:" << pItems[i].GetName() << " " << "price:" << pItems[i].GetPrice() << "G]" << std::endl;
		}
	}
	void Assign(const Inventory<T>& other)
	{
		delete[] pItems;
		pItems = nullptr;
		
		capacity_ = other.capacity_;
		pItems = new T[capacity_];
		size_ = other.size_;
		if (pItems != nullptr)
		{
			for (int i = 0; i < size_; ++i)
			{
				pItems[i] = other.pItems[i];
			}
		}
	}
	void Resize(int newCapacitySize)
	{
		capacity_ = newCapacitySize;
		T* newCapacity = new T[capacity_];
		for (int i = 0; i < size_; ++i)
		{
			newCapacity[i] = pItems[i];
		}
		delete[] pItems;
		pItems = newCapacity;
		
	}
	void SortItems()
	{
		if (pItems != nullptr)
		{
			std::cout << "===================================================" << std::endl;
			std::sort(pItems, pItems + size_, compareItemsByPrice);
			for (int i = 0; i < size_; ++i)
			{
				std::cout << "name:" << pItems[i].GetName() << "price:" << pItems[i].GetPrice() << "\n";
				

			}
		}
	}
};
class Item
{
	int price_;
	std::string name_;
public:
	Item(std::string name = "commonItem", int price = 10)
	{
		name_ = name;
		price_ = price;
	}
	std::string GetName()
	{
		return name_;
	}
	int GetPrice() const 
	{
		return price_;
	}
};
bool compareItemsByPrice(const Item& a, const Item& b)
{
	return a.GetPrice() < b.GetPrice();
}



int main(void)
{

	Inventory<Item> inven(10);
	Item hpPotion("hpPotion", 21);
	Item uniqueSword("uniqueSword", 100);
	Item commonBow("commonBow");
	Item pigBlood("pigBlood", 15);
	Item mysteryBox("mysteryBox", 77);
	Item longinus("longinus", 1500);
	Item seaBean("seaBean", 2);
	Item flyingShoes("flyingShoes", 45);
	Item chattingTeacup("chattingTeacup", 33);
	Item manaPotion("manaPotion", 21);
	Item windRob("windRob", 61);


	inven.AddItem(commonBow);
	inven.PrintAllItem();
	std::cout << std::endl << "after add more item--";
	inven.AddItem(uniqueSword);
	inven.AddItem(hpPotion);

	inven.PrintAllItem();

	inven.AddItem(pigBlood);
	inven.AddItem(mysteryBox);
	inven.AddItem(longinus);
	inven.AddItem(seaBean);
	inven.AddItem(flyingShoes);
	inven.AddItem(chattingTeacup);
	inven.AddItem(manaPotion);

	inven.AddItem(windRob);
	inven.PrintAllItem();

	std::cout << std::endl << "------------------------------------------------------";

	inven.RemoveLastItem();
	inven.RemoveLastItem();
	inven.RemoveLastItem();

	inven.PrintAllItem();
	std::cout << std::endl << "=============================================================";
	Inventory<Item> invento(inven);
	invento.PrintAllItem();
	std::cout << std::endl << "============================================================";
	Inventory<Item> inventory;
	inventory.Assign(invento);
	inventory.PrintAllItem();

	inventory.Resize(12);
	std::cout << std::endl << inventory.GetCapacity();
	inventory.PrintAllItem();

	std::cout << compareItemsByPrice(longinus, seaBean);
	inventory.SortItems();








}