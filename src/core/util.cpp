# include "util.h"
# include <iostream>
using namespace std;

// Primitive helper utilities, clamping, and screen control

int clampInt(int val,int minVal,int maxVal)
{
int result=val;
if(result<minVal)
result=minVal;
if(result>maxVal)
result=maxVal;
return result;
}

void trimWhitespace(char* str)
{
if(str==nullptr)
return;
int len=0;
for(;str[len]!='\0';)
len++;
if(len==0)
return;
int start=0;
bool space=true;
for(;start<len&&space==true;)
{
if(str[start]==' '||str[start]=='\t'||str[start]=='\n'||str[start]=='\r')
start++;
else
space=false;
}
int end=len-1;
space=true;
for(;end>=start&&space==true;)
{
if(str[end]==' '||str[end]=='\t'||str[end]=='\n'||str[end]=='\r')
end--;
else
space=false;
}
int k=0;
for(int i=start;i<=end;i++)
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
int len=0;
for(;title[len]!='\0';)
len++;
cout<<endl;
for(int i=0;i<len+8;i++)
cout<<"=";
cout<<endl;
cout<<"=== "<<title<<" ==="<<endl;
for(int i=0;i<len+8;i++)
cout<<"=";
cout<<endl;
}

void clearScreen()
{
for(int i=0;i<30;i++)
cout<<endl;
}
