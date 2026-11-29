# include "logger.h"
# include "util.h"
# include <iostream>
# include <fstream>
using namespace std;
// File persistence for savegame.txt and game_summary.txt using primitive variables
bool saveGameStateToFile(const char* filename,int playerFloor,int playerRoom,int energy,int time,int score,const char inventory[MAX_INVENTORY_CAPACITY],int inventoryCount,const bool objectives[NUM_OBJECTIVES],int emergencyTripsLeft,const char roomEntities[NUM_FLOORS][ROOMS_PER_FLOOR][MAX_ENTITIES_PER_ROOM],const int entityCounts[NUM_FLOORS][ROOMS_PER_FLOOR])
{
if(filename==nullptr)
return false;
ofstream file(filename);
if(file.is_open()==false)
return false;
file<<"PLAYER_FLOOR: "<<playerFloor<<endl;
file<<"PLAYER_ROOM: "<<playerRoom<<endl;
file<<"ENERGY: "<<energy<<endl;
file<<"TIME: "<<time<<endl;
file<<"SCORE: "<<score<<endl;
file<<"EMERGENCY_TRIPS: "<<emergencyTripsLeft<<endl;
file<<"INVENTORY: ";
for(int i=0;i<inventoryCount&&i<MAX_INVENTORY_CAPACITY;i++)
file<<inventory[i];
file<<endl;
file<<"OBJECTIVES: ";
for(int i=0;i<NUM_OBJECTIVES;i++)
{
if(objectives[i])
file<<"1";
else
file<<"0";
}
file<<endl;
for(int f=0;f<NUM_FLOORS;f++)
{
for(int r=0;r<ROOMS_PER_FLOOR;r++)
{
file<<"ROOM F"<<f+1<<"-R"<<r+1<<": ";
for(int e=0;e<entityCounts[f][r]&&e<MAX_ENTITIES_PER_ROOM;e++)
file<<roomEntities[f][r][e];
file<<endl;
}
}
file.close();
return true;
}
bool loadGameStateFromFile(const char* filename,int& playerFloor,int& playerRoom,int& energy,int& time,int& score,char inventory[MAX_INVENTORY_CAPACITY],int& inventoryCount,bool objectives[NUM_OBJECTIVES],int& emergencyTripsLeft,char roomEntities[NUM_FLOORS][ROOMS_PER_FLOOR][MAX_ENTITIES_PER_ROOM],int entityCounts[NUM_FLOORS][ROOMS_PER_FLOOR])
{
if(filename==nullptr)
return false;
ifstream file(filename);
if(file.is_open()==false)
return false;
int tf=0,tr=0,te=-1,tt=-1,ts=0,tp=0,tc=0;
char tinv[MAX_INVENTORY_CAPACITY];
bool tobj[NUM_OBJECTIVES];
char tent[NUM_FLOORS][ROOMS_PER_FLOOR][MAX_ENTITIES_PER_ROOM];
int tcnt[NUM_FLOORS][ROOMS_PER_FLOOR];
for(int i=0;i<MAX_INVENTORY_CAPACITY;i++)
tinv[i]=ENT_NONE;
for(int i=0;i<NUM_OBJECTIVES;i++)
tobj[i]=false;
for(int f=0;f<NUM_FLOORS;f++)
{
for(int r=0;r<ROOMS_PER_FLOOR;r++)
{
tcnt[f][r]=0;
for(int e=0;e<MAX_ENTITIES_PER_ROOM;e++)
tent[f][r][e]=ENT_NONE;
}
}
char line[MAX_LINE_LEN];
char key[MAX_LINE_LEN];
char value[MAX_LINE_LEN];
for(;file.getline(line,MAX_LINE_LEN);)
{
int col=-1;
for(int i=0;line[i]!='\0'&&col==-1;i++)
{
if(line[i]==':')
col=i;
}
if(col!=-1)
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
if(stringEquals(key,"PLAYER_FLOOR")&&num)
tf=n;
else if(stringEquals(key,"PLAYER_ROOM")&&num)
tr=n;
else if(stringEquals(key,"ENERGY")&&num)
te=n;
else if(stringEquals(key,"TIME")&&num)
tt=n;
else if(stringEquals(key,"SCORE")&&num)
ts=n;
else if(stringEquals(key,"EMERGENCY_TRIPS")&&num)
tp=n;
else if(stringEquals(key,"INVENTORY"))
{
for(int i=0;value[i]!='\0';i++)
{
if(value[i]!=' '&&tc<MAX_INVENTORY_CAPACITY)
{
tinv[tc]=value[i];
tc++;
}
}
}
else if(stringEquals(key,"OBJECTIVES"))
{
for(int i=0;value[i]!='\0'&&i<NUM_OBJECTIVES;i++)
{
if(value[i]=='1')
tobj[i]=true;
}
}
else if(key[0]=='R'&&key[1]=='O'&&key[2]=='O'&&key[3]=='M'&&key[4]==' '&&key[5]=='F'&&key[7]=='-'&&key[8]=='R')
{
int f=key[6]-'0';
int r=key[9]-'0';
if(f>=1&&f<=NUM_FLOORS&&r>=1&&r<=ROOMS_PER_FLOOR&&key[10]=='\0')
{
for(int i=0;value[i]!='\0';i++)
{
if(value[i]!=' '&&tcnt[f-1][r-1]<MAX_ENTITIES_PER_ROOM)
{
tent[f-1][r-1][tcnt[f-1][r-1]]=value[i];
tcnt[f-1][r-1]++;
}
}
}
}
}
}
file.close();
if(tf<1||tf>NUM_FLOORS||tr<1||tr>ROOMS_PER_FLOOR)
return false;
if(te<0||tt<0)
return false;
playerFloor=tf;
playerRoom=tr;
energy=clampInt(te,0,MAX_ENERGY);
time=clampInt(tt,0,MAX_TIME);
score=ts;
emergencyTripsLeft=clampInt(tp,0,3);
inventoryCount=tc;
for(int i=0;i<MAX_INVENTORY_CAPACITY;i++)
inventory[i]=tinv[i];
for(int i=0;i<NUM_OBJECTIVES;i++)
objectives[i]=tobj[i];
for(int f=0;f<NUM_FLOORS;f++)
{
for(int r=0;r<ROOMS_PER_FLOOR;r++)
{
entityCounts[f][r]=tcnt[f][r];
for(int e=0;e<MAX_ENTITIES_PER_ROOM;e++)
roomEntities[f][r][e]=tent[f][r][e];
}
}
return true;
}
void writeGameSummaryReport(const char* filename,int score,int remainingEnergy,int remainingTime,const bool objectives[NUM_OBJECTIVES],bool victory)
{
if(filename==nullptr)
return;
ofstream file(filename);
if(file.is_open()==false)
{
cout<<"Could not write the game summary file."<<endl;
return;
}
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
"Full mission victory"
};
int points[NUM_OBJECTIVES-1]=
{
SCORE_KEY_COLLECT,
SCORE_CLUE_FOUND,
SCORE_CLUE_FOUND,
SCORE_CLUE_FOUND,
SCORE_CABINET_UNLOCK,
SCORE_TRAIN_KEY,
0,
SCORE_INSTALL_FUSE,
SCORE_LIFT_PASS,
0,
SCORE_RESCUE_PASSENGER,
0,
SCORE_SECURE_CAT,
SCORE_PREPARE_TRAIN,
SCORE_MISSION_VICTORY
};
file<<"========================================"<<endl;
file<<"     THE LAST TRAIN - GAME SUMMARY"<<endl;
file<<"========================================"<<endl;
if(victory)
file<<"RESULT           : VICTORY"<<endl;
else
file<<"RESULT           : DEFEAT"<<endl;
file<<"FINAL SCORE      : "<<score<<" / 520"<<endl;
file<<"REMAINING ENERGY : "<<remainingEnergy<<" / "<<MAX_ENERGY<<endl;
file<<"REMAINING TIME   : "<<remainingTime<<" / "<<MAX_TIME<<endl;
file<<endl;
file<<"OBJECTIVES CHECKLIST"<<endl;
file<<"--------------------"<<endl;
int done=0;
int pts=0;
for(int i=0;i<NUM_OBJECTIVES-1;i++)
{
if(objectives[i])
{
file<<"[X] ";
done++;
pts=pts+points[i];
}
else
file<<"[ ] ";
file<<names[i];
if(points[i]>0)
file<<" (+"<<points[i]<<")";
file<<endl;
}
file<<endl;
file<<"SESSION AUDIT"<<endl;
file<<"-------------"<<endl;
file<<"Objectives completed : "<<done<<" of "<<NUM_OBJECTIVES-1<<endl;
file<<"Points from objectives : "<<pts<<endl;
file<<"Score recorded in game : "<<score<<endl;
if(pts==score)
file<<"Score check : OK"<<endl;
else
file<<"Score check : MISMATCH"<<endl;
if(victory&&objectives[OBJ_MISSION_WON])
file<<"End reason : Train boarded, full mission complete"<<endl;
else if(victory)
file<<"End reason : Train boarded, but not everyone was rescued"<<endl;
else if(remainingEnergy<=0)
file<<"End reason : Energy reached 0"<<endl;
else if(remainingTime<=0)
file<<"End reason : Time reached 0"<<endl;
else
file<<"End reason : Player quit before finishing"<<endl;
file.close();
}
