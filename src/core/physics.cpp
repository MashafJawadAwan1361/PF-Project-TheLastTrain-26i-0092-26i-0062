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
if(toR<small)
small=toR;
int big=fromR;
if(toR>big)
big=toR;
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
if((fromF==1&&fromR==1&&toF==2&&toR==1)||(fromF==2&&fromR==1&&toF==1&&toR==1))
{
outConnType='S';
return true;
}
if((fromF==2&&fromR==1&&toF==3&&toR==1)||(fromF==3&&fromR==1&&toF==2&&toR==1))
{
outConnType='S';
return true;
}
if((fromF==4&&fromR==1&&toF==5&&toR==1)||(fromF==5&&fromR==1&&toF==4&&toR==1))
{
outConnType='S';
return true;
}
bool fromLift1=false,toLift1=false;
if((fromF==1||fromF==2)&&(fromR==2||fromR==3))
fromLift1=true;
if((toF==1||toF==2)&&(toR==2||toR==3))
toLift1=true;
if(fromLift1&&toLift1&&fromF!=toF)
{
outConnType='1';
return true;
}
bool fromLift2=false,toLift2=false;
if((fromF==2||fromF==4||fromF==5)&&fromR==4)
fromLift2=true;
if((toF==2||toF==4||toF==5)&&toR==4)
toLift2=true;
if(fromLift2&&toLift2&&fromF!=toF)
{
outConnType='2';
return true;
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
if(hasItem(inventory,inventoryCount,ENT_MASTER_KEY))
return true;
return false;
}
if(connType=='2')
{
if(lift2Operational)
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
int place=0;
bool found=false;
for(int i=0;i<inventoryCount&&i<MAX_INVENTORY_CAPACITY&&found==false;i++)
{
if(inventory[i]==itemSymbol)
{
place=i;
found=true;
}
}
if(found==false)
return false;
for(int i=place;i<inventoryCount-1;i++)
inventory[i]=inventory[i+1];
inventoryCount--;
inventory[inventoryCount]=ENT_NONE;
return true;
}
