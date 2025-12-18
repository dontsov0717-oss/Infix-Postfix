#include <iostream>
#include <stack>
#include <string>
#include <cctype>
using namespace std;

int priority(char op) {
    if (op == '+' || op == '-') return 1;
    if (op == '*' || op == '/') return 2;
    if (op == '^') return 3;
    return 0;
}

bool isOperator(char c) {
    return c == '+' || c == '-' || c == '*' || c == '^';
}

string infixToPostfix(const string& infix) {
    stack<char> st;
    string postfix;

    for (size_t i = 0; i < infix.length(); i++) {
        if (isspace(infix[i])) continue;
        if (isdigit(infix[i])) {
            while (i < infix.length() && isdigit(infix[i])) {
                postfix += infix[i];
                i++;
            }
            postfix += ' ';
            i--;
        }
        else if (infix[i] == '(') {
            st.push('(');
        }
        else if (infix[i] == ')') {
            while (!st.empty() && st.top() != '(') {
                postfix += st.top();
                postfix += ' ';
                st.pop();
            }
            st.pop();
        }
        else if (isOperator(infix[i])) {
            while (!st.empty() &&
                   priority(st.top()) >= priority(infix[i])) {
                postfix += st.top();
                postfix += ' ';
                st.pop();
                   }
            st.push(infix[i]);
        }
    }
    while (!st.empty()) {
        postfix += st.top();
        postfix += ' ';
        st.pop();
    }
    return postfix;
}

int main() {
    string infix;
    cout << "Infix: ";
    getline(cin, infix);
    cout << "Postfix: ";
    cout << infixToPostfix(infix) << endl;
    return 0;
}