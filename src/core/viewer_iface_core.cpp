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
cout<<"Energy   : "<<energy<<" / "<<MAX_ENERGY<<"  [";
for(int i=1;i<=10;i++)
{
if(energy>=i*10)
cout<<"#";
else
cout<<".";
}
cout<<"]"<<endl;
cout<<"Time     : "<<time<<" / "<<MAX_TIME<<"  [";
for(int i=1;i<=10;i++)
{
if(time>=i*10)
cout<<"#";
else
cout<<".";
}
cout<<"]"<<endl;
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
void renderAsciiBuilding(int playerFloor,int playerRoom)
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
else
{
int p=-1;
for(int i=2;i+4<len&&p==-1;i++)
{
if(line[i]=='F'&&line[i+1]>='1'&&line[i+1]<='5'&&line[i+2]=='-'&&line[i+3]=='R'&&line[i+4]=='1'&&line[i-2]=='|')
p=i;
}
if(p!=-1&&line[p+1]-'0'==playerFloor&&playerRoom>=1&&playerRoom<=ROOMS_PER_FLOOR)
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
