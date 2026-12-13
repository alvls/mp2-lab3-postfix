#include <iostream>
#include <string>
#include "postfix.h"

using namespace std;

int main()
{
  setlocale(LC_ALL, "Russian");
  
  // Пример: a + b * c (нужно будет ввести значения a, b, c)
  TPostfix postfix("a + b * c"); 
  
  cout << "Арифметическое выражение: " << postfix.GetInfix() << endl;
  postfix.ToPostfix();
  cout << "Постфиксная форма: " << postfix.GetPostfix() << endl;

  // Вводим значения переменных
  postfix.SetVariable('a', 2);
  postfix.SetVariable('b', 3);
  postfix.SetVariable('c', 4);

  double res = postfix.Calculate();
  cout << "Результат: " << res << endl; // Ожидается 2 + 3*4 = 14

  return 0;
}