#ifndef __POSTFIX_H__
#define __POSTFIX_H__

#include <string>
#include "stack.h"
#include <vector>
#include <map>
#include "..\gtest\gtest.h"

using namespace std;

class TPostfix
{
  string infix;
  std::vector<std::string> postfix = std::vector<std::string>();
  std::map<std::string, double> vars;
private:
    FRIEND_TEST(TPostfix, is_number_prevents_first_point);
    FRIEND_TEST(TPostfix, is_number_can_have_only_one_point);
    FRIEND_TEST(TPostfix, is_number_prevents_letters);
    FRIEND_TEST(TPostfix, is_var_starts_with_letter);
    FRIEND_TEST(TPostfix, is_var_prevents_punctuation);
    FRIEND_TEST(TPostfix, NEGATE_is_not_variable);

    static std::map<std::string, int> priority;

    bool IsNumber(std::string str);
    bool IsVar(std::string str);

    std::string vector_to_string(std::vector<std::string> vector) {
        std::string result = "";

        if (vector.empty()) { return result; }

        for (const std::string& word : vector) {
            result += (word + " ");
        }
        return result;
    }

  double GetVar(std::string var);
public:
  TPostfix()
  {
    infix = "a + b";
  }
  TPostfix(const std::string& str) : infix(str) {}

  string GetInfix() { return infix; }
  void SetInfix(const std::string& str) { infix = str; }

  std::vector<std::string> Tokenize(const std::string& str) const;
  std::string GetTokenization() {
      return vector_to_string(Tokenize(infix));
  }

  std::vector<std::string> ToPostfix();
  std::string GetPostfix() { 
      return vector_to_string(postfix);
  }

  double Calculate(); // Ввод переменных, вычисление по постфиксной форме
};

#endif
