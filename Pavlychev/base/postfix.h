#ifndef __POSTFIX_H__
#define __POSTFIX_H__

#include <string>
#include <map>
#include "stack.h"

using namespace std;

class TPostfix
{
  string infix;
  string postfix;
  map<char, double> vars;
public:
  TPostfix()
  {
    infix = "a + b";
  }
  TPostfix(const string& expr) : infix(expr) {}
  
  string GetInfix() { return infix; }
  string GetPostfix() { return postfix; }
  void SetVariable(char name, double value) { vars[name] = value; }
  
  string ToPostfix();
  double Calculate();
};

#endif