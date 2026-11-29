# include "viewer_iface.h"
# include "level.h"
# include "util.h"
# include <iostream>
# include <fstream>
using namespace std;
// Terminal UI and dashboard rendering using primitive parameters
const char* roomNames[NUM_FLOORS][ROOMS_PER_FLOOR]=
{
{"Entrance Lobby","Reception","Waiting Area","Utility Room"},
{"Lounge","Archive","Lab","Meeting Room"},
{"Stairwell Annex","Security Vestibule","Animal Room","Control Room"},
{"First Aid Station","Medical Room","Maintenance Corridor","Office"},
{"Security Room","Train Boarding Platform","Storage Room","Observation Deck"}
};
void renderDashboard(int playerFloor,int playerRoom,int energy,int time,int score,const char inventory[MAX_INVENTORY_CAPACITY],int inventoryCount,int emergencyTripsLeft)
{
printHeader("STATUS");
cout<<"Location : F"<<playerFloor<<"-R"<<playerRoom;
if(playerFloor>=1&&playerFloor<=NUM_FLOORS&&playerRoom>=1&&playerRoom<=ROOMS_PER_FLOOR)
cout<<" ("<<roomNames[playerFloor-1][playerRoom-1]<<")";
cout<<endl;
cout<<"Energy   : "<<energy<<" / "<<MAX_ENERGY<<endl;
cout<<"Time     : "<<time<<" / "<<MAX_TIME<<endl;
cout<<"Score    : "<<score<<" / 520"<<endl;
cout<<"Lift 2 emergency trips left : "<<emergencyTripsLeft<<endl;
cout<<"Inventory ("<<inventoryCount<<"/"<<MAX_INVENTORY_CAPACITY<<") : ";
if(inventoryCount<=0)
cout<<"empty";
for(int i=0;i<inventoryCount&&i<MAX_INVENTORY_CAPACITY;i++)
{
if(i>0)
cout<<", ";
cout<<getEntityName(inventory[i])<<" ("<<inventory[i]<<")";
}
cout<<endl;
}
void renderRoomDetails(int floor,int room,const char roomEntities[NUM_FLOORS][ROOMS_PER_FLOOR][MAX_ENTITIES_PER_ROOM],int entityCount)
{
if(floor<1||floor>NUM_FLOORS||room<1||room>ROOMS_PER_FLOOR)
{
cout<<"Invalid room."<<endl;
return;
}
cout<<endl;
cout<<"Room F"<<floor<<"-R"<<room<<" : "<<roomNames[floor-1][room-1]<<endl;
if(entityCount<=0)
{
cout<<"Nothing useful is here."<<endl;
return;
}
cout<<"You can see:"<<endl;
for(int i=0;i<entityCount&&i<MAX_ENTITIES_PER_ROOM;i++)
cout<<"  "<<roomEntities[floor-1][room-1][i]<<"  "<<getEntityName(roomEntities[floor-1][room-1][i])<<endl;
}
void renderAsciiBuilding(int playerFloor,int playerRoom,const char roomEntities[NUM_FLOORS][ROOMS_PER_FLOOR][MAX_ENTITIES_PER_ROOM],const int entityCounts[NUM_FLOORS][ROOMS_PER_FLOOR])
{
ifstream file("data/building.txt");
if(file.is_open()==false)
{
cout<<"Map file not found."<<endl;
return;
}
printHeader("BUILDING MAP");
char line[MAX_LINE_LEN];
bool done=false;
int ln=0;
int itemFloor=0;
int itemStart=0;
for(;done==false&&file.getline(line,MAX_LINE_LEN);)
{
int len=0;
for(;line[len]!='\0';)
len++;
if(len>0&&line[len-1]=='\r')
{
line[len-1]='\0';
len--;
}
if(len==0&&ln>0)
done=true;
else if(itemFloor>0)
{
for(int r=0;r<ROOMS_PER_FLOOR;r++)
{
int start=itemStart+12*r;
for(int k=1;k<=11;k++)
{
if(start+k<len)
line[start+k]=' ';
}
int count=entityCounts[itemFloor-1][r];
for(int i=0;i<count&&i<4;i++)
{
int pos=start+2+3*i;
if(pos<len)
line[pos]=roomEntities[itemFloor-1][r][i];
}
}
itemFloor=0;
cout<<line<<endl;
}
else
{
int p=0;
bool found=false;
for(int i=2;i+4<len&&found==false;i++)
{
if(line[i]=='F'&&line[i+1]>='1'&&line[i+1]<='5'&&line[i+2]=='-'&&line[i+3]=='R'&&line[i+4]=='1'&&line[i-2]=='|')
{
p=i;
found=true;
}
}
if(found)
{
itemFloor=line[p+1]-'0';
itemStart=p-2;
}
if(found&&line[p+1]-'0'==playerFloor&&playerRoom>=1&&playerRoom<=ROOMS_PER_FLOOR)
{
int pos=p-2+12*(playerRoom-1)+8;
if(pos+2<len)
{
line[pos]='[';
line[pos+1]='P';
line[pos+2]=']';
}
}
cout<<line<<endl;
}
ln++;
}
file.close();
cout<<"[P] = You are here"<<endl;
}
void renderObjectivesChecklist(const bool objectives[NUM_OBJECTIVES])
{
const char* names[NUM_OBJECTIVES-1]=
{
"Master Key collected",
"Clue Digit 4 found",
"Clue Digit 2 found",
"Clue Digit 7 found",
"Cabinet unlocked (code 427)",
"Train Key acquired",
"Fuse collected",
"Fuse installed at Control Panel",
"Lift Pass collected",
"Lift 2 working normally",
"Passenger rescued",
"Cat Carrier collected",
"Cat secured",
"Train prepared and boarded",
"Mission complete"
};
printHeader("OBJECTIVES");
for(int i=0;i<NUM_OBJECTIVES-1;i++)
{
if(objectives[i])
cout<<"[X] ";
else
cout<<"[ ] ";
cout<<names[i]<<endl;
}
}
