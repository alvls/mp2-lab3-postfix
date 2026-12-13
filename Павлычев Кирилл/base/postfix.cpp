#include "postfix.h"
#include "stack.h"
#include <cctype>
#include <cmath>

int GetPriority(char op)
{
  if (op == '+' || op == '-') return 1;
  if (op == '*' || op == '/') return 2;
  return 0;
}

string TPostfix::ToPostfix()
{
  TStack<char> stack(100);
  postfix = "";
  
  for (size_t i = 0; i < infix.size(); i++)
  {
    char c = infix[i];
    if (isspace(c)) continue; 

    if (isalpha(c)) 
    {
      postfix += c;
    }
    else if (c == '(')
    {
      stack.Push(c);
    }
    else if (c == ')')
    {
      while (!stack.IsEmpty() && stack.Top() != '(')
      {
        postfix += stack.Pop();
      }
      if (!stack.IsEmpty()) stack.Pop(); // Убираем '('
    }
    else if (c == '+' || c == '-' || c == '*' || c == '/')
    {
      while (!stack.IsEmpty() && GetPriority(stack.Top()) >= GetPriority(c))
      {
        postfix += stack.Pop();
      }
      stack.Push(c);
    }
  }

  while (!stack.IsEmpty())
  {
    postfix += stack.Pop();
  }

  return postfix;
}

double TPostfix::Calculate()
{
  if (postfix.empty()) ToPostfix();

  TStack<double> stack(100);

  for (size_t i = 0; i < postfix.size(); i++)
  {
    char c = postfix[i];
    if (isalpha(c))
    {
      if (vars.find(c) == vars.end())
        throw string("Variable not set: ") + c;
      stack.Push(vars[c]);
    }
    else // Оператор
    {
      double b = stack.Pop();
      double a = stack.Pop();
      double res = 0;
      switch (c)
      {
      case '+': res = a + b; break;
      case '-': res = a - b; break;
      case '*': res = a * b; break;
      case '/': 
        if (b == 0) throw "Division by zero";
        res = a / b; 
        break;
      }
      stack.Push(res);
    }
  }

  return stack.Pop();
}