#include <iostream> 
#include <string> 
#include <vector> 
#include <set> 
#include <map> 
using namespace std; 
vector<pair<char,string> > prod; 
map<char,set<char> > firstSet; 
bool isNonTerminal(char c){ 
return c>='A'&&c<='Z'; 
} 
set<char> findFirst(char c){ 
if(!isNonTerminal(c)){ 
set<char> s; 
s.insert(c); 
return s; 
} 
if(firstSet.find(c)!=firstSet.end()) 
return firstSet[c]; 
set<char> result; 
for(int i=0;i<prod.size();i++){ 
if(prod[i].first==c){ 
string rhs=prod[i].second; 
if(rhs=="#"){ 
result.insert('#'); 
continue; 
} 
bool allEpsilon=true; 
for(int j=0;j<rhs.length();j++){ 
set<char> temp=findFirst(rhs[j]); 
for(char ch:temp){ 
if(ch!='#') 
result.insert(ch); 
} 
if(temp.find('#')==temp.end()){ 
allEpsilon=false; 
break; 
} 
} 
if(allEpsilon) 
result.insert('#'); 
} 
} 
firstSet[c]=result; 
return result; 
} 
int main(){ 
int n; 
cout<<"Enter number of productions:"<<endl; 
cin>>n; 
cout<<"Enter productions (format A=BC, use # for epsilon):"<<endl; 
for(int i=0;i<n;i++){ 
string p; 
cin>>p; 
char lhs=p[0]; 
string rhs=p.substr(2); 
prod.push_back(make_pair(lhs,rhs)); 
} 
set<char> nonTerminals; 
for(int i=0;i<prod.size();i++) 
nonTerminals.insert(prod[i].first); 
for(char nt:nonTerminals){ 
set<char> f=findFirst(nt); 
cout<<"FIRST("<<nt<<") = { "; 
int count=0; 
for(char c:f){ 
if(count>0) 
cout<<","; 
cout<<c; 
count++; 
} 
cout<<" }"<<endl; 
} 
return 0; 
} 
