#include <iostream> 
#include <sstream> 
#include <string> 
#include <vector> 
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
string line, word; 
cout << "Enter a line of code/text:\n"; 
getline(cin, line); 
stringstream ss(line); 
while (ss >> word) { 
if (isKeyword(word)) 
cout << word << " -> Keyword\n"; 
else 
cout << word << " -> Not a keyword\n"; 
} 
return 0; 
} 
