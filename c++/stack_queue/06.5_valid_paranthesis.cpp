#include <iostream>
#include <stack>
#include <algorithm>
#include <vector>
#include <unordered_map>

using namespace std;

bool isValid(string str) {
    unordered_map<char, char> mpp;
    mpp[')'] = '(';
    mpp['}'] = '{';
    mpp[']'] = '[';


    stack<char> st;

    for(char c : str) {
        auto it = mpp.find(c);

        // closing bracket
        if(it == mpp.end()) {

            // opening bracket, push
            st.push(c);            
        }
        else {

            // closing with no prefix can never be balanced
            if(st.empty())
                return false;

            // (] can never be balanced
            if(it->second != st.top()) 
                return false;          
            
            // balanced, pop
            st.pop();
        }        
    }
    return st.empty();
}

int main() {
    
    string str = "()[{}()]";
    auto x = isValid(str);

    str = "[()";
    x = isValid(str);
    
    return 0;
}


