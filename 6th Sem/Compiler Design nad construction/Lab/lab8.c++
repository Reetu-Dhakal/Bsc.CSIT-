#include <iostream> 
#include <string> 
#include <vector> 
#include <set> 
#include <map> 
#include <iomanip> 
using namespace std; 
vector<pair<char,string> > prod; 
map<char,set<char> > firstSet; 
map<char,set<char> > followSet; 
map<pair<char,char>,string> table; 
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
set<char> firstOfString(string s){ 
set<char> result; 
if(s.length()==0){ 
result.insert('#'); 
return result; 
} 
bool allEpsilon=true; 
for(int i=0;i<s.length();i++){ 
set<char> temp=findFirst(s[i]); 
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
set<char> terminals; 
for(int i=0;i<prod.size();i++){ 
nonTerminals.insert(prod[i].first); 
string rhs=prod[i].second; 
for(int j=0;j<rhs.length();j++){ 
if(!isNonTerminal(rhs[j])&&rhs[j]!='#') 
terminals.insert(rhs[j]); 
} 
} 
for(char nt:nonTerminals) 
findFirst(nt); 
char startSymbol=prod[0].first; 
followSet[startSymbol].insert('$'); 
bool changed=true; 
while(changed){ 
changed=false; 
for(int i=0;i<prod.size();i++){ 
char A=prod[i].first; 
string rhs=prod[i].second; 
if(rhs=="#") 
continue; 
for(int j=0;j<rhs.length();j++){ 
char B=rhs[j]; 
if(!isNonTerminal(B)) 
continue; 
string rest=rhs.substr(j+1); 
set<char> firstRest=firstOfString(rest); 
int before=followSet[B].size(); 
for(char ch:firstRest){ 
if(ch!='#') 
followSet[B].insert(ch); 
} 
if(firstRest.find('#')!=firstRest.end()){ 
for(char ch:followSet[A]) 
followSet[B].insert(ch); 
} 
if((int)followSet[B].size()!=before) 
changed=true; 
} 
} 
} 
for(int i=0;i<prod.size();i++){ 
char A=prod[i].first; 
string rhs=prod[i].second; 
set<char> firstAlpha=firstOfString(rhs); 
for(char a:firstAlpha){ 
if(a!='#') 
table[make_pair(A,a)]=A+string("->")+rhs; 
} 
if(firstAlpha.find('#')!=firstAlpha.end()){ 
for(char b:followSet[A]) 
table[make_pair(A,b)]=A+string("->")+rhs; 
} 
} 
terminals.insert('$'); 
cout<<setw(6)<<" "; 
for(char t:terminals) 
cout<<setw(10)<<t; 
cout<<endl; 
for(char nt:nonTerminals){ 
cout<<setw(6)<<nt; 
for(char t:terminals){ 
pair<char,char> key=make_pair(nt,t); 
if(table.find(key)!=table.end()) 
cout<<setw(10)<<table[key]; 
else 
cout<<setw(10)<<"-"; 
} 
cout<<endl; 
} 
return 0; 
} 
