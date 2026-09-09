#include <iostream> 
#include <string> 
#include <vector> 
#include <map> 
using namespace std; 
map<pair<int,char>,string> action; 
map<pair<int,char>,int> go_to; 
char lhs[]={' ','E','E','T','T','F','F'}; 
int rlen[]={0,3,1,3,1,3,1}; 
void initTable(){ 
action[{0,'i'}]="s5";action[{0,'('}]="s4"; 
action[{1,'+'}]="s6";action[{1,'$'}]="acc"; 
action[{2,'+'}]="r2";action[{2,'*'}]="s7";action[{2,')'}]="r2";action[{2,'$'}]="r2"; 
action[{3,'+'}]="r4";action[{3,'*'}]="r4";action[{3,')'}]="r4";action[{3,'$'}]="r4"; 
action[{4,'i'}]="s5";action[{4,'('}]="s4"; 
action[{5,'+'}]="r6";action[{5,'*'}]="r6";action[{5,')'}]="r6";action[{5,'$'}]="r6"; 
action[{6,'i'}]="s5";action[{6,'('}]="s4"; 
action[{7,'i'}]="s5";action[{7,'('}]="s4"; 
action[{8,'+'}]="s6";action[{8,')'}]="s11"; 
action[{9,'+'}]="r1";action[{9,'*'}]="s7";action[{9,')'}]="r1";action[{9,'$'}]="r1"; 
action[{10,'+'}]="r3";action[{10,'*'}]="r3";action[{10,')'}]="r3";action[{10,'$'}]="r3"; 
action[{11,'+'}]="r5";action[{11,'*'}]="r5";action[{11,')'}]="r5";action[{11,'$'}]="r5"; 
go_to[{0,'E'}]=1;go_to[{0,'T'}]=2;go_to[{0,'F'}]=3; 
go_to[{4,'E'}]=8;go_to[{4,'T'}]=2;go_to[{4,'F'}]=3; 
go_to[{6,'T'}]=9;go_to[{6,'F'}]=3; 
go_to[{7,'F'}]=10; 
} 
int main(){ 
initTable(); 
string input; 
cout<<"Enter input string (use i for id, end with $):"<<endl; 
cin>>input; 
vector<int> stateStack; 
vector<char> symStack; 
stateStack.push_back(0); 
int i=0; 
cout<<"Stack\t\tInput\t\tAction"<<endl; 
while(true){ 
int s=stateStack.back(); 
char a=input[i]; 
for(char c:symStack)cout<<c; 
cout<<"\t\t"<<input.substr(i)<<"\t\t"; 
if(!action.count({s,a})){ 
cout<<"Reject"<<endl; 
break; 
} 
string act=action[{s,a}]; 
if(act=="acc"){ 
cout<<"Accept"<<endl; 
break; 
} 
else if(act[0]=='s'){ 
int ns=stoi(act.substr(1)); 
symStack.push_back(a); 
stateStack.push_back(ns); 
i++; 
cout<<"Shift "<<ns<<endl; 
} 
else{ 
int p=stoi(act.substr(1)); 
for(int k=0;k<rlen[p];k++){ 
stateStack.pop_back(); 
symStack.pop_back(); 
} 
char A=lhs[p]; 
symStack.push_back(A); 
int ns=go_to[{stateStack.back(),A}]; 
stateStack.push_back(ns); 
cout<<"Reduce by "<<A<<"->rule"<<p<<endl; 
} 
} 
return 0; 
} 
