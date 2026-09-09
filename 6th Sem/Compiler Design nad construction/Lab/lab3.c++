#include <iostream> 
#include <string> 
#include <cctype> 
using namespace std; 
int main() { 
string str; 
cout << "Enter an expression/statement:\n"; 
getline(cin, str); 
int i = 0, len = str.length(); 
while (i < len) { 
if (isspace(str[i])) { 
i++; 
continue; 
} 
if (isalpha(str[i]) || str[i] == '_') { 
string token = ""; 
while (i < len && (isalnum(str[i]) || str[i] == '_')) 
token += str[i++]; 
cout << token << "\n"; 
} 
else if (isdigit(str[i])) { 
string token = ""; 
while (i < len && (isdigit(str[i]) || str[i] == '.')) 
token += str[i++]; 
cout << token << "\n"; 
} 
else if (string("+-*/=<>!%&|").find(str[i]) != string::npos) { 
string token = ""; 
token += str[i++]; 
if (i < len && str[i] == '=' && 
string("=<>!").find(token[0]) != string::npos) { 
token += str[i++]; 
} 
cout << token << "\n"; 
} 
else if (string("(){}[];,").find(str[i]) != string::npos) { 
cout << str[i] << "\n"; 
i++; 
} 
else { 
i++; 
} 
} 
return 0; 
} 
