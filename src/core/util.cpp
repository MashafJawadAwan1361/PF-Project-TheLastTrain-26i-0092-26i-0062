# include "util.h"
# include <iostream>
using namespace std;
// Primitive helper utilities, clamping, and screen control
int clampInt(int val,int minVal,int maxVal)
{
int r=val;
if(r<minVal)
r=minVal;
if(r>maxVal)
r=maxVal;
return r;
}
void trimWhitespace(char* str)
{
int len=0,s=0,e=0,k=0;
bool space=true;
if(str==nullptr)
return;
for(;str[len]!='\0';)
len++;
if(len==0)
return;
for(;s<len&&space;)
{
if(str[s]==' '||str[s]=='\t'||str[s]=='\n'||str[s]=='\r')
s++;
else
space=false;
}
e=len-1;
space=true;
for(;e>=s&&space;)
{
if(str[e]==' '||str[e]=='\t'||str[e]=='\n'||str[e]=='\r')
e--;
else
space=false;
}
for(int i=s;i<=e;i++)
{
str[k]=str[i];
k++;
}
str[k]='\0';
}
bool stringEquals(const char* a,const char* b)
{
if(a==nullptr||b==nullptr)
return false;
int i=0;
for(;a[i]!='\0'&&b[i]!='\0';)
{
if(a[i]!=b[i])
return false;
i++;
}
if(a[i]=='\0'&&b[i]=='\0')
return true;
return false;
}
void printHeader(const char* title)
{
if(title==nullptr)
return;
cout<<title<<endl;
}
void clearScreen()
{
for(int i=0;i<30;i++)
cout<<endl;
}
