/*
from strivers

1. Infix to Postfix Conversion

    You are given a string expression representing a valid infix 
    mathematical expression. Your task is to convert this expression into 
    its equivalent postfix notation, also known as Reverse Polish 
    Notation (RPN).

    The expression may include:

    Operands: single lowercase English letters (a to z) or single-digit 
    numbers (0 to 9)
    Binary operators: +, -, *, /, ^
    Parentheses: ( and ) to indicate grouping and precedence
    Operator precedence (from highest to lowest):

    ^ (exponentiation)
    *, / (multiplication and division)
    +, - (addition and subtraction)



        Input: expression = "a+b*c"
        Output: "abc*+"
            Multiplication has higher precedence than addition, so b * c is 
            evaluated first, then added to a.
*/

/*
RPN
approach
    we have 3 levels of priority
        pow ^       - 3
        mult, div   - 2
        add,sub     - 1
        rest        - 0

    operand [0-9, a-z, A-Z]
    operator [+,-,/,*,(,),^]

    for each idx
        if operand push ans
        if operator and level > st.top, push
            else push top into ans, pop

        closing bracket
            pop till opening bracket
*/
#include <string>
#include <unordered_map>
#include <stack>
using namespace std;
/*
a*b+c
    a,b st=[*]
    with +, we pop * into ans
    then ab*c  st = [+]
    final ans = ab*c+

a-b+c
    this is actually (a-b) + c
    so equal precedence follows left to right

    ab, st = [-]
    ab-c+

a / b * c
    is actually
        (a/b)*c
            so we must pop again

a^b^c
    is RIGHT associative
    a ^ (b ^ c)
        we dont pop

*/
string infixToPostfix(string s) {
    
    stack<char> st;
    string ans;        

    unordered_map<char, int> priority = {
        {'^', 3},
        {'*', 2},
        {'/', 2},
        {'+', 1},
        {'-', 1}
    };

    for(char c : s) {

        // operand
        // if( (c >= 'A' && c <= 'Z') || 
        //     (c >= 'a' && c <= 'z') ||
        //     (c >= '0' && c <= '9')
        // ) {
        //     ans += c;
        // }
        // Operand
        if(isalnum(c)) {
            ans += c;
        }

        // opening bracket, push st
        else if(c == '(') {
            st.push(c);
        }            

        // closing bracket, push st till opening found
        else if(c == ')') {            
            while(!st.empty() && st.top() != '(') {
                ans += st.top();
                st.pop();
            }

            if(!st.empty())
                st.pop(); // pop last opening            
        }

        // operator
        else {
            // pop same level priority into ans
            // except ^, it doesnt follow LEFT first
            // guard against ( as a stopper
            while(!st.empty() && st.top() != '(' &&
                  (priority[c] < priority[st.top()] ||
                   (priority[c] == priority[st.top()] && c != '^'))) {

                ans += st.top();
                st.pop();
            }
            st.push(c);
        }        
    }

    while(!st.empty()) {
        ans += st.top();
        st.pop();
    }

    return ans;
}

int main() {
    string s =  "a+b*c";
    auto x = infixToPostfix(s); // abc*+

    s = "(a+b)*c";
    x = infixToPostfix(s); // ab+c*

    s = "a-b+c";
    x = infixToPostfix(s); // ab-c+
    return 0;
}