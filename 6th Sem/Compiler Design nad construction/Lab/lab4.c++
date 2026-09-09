#include <iostream> 
#include <string> 
#include <cctype> 
using namespace std; 
int main() { 
string str; 
cout << "Enter a string to check if it's a valid identifier:\n"; 
cin >> str; 
int state = 0; 
int len = str.length(); 
for (int i = 0; i < len; i++) { 
char ch = str[i]; 
switch (state) { 
case 0: 
if (isalpha(ch) || ch == '_') 
state = 1; 
else 
state = 2; 
break; 
case 1: 
if (isalnum(ch) || ch == '_') 
state = 1; 
else 
state = 2; 
break; 
case 2: 
break; 
} 
if (state == 2) 
break; 
} 
if (state == 1) 
cout << "\"" << str << "\" is a VALID identifier.\n"; 
else 
cout << "\"" << str << "\" is NOT a valid identifier.\n"; 
return 0; 
} 
