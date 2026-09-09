#include <iostream> 
#include <string> 
#include <cctype> 
#include <cstdlib> 
using namespace std; 
string input; 
int pos; 
bool match(char c){ 
if(pos<input.length()&&input[pos]==c){ 
pos++; 
return true; 
} 
return false; 
} 
void E(); 
void Eprime(); 
void T(); 
void Tprime(); 
void F(); 
void E(){ 
T(); 
Eprime(); 
} 
void Eprime(){ 
if(match('+')){ 
T(); 
Eprime(); 
} 
} 
void T(){ 
F(); 
Tprime(); 
} 
void Tprime(){ 
if(match('*')){ 
F(); 
Tprime(); 
} 
} 
void F(){ 
if(match('(')){ 
E(); 
if(!match(')')){ 
cout<<"Error: expected )"<<endl; 
exit(0); 
} 
} 
else if(pos<input.length()&&isalnum(input[pos])){ 
pos++; 
} 
else{ 
cout<<"Error: unexpected symbol"<<endl; 
exit(0); 
} 
} 
int main(){ 
cout<<"Enter expression:"<<endl; 
cin>>input; 
pos=0; 
E(); 
if(pos==input.length()) 
cout<<"String is accepted by the grammar"<<endl; 
else 
cout<<"String is not accepted by the grammar"<<endl; 
return 0; 
} 
