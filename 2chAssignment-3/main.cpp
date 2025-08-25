#include <iostream>
#include "Inventory.h" // 위 코드 저장된 헤더 파일

using namespace std;

// 테스트용 아이템
struct Item : public AbleInventory {
    string name;
    int price;

    Item() : name(""), price(0) {} // 기본 생성자 필요
    Item(const string& n, int p) : name(n), price(p) {}

    void Print() const override {
        cout << "Item: " << name << ", Price: " << price << endl;
    }

    int GetPrice() const override {
        return price;
    }
};

int main() {
    Inventory<Item> inv(5);

    // 아이템 추가
    inv.AddItem(Item("Sword", 100));
    inv.AddItem(Item("Shield", 150));
    inv.AddItem(Item("Potion", 50));

    cout << "원래 인벤토리:" << endl;
    inv.PrintAllItems();

    // 복사 생성자 테스트
    Inventory<Item> copyInv(inv);
    cout << "\n복사된 인벤토리:" << endl;
    copyInv.PrintAllItems();

    // 마지막 아이템 제거
    inv.RemoveLastItem();
    cout << "\n마지막 아이템 제거 후 원래 인벤토리:" << endl;
    inv.PrintAllItems();

    // Resize 테스트
    inv.Resize(10);
    inv.AddItem(Item("Bow", 120));
    cout << "\nResize 후 인벤토리:" << endl;
    inv.PrintAllItems();

    // 정렬 테스트
    inv.SortItems();
    cout << "\n가격 기준 정렬 후 인벤토리:" << endl;
    inv.PrintAllItems();

    return 0;
}