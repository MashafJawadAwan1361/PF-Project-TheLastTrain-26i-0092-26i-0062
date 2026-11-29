# include "level.h"
# include "util.h"
# include <fstream>
using namespace std;
// Modular implementation using primitive arrays for map parsing and verification
bool loadBuildingMap(const char* filename,char horizontalConn[NUM_FLOORS][ROOMS_PER_FLOOR-1],char roomEntities[NUM_FLOORS][ROOMS_PER_FLOOR][MAX_ENTITIES_PER_ROOM],int entityCounts[NUM_FLOORS][ROOMS_PER_FLOOR])
{
for(int f=0;f<NUM_FLOORS;f++)
{
for(int c=0;c<ROOMS_PER_FLOOR-1;c++)
horizontalConn[f][c]=CONN_NONE;
for(int r=0;r<ROOMS_PER_FLOOR;r++)
{
entityCounts[f][r]=0;
for(int e=0;e<MAX_ENTITIES_PER_ROOM;e++)
roomEntities[f][r][e]=ENT_NONE;
}
}
if(filename==nullptr)
return false;
ifstream file(filename);
if(file.is_open()==false)
return false;
char line[MAX_LINE_LEN];
bool found[NUM_FLOORS];
for(int f=0;f<NUM_FLOORS;f++)
found[f]=false;
int floor=0;
int start=0;
bool items=false;
for(;file.getline(line,MAX_LINE_LEN);)
{
int len=0;
for(;line[len]!='\0';)
len++;
if(len>0&&line[len-1]=='\r')
{
line[len-1]='\0';
len--;
}
if(items)
{
for(int r=0;r<ROOMS_PER_FLOOR;r++)
{
for(int c=start+12*r+1;c<start+12*r+12&&c<len;c++)
{
char ch=line[c];
if(ch!=' '&&ch!='|')
{
if(entityCounts[floor-1][r]<MAX_ENTITIES_PER_ROOM)
{
roomEntities[floor-1][r][entityCounts[floor-1][r]]=ch;
entityCounts[floor-1][r]++;
}
if(ch==ENT_ENERGY_PACK&&entityCounts[floor-1][r]<MAX_ENTITIES_PER_ROOM)
{
roomEntities[floor-1][r][entityCounts[floor-1][r]]=ch;
entityCounts[floor-1][r]++;
}
}
}
}
items=false;
}
else
{
int p=0;
bool match=false;
for(int i=2;i+4<len&&match==false;i++)
{
if(line[i]=='F'&&line[i+1]>='1'&&line[i+1]<='5'&&line[i+2]=='-'&&line[i+3]=='R'&&line[i+4]=='1'&&line[i-2]=='|')
{
p=i;
match=true;
}
}
if(match)
{
floor=line[p+1]-'0';
start=p-2;
found[floor-1]=true;
for(int k=1;k<ROOMS_PER_FLOOR;k++)
{
int pos=start+12*k;
char ch=CONN_NONE;
if(pos<len)
ch=line[pos];
if(ch==CONN_DOOR||ch==CONN_WINDOW||ch==CONN_LOCKED_DOOR||ch==CONN_SOLID_WALL)
horizontalConn[floor-1][k-1]=ch;
}
items=true;
}
}
}
file.close();
for(int f=0;f<NUM_FLOORS;f++)
{
if(found[f]==false)
return false;
}
return true;
}
bool loadInitialState(const char* filename,int& playerFloor,int& playerRoom,int& energy,int& time,int& score,char inventory[MAX_INVENTORY_CAPACITY],int& inventoryCount,bool objectives[NUM_OBJECTIVES],int& emergencyTripsLeft)
{
playerFloor=0;
playerRoom=0;
energy=INITIAL_ENERGY;
time=INITIAL_TIME;
score=INITIAL_SCORE;
inventoryCount=0;
for(int i=0;i<MAX_INVENTORY_CAPACITY;i++)
inventory[i]=ENT_NONE;
for(int i=0;i<NUM_OBJECTIVES;i++)
objectives[i]=false;
emergencyTripsLeft=0;
if(filename==nullptr)
return false;
ifstream file(filename);
if(file.is_open()==false)
return false;
char line[MAX_LINE_LEN];
char key[MAX_LINE_LEN];
char value[MAX_LINE_LEN];
for(;file.getline(line,MAX_LINE_LEN);)
{
int col=0;
bool found=false;
for(int i=0;line[i]!='\0'&&found==false;i++)
{
if(line[i]==':')
{
col=i;
found=true;
}
}
if(found)
{
for(int i=0;i<col;i++)
key[i]=line[i];
key[col]='\0';
int k=0;
for(int i=col+1;line[i]!='\0';i++)
{
value[k]=line[i];
k++;
}
value[k]='\0';
trimWhitespace(key);
trimWhitespace(value);
bool yes=stringEquals(value,"YES");
int n=0;
bool num=true;
if(value[0]=='\0')
num=false;
for(int i=0;value[i]!='\0'&&num;i++)
{
if(value[i]>='0'&&value[i]<='9')
n=n*10+(value[i]-'0');
else
num=false;
if(n>100000)
num=false;
}
if(stringEquals(key,"INITIAL_ENERGY")&&num)
energy=clampInt(n,0,MAX_ENERGY);
else if(stringEquals(key,"INITIAL_TIME")&&num)
time=clampInt(n,0,MAX_TIME);
else if(stringEquals(key,"INITIAL_SCORE")&&num)
score=n;
else if(stringEquals(key,"START_ROOM"))
{
if(value[0]=='F'&&value[2]=='-'&&value[3]=='R'&&value[1]>='1'&&value[1]<='5'&&value[4]>='1'&&value[4]<='4'&&value[5]=='\0')
{
playerFloor=value[1]-'0';
playerRoom=value[4]-'0';
}
else
{
playerFloor=0;
playerRoom=0;
}
}
else if(stringEquals(key,"INITIAL_INVENTORY"))
{
if(stringEquals(value,"NONE")==false)
{
for(int i=0;value[i]!='\0';i++)
{
if(value[i]!=' '&&value[i]!=','&&inventoryCount<MAX_INVENTORY_CAPACITY)
{
inventory[inventoryCount]=value[i];
inventoryCount++;
}
}
}
}
else if(stringEquals(key,"PASSENGER_RESCUED"))
objectives[OBJ_PASSENGER_RESCUED]=yes;
else if(stringEquals(key,"CAT_RESCUED"))
objectives[OBJ_CAT_SECURED]=yes;
else if(stringEquals(key,"CLUES_COLLECTED"))
{
for(int i=0;value[i]!='\0';i++)
{
if(value[i]=='4')
objectives[OBJ_CLUE_4]=true;
if(value[i]=='2')
objectives[OBJ_CLUE_2]=true;
if(value[i]=='7')
objectives[OBJ_CLUE_7]=true;
}
}
else if(stringEquals(key,"CABINET_UNLOCKED"))
objectives[OBJ_CABINET_UNLOCKED]=yes;
else if(stringEquals(key,"TRAIN_KEY_COLLECTED"))
objectives[OBJ_TRAIN_KEY]=yes;
else if(stringEquals(key,"FUSE_INSTALLED"))
objectives[OBJ_FUSE_INSTALLED]=yes;
else if(stringEquals(key,"LIFT_PASS_COLLECTED"))
objectives[OBJ_LIFT_PASS]=yes;
else if(stringEquals(key,"TRAIN_PREPARED"))
objectives[OBJ_TRAIN_PREPARED]=yes;
}
}
file.close();
return true;
}
bool validateStartingRoom(int startFloor,int startRoom,const char[NUM_FLOORS][ROOMS_PER_FLOOR-1])
{
if(startFloor<1||startFloor>NUM_FLOORS)
return false;
if(startRoom<1||startRoom>ROOMS_PER_FLOOR)
return false;
return true;
}
const char* getEntityName(char entitySymbol)
{
if(entitySymbol==ENT_MASTER_KEY)
return "Master Key";
else if(entitySymbol==ENT_ENERGY_PACK)
return "Energy Pack";
else if(entitySymbol==ENT_EMERGENCY_TOOLKIT)
return "Emergency Toolkit";
else if(entitySymbol==ENT_CLUE_4)
return "Clue Digit 4";
else if(entitySymbol==ENT_FUSE)
return "Fuse";
else if(entitySymbol==ENT_CAT)
return "Cat";
else if(entitySymbol==ENT_CONTROL_PANEL)
return "Control Panel";
else if(entitySymbol==ENT_LIFT_PASS)
return "Lift Pass";
else if(entitySymbol==ENT_PASSENGER)
return "Injured Passenger";
else if(entitySymbol==ENT_MEDICAL_KIT)
return "Medical Kit";
else if(entitySymbol==ENT_EMERGENCY_CARD)
return "Emergency Access Card";
else if(entitySymbol==ENT_CLUE_2)
return "Clue Digit 2";
else if(entitySymbol==ENT_CLUE_7)
return "Clue Digit 7";
else if(entitySymbol==ENT_CABINET_TRAIN_KEY)
return "Cabinet / Train Key";
else if(entitySymbol==ENT_CAT_CARRIER)
return "Cat Carrier";
else if(entitySymbol==ENT_OBSERVATION_TOKEN)
return "Observation Token";
return "Unknown";
}
