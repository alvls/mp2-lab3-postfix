#include "postfix.h"
#include "stack.h"
#include <iostream>

std::map<std::string, int> TPostfix::priority = {
        {"+", 1}, {"-", 1}, {"*", 2}, {"/", 2}, {"NEGATE", 3}
};

bool TPostfix::IsNumber(std::string str) {
    if (str.empty()) { return false; }
    if (!std::isdigit(str[0])) { return false; } // чтобы .85 не считалось за число

    bool point_flag = false;

    for (char ch : str) {
        if (!std::isdigit(ch) && !(ch == '.')) { return false; }
        else if (ch == '.') {
            if (point_flag == true) { return false; } // найдено две точки
            point_flag = true;
        }
    }

    return true;
}

bool TPostfix::IsVar(std::string str) {
    if (str.empty()) { return false; }
    if (str == "NEGATE") { return false; }

    if (!std::isalpha(str[0])) { return false; }
    for (char ch : str) {
        if (!std::isalpha(ch) && !std::isdigit(ch)) { return false; }
    }
    return true;
}

std::vector<std::string> TPostfix::Tokenize(const std::string& str) const {
    std::vector<std::string> result;
    std::string current_token = "";
    bool space = false;

    for (size_t k = 0; k < str.size(); k++) {
        if (std::isspace(str[k])) {
            space = true;
        }
        if (str[k] == '+' || str[k] == '*' || str[k] == '/' || str[k] == '(' || str[k] == ')') {
            space = false;
            if (!current_token.empty()) { result.push_back(current_token); current_token = ""; }
            result.push_back(std::string{ str[k] });
        }
        else if (str[k] == '-') {
            space = false;
            if (current_token.empty()) { result.push_back("NEGATE"); }
            else {
                if (!current_token.empty()) { result.push_back(current_token); current_token = ""; }
                result.push_back(std::string{ str[k] });
            }
        }
        else if (std::isdigit(str[k])) {
            if (space == true && !current_token.empty()) { result.push_back(current_token); }
            space = false;
            current_token += str[k];
        }
        else if (str[k] == '.') {
            space = false;
            if (!current_token.empty() && std::isdigit(current_token[0]) && current_token.find('.') == std::string::npos) { current_token += "."; }
        }
        else if (std::isalpha(str[k])) {
            if (space == true && !current_token.empty()) { result.push_back(current_token); }
            space = false;
            if (current_token.empty() || std::isalpha(current_token[0])) { current_token += str[k]; }
        }
        else { continue; }
    }

    if (!current_token.empty()) { result.push_back(current_token); current_token = ""; }

    return result;
}

std::vector<std::string> TPostfix::ToPostfix()
{
    std::vector<std::string> result;
    if (infix.empty()) { postfix = result; return result; }

    std::vector<std::string> tokens = Tokenize(infix);
    TStack<std::string> ops(100);

    for (const std::string& token : tokens) {
        if (IsNumber(token) || (IsVar(token))) {
            result.push_back(token);

            while (!ops.Empty() && ops.Top() == "NEGATE") { result.push_back("NEGATE"); ops.Pop(); }
        }
        else if (token == "(") {
            ops.Push("(");
        }
        else if (token == ")") {
            while (!ops.Empty() && ops.Top() != "(") {
                result.push_back(ops.Top());
                ops.Pop();
            }

            if (ops.Empty()) { throw std::exception("забыли открывающую скобку"); }
            ops.Pop();
        }
        else if (token == "NEGATE") {
            ops.Push("NEGATE");
        }
        else if (token == "+" || token == "-" || token == "*" || token == "/") {
            while (!ops.Empty() && ops.Top() != "(" && priority[ops.Top()] >= priority[token]) {
                result.push_back(ops.Top());
                ops.Pop();
            }

            ops.Push(token);
        }
    }

    while (!ops.Empty()) { // закрыть остаток стека
        if (ops.Top() == "(") { throw std::exception("забыли закрывающую скобку"); }

        result.push_back(ops.Top());
        ops.Pop();
    }

    postfix = result;
    return result;
}

double TPostfix::Calculate() // (a + b) * c => a b + c *  || a + b * (-c) => a b c NEGATE * +
{
    ToPostfix();

    TStack<double> tokens(100);

    if (postfix.empty()) { return 0; }

    for (const std::string& token : postfix) {
        if (IsVar(token) && token != "NEGATE") {  // операнды
            if (vars.find(token) == vars.end()) {
                vars[token] = GetVar(token);
            }

            tokens.Push(vars[token]);

            continue;
        }
        else if (IsNumber(token)) { tokens.Push(std::stod(token)); continue; }
        
        if (tokens.Empty()) { throw std::exception("к чему применять унарную операцию?"); } // унарные операции

        double a = tokens.Pop();

        if (token == "NEGATE") {
            tokens.Push(-a);

            continue;
        }

        if (tokens.Empty()) { throw std::exception("к чему применять бинарную операцию?"); } // бинарные операции

        double b = tokens.Pop();

        if (token == "+") {
            tokens.Push(b + a);
            continue;
        }
        else if (token == "-") {
            tokens.Push(b - a);
            continue;
        }
        else if (token == "*") {
            tokens.Push(b * a);
            continue;
        }
        else if (token == "/") {
            if (a == 0) { throw std::exception("деление на 0"); }

            tokens.Push(b / a);
            continue;
        }

        tokens.Push(b); tokens.Push(a); // на случай если операцию не распознал
    }

    if (tokens.Count() > 1) { throw std::exception("что за лишние токены?"); }
    if (tokens.Empty()) { throw std::exception("где ответ?"); }

    vars.clear();

    return tokens.Top();
}

double TPostfix::GetVar(std::string var) {
    double val;
    
    cout << "Введите что такое " << var << endl;
    cin >> val;

    return val;
}
