#include <iostream>
#include <string>
#include "postfix.h"

using namespace std;

void Menu() {
    cout << "0 - выход\n"
        << "1 - установить инфикс (начните с этого)\n"
        << "2 - посмотреть инфикс\n"
        << "3 - получить и увидеть токенизацию инфикса\n"
        << "4 - получить и увидеть постфикс\n"
        << "5 - посчитать выражение\n";
}

void main()
{
    std::setlocale(LC_NUMERIC, "C");

    std::setlocale(LC_CTYPE, "Russian");
    std::setlocale(LC_COLLATE, "Russian"); 

    TPostfix postfix("a + b");

    while (true) {
        Menu();
        std::string flag;
        cin >> flag;

        if (flag == "0") {
            return;
        }
        else if (flag == "1") {
            std::string str;

            cout << "Введите новый инфикс:\n";

            cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::getline(cin, str);

            postfix.SetInfix(str);

            cout << "Инфикс изменен\n";
        }
        else if (flag == "2") {
            cout << "Инфикс: " << postfix.GetInfix() << endl;
        }
        else if (flag == "3") {
            cout << "Токенизация инфикса: " << postfix.GetTokenization() << endl;
        }
        else if (flag == "4") {
            postfix.ToPostfix();
            cout << "Постфикс: " << postfix.GetPostfix() << endl;
        }
        else if (flag == "5") {
            cout << "Ответ на выражение: " << postfix.Calculate() << endl;
        }
    }

}
