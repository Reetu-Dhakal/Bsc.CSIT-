#include <iostream> 
#include <iomanip> 
#include <string> 
#include <vector> 
#include <cctype> 
using namespace std; 
vector<string> keywords = { 
"int", "float", "double", "char", "if", "else", "while", "for", 
"do", "switch", "case", "break", "continue", "return", "void", 
"struct", "const", "static", "unsigned", "signed", "long", 
"short", "goto", "default", "sizeof", "class", "public", 
"private", "namespace", "using" 
}; 
bool isKeyword(const string &word) { 
for (const string &kw : keywords) { 
if (kw == word) 
return true; 
} 
return false; 
} 
int main() { 
string str; 
cout << "Enter a statement or expression:\n"; 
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
cout << left << setw(15) << token << ": " 
<< (isKeyword(token) ? "Keyword" : "Identifier") << "\n"; 
} 
else if (isdigit(str[i])) { 
string token = ""; 
while (i < len && (isdigit(str[i]) || str[i] == '.')) 
token += str[i++]; 
cout << left << setw(15) << token << ": Constant\n"; 
} 
else if (string("+-*/=<>!%&|").find(str[i]) != string::npos) { 
string token = ""; 
token += str[i++]; 
if (i < len && str[i] == '=' && 
string("=<>!").find(token[0]) != string::npos) { 
token += str[i++]; 
} 
cout << left << setw(15) << token << ": Operator\n"; 
} 
else if (string("(){}[];,").find(str[i]) != string::npos) { 
cout << left << setw(15) << string(1, str[i]) << ": Special Symbol\n"; 
i++; 
} 
else { 
i++; 
} 
} 
return 0; 
} 
