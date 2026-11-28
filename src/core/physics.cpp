# include "physics.h"
# include "util.h"
using namespace std;

// Movement validation and resource adjustments without structures

bool isDirectlyConnected(int fromF,int fromR,int toF,int toR,const char horizontalConn[NUM_FLOORS][ROOMS_PER_FLOOR-1],char& outConnType)
{
outConnType=CONN_NONE;
if(fromF<1||fromF>NUM_FLOORS||toF<1||toF>NUM_FLOORS)
return false;
if(fromR<1||fromR>ROOMS_PER_FLOOR||toR<1||toR>ROOMS_PER_FLOOR)
return false;
if(fromF==toF&&fromR==toR)
return false;
if(fromF==toF)
{
int small=fromR;
int big=toR;
if(toR<fromR)
{
small=toR;
big=fromR;
}
if(big-small!=1)
return false;
char c=horizontalConn[fromF-1][small-1];
if(c==CONN_DOOR||c==CONN_WINDOW||c==CONN_LOCKED_DOOR)
{
outConnType=c;
return true;
}
if(c==CONN_SOLID_WALL)
outConnType=CONN_SOLID_WALL;
return false;
}
int lowF=fromF,lowR=fromR,highF=toF,highR=toR;
if(toF<fromF)
{
lowF=toF;
lowR=toR;
highF=fromF;
highR=fromR;
}
if(lowF==1&&lowR==1&&highF==2&&highR==1)
{
outConnType='S';
return true;
}
if(lowF==2&&lowR==1&&highF==3&&highR==1)
{
outConnType='S';
return true;
}
if(lowF==4&&lowR==1&&highF==5&&highR==1)
{
outConnType='S';
return true;
}
if(lowF==1&&highF==2)
{
if((lowR==2||lowR==3)&&(highR==2||highR==3))
{
outConnType='1';
return true;
}
}
if(lowR==4&&highR==4)
{
bool lowOk=false,highOk=false;
if(lowF==2||lowF==4||lowF==5)
lowOk=true;
if(highF==2||highF==4||highF==5)
highOk=true;
if(lowOk==true&&highOk==true)
{
outConnType='2';
return true;
}
}
return false;
}

bool canTraverse(int targetFloor,int targetRoom,char connType,const char inventory[MAX_INVENTORY_CAPACITY],int inventoryCount,int emergencyTripsLeft,bool lift2Operational)
{
if(targetFloor<1||targetFloor>NUM_FLOORS)
return false;
if(targetRoom<1||targetRoom>ROOMS_PER_FLOOR)
return false;
if(connType==CONN_DOOR||connType==CONN_WINDOW)
return true;
if(connType=='S'||connType=='1')
return true;
if(connType==CONN_LOCKED_DOOR)
{
if(hasItem(inventory,inventoryCount,ENT_MASTER_KEY)==true)
return true;
return false;
}
if(connType=='2')
{
if(lift2Operational==true)
return true;
if(emergencyTripsLeft>0)
return true;
return false;
}
return false;
}

void applyResourceDelta(int& energy,int& time,int deltaEnergy,int deltaTime)
{
energy=energy+deltaEnergy;
time=time+deltaTime;
energy=clampInt(energy,0,MAX_ENERGY);
time=clampInt(time,0,MAX_TIME);
}

void applyScoreDelta(int& score,int deltaScore)
{
score=score+deltaScore;
}

bool hasItem(const char inventory[MAX_INVENTORY_CAPACITY],int inventoryCount,char itemSymbol)
{
for(int i=0;i<inventoryCount&&i<MAX_INVENTORY_CAPACITY;i++)
{
if(inventory[i]==itemSymbol)
return true;
}
return false;
}

bool addItem(char inventory[MAX_INVENTORY_CAPACITY],int& inventoryCount,char itemSymbol)
{
if(itemSymbol==ENT_NONE)
return false;
if(inventoryCount<0)
inventoryCount=0;
if(inventoryCount>=MAX_INVENTORY_CAPACITY)
return false;
inventory[inventoryCount]=itemSymbol;
inventoryCount++;
return true;
}

bool removeItem(char inventory[MAX_INVENTORY_CAPACITY],int& inventoryCount,char itemSymbol)
{
int place=-1;
for(int i=0;i<inventoryCount&&i<MAX_INVENTORY_CAPACITY&&place==-1;i++)
{
if(inventory[i]==itemSymbol)
place=i;
}
if(place==-1)
return false;
for(int i=place;i<inventoryCount-1;i++)
inventory[i]=inventory[i+1];
inventoryCount--;
inventory[inventoryCount]=ENT_NONE;
return true;
}
