//Создайте приложение «Склад».Приложение должно реализовывать такую
//функциональность :
//• Добавление товара на склад
//• Удаление товара со склада
//• Замена товара
//• Поиск товара
//o По названию
//o Производителю
//o По цене
//o Группе товара(Например, минеральная вода или консервы)
//o Дате поступления на склад
//o Сроку годности
//• Хранить всю информацию в файлах
//• Сортировка товара
//o По цене
//o По группе товара

#include <iostream>
#include <fstream>
#include <cstdio>

using namespace std;

struct Product
{
    char name[50];
    char maker[50];
    float price;
    char group[50];
    char date[20];
    char expire[20];
};

void addProduct();
void showProducts();
void deleteProduct();
void replaceProduct();

void searchByName();
void searchByMaker();
void searchByPrice();
void searchByGroup();

void sortByPrice();
void sortByGroup();

int main()
{
    int choice;

    do
    {
        cout << "\n===== SKLAD =====\n";
        cout << "1 - Add product\n";
        cout << "2 - Show all products\n";
        cout << "3 - Delete product\n";
        cout << "4 - Replace product\n";
        cout << "5 - Search by name\n";
        cout << "6 - Search by maker\n";
        cout << "7 - Search by price\n";
        cout << "8 - Search by group\n";
        cout << "9 - Sort by price\n";
        cout << "10 - Sort by group\n";
        cout << "0 - Exit\n";
        cout << "Choice: ";
        cin >> choice;

        switch (choice)
        {
        case 1: addProduct(); break;
        case 2: showProducts(); break;
        case 3: deleteProduct(); break;
        case 4: replaceProduct(); break;
        case 5: searchByName(); break;
        case 6: searchByMaker(); break;
        case 7: searchByPrice(); break;
        case 8: searchByGroup(); break;
        case 9: sortByPrice(); break;
        case 10: sortByGroup(); break;
        case 0: cout << "Exit...\n"; break;
        default: cout << "Wrong choice!\n";
        }

    } while (choice != 0);

    return 0;
}

void addProduct()
{
    Product p;
    ofstream file("warehouse.txt", ios::app);

    cout << "Name: ";
    cin >> p.name;

    cout << "Maker: ";
    cin >> p.maker;

    cout << "Price: ";
    cin >> p.price;

    cout << "Group: ";
    cin >> p.group;

    cout << "Date: ";
    cin >> p.date;

    cout << "Expire: ";
    cin >> p.expire;

    file << p.name << " "
        << p.maker << " "
        << p.price << " "
        << p.group << " "
        << p.date << " "
        << p.expire << endl;

    file.close();

    cout << "Added!\n";
}

void showProducts()
{
    Product p;
    ifstream file("warehouse.txt");

    cout << "\n--- ALL PRODUCTS ---\n";

    while (file >> p.name >> p.maker >> p.price >> p.group >> p.date >> p.expire)
    {
        cout << p.name << " "
            << p.maker << " "
            << p.price << " "
            << p.group << " "
            << p.date << " "
            << p.expire << endl;
    }

    file.close();
}

void deleteProduct()
{
    Product p;
    char name[50];

    cout << "Enter name to delete: ";
    cin >> name;

    ifstream file("warehouse.txt");
    ofstream temp("temp.txt");

    while (file >> p.name >> p.maker >> p.price >> p.group >> p.date >> p.expire)
    {
        int i = 0;
        int same = 1;

        while (name[i] != '\0' || p.name[i] != '\0')
        {
            if (name[i] != p.name[i])
            {
                same = 0;
                break;
            }
            i++;
        }

        if (same == 0)
        {
            temp << p.name << " "
                << p.maker << " "
                << p.price << " "
                << p.group << " "
                << p.date << " "
                << p.expire << endl;
        }
    }

    file.close();
    temp.close();

    remove("warehouse.txt");
    rename("temp.txt", "warehouse.txt");

    cout << "Deleted!\n";
}

void replaceProduct()
{
    Product p;
    char name[50];

    cout << "Enter name to replace: ";
    cin >> name;

    ifstream file("warehouse.txt");
    ofstream temp("temp.txt");

    while (file >> p.name >> p.maker >> p.price >> p.group >> p.date >> p.expire)
    {
        int i = 0;
        int same = 1;

        while (name[i] != '\0' || p.name[i] != '\0')
        {
            if (name[i] != p.name[i])
            {
                same = 0;
                break;
            }
            i++;
        }

        if (same == 1)
        {
            cout << "New data:\n";

            cout << "Name: ";
            cin >> p.name;

            cout << "Maker: ";
            cin >> p.maker;

            cout << "Price: ";
            cin >> p.price;

            cout << "Group: ";
            cin >> p.group;

            cout << "Date: ";
            cin >> p.date;

            cout << "Expire: ";
            cin >> p.expire;
        }

        temp << p.name << " "
            << p.maker << " "
            << p.price << " "
            << p.group << " "
            << p.date << " "
            << p.expire << endl;
    }

    file.close();
    temp.close();

    remove("warehouse.txt");
    rename("temp.txt", "warehouse.txt");

    cout << "Replaced!\n";
}

void searchByName()
{
    Product p;
    char name[50];

    cout << "Enter name: ";
    cin >> name;

    ifstream file("warehouse.txt");

    while (file >> p.name >> p.maker >> p.price >> p.group >> p.date >> p.expire)
    {
        int i = 0;
        int same = 1;

        while (name[i] != '\0' || p.name[i] != '\0')
        {
            if (name[i] != p.name[i])
            {
                same = 0;
                break;
            }
            i++;
        }

        if (same)
            cout << p.name << " " << p.price << endl;
    }

    file.close();
}

void searchByMaker()
{
    Product p;
    char maker[50];

    cout << "Enter maker: ";
    cin >> maker;

    ifstream file("warehouse.txt");

    while (file >> p.name >> p.maker >> p.price >> p.group >> p.date >> p.expire)
    {
        int i = 0;
        int same = 1;

        while (maker[i] != '\0' || p.maker[i] != '\0')
        {
            if (maker[i] != p.maker[i])
            {
                same = 0;
                break;
            }
            i++;
        }

        if (same)
            cout << p.name << " " << p.maker << endl;
    }

    file.close();
}

void searchByPrice()
{
    Product p;
    float price;

    cout << "Enter price: ";
    cin >> price;

    ifstream file("warehouse.txt");

    while (file >> p.name >> p.maker >> p.price >> p.group >> p.date >> p.expire)
    {
        if (p.price == price)
            cout << p.name << " " << p.price << endl;
    }

    file.close();
}

void searchByGroup()
{
    Product p;
    char group[50];

    cout << "Enter group: ";
    cin >> group;

    ifstream file("warehouse.txt");

    while (file >> p.name >> p.maker >> p.price >> p.group >> p.date >> p.expire)
    {
        int i = 0;
        int same = 1;

        while (group[i] != '\0' || p.group[i] != '\0')
        {
            if (group[i] != p.group[i])
            {
                same = 0;
                break;
            }
            i++;
        }

        if (same)
            cout << p.name << " " << p.group << endl;
    }

    file.close();
}

void sortByPrice()
{
    Product p[100];
    int n = 0;

    ifstream file("warehouse.txt");

    while (file >> p[n].name >> p[n].maker >> p[n].price >> p[n].group >> p[n].date >> p[n].expire)
    {
        n++;
    }

    file.close();

    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < n - 1; j++)
        {
            if (p[j].price > p[j + 1].price)
            {
                Product t = p[j];
                p[j] = p[j + 1];
                p[j + 1] = t;
            }
        }
    }

    cout << "\n--- SORTED BY PRICE ---\n";

    for (int i = 0; i < n; i++)
    {
        cout << p[i].name << " " << p[i].price << endl;
    }
}

void sortByGroup()
{
    Product p[100];
    int n = 0;

    ifstream file("warehouse.txt");

    while (file >> p[n].name >> p[n].maker >> p[n].price >> p[n].group >> p[n].date >> p[n].expire)
    {
        n++;
    }

    file.close();

    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < n - 1; j++)
        {
            int k = 0;
            int swapFlag = 0;

            while (p[j].group[k] != '\0' || p[j + 1].group[k] != '\0')
            {
                if (p[j].group[k] > p[j + 1].group[k])
                {
                    swapFlag = 1;
                    break;
                }
                if (p[j].group[k] < p[j + 1].group[k])
                    break;

                k++;
            }

            if (swapFlag)
            {
                Product t = p[j];
                p[j] = p[j + 1];
                p[j + 1] = t;
            }
        }
    }

    cout << "\n--- SORTED BY GROUP ---\n";

    for (int i = 0; i < n; i++)
    {
        cout << p[i].name << " " << p[i].group << endl;
    }
} 