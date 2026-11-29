# include "simulator.h"
# include "physics.h"
# include "switches.h"
# include "logger.h"
# include "viewer_iface.h"
# include "util.h"
# include "level.h"
# include <iostream>
# include <iomanip>
using namespace std;
// Modular simulation loop using primitive variables
void runSimulation(int& playerFloor,int& playerRoom,int& energy,int& time,int& score,char inventory[MAX_INVENTORY_CAPACITY],int& inventoryCount,bool objectives[NUM_OBJECTIVES],int& emergencyTripsLeft,char horizontalConn[NUM_FLOORS][ROOMS_PER_FLOOR-1],char roomEntities[NUM_FLOORS][ROOMS_PER_FLOOR][MAX_ENTITIES_PER_ROOM],int entityCounts[NUM_FLOORS][ROOMS_PER_FLOOR])
{
const char* saveFile="out/savegame.txt";
const char* summaryFile="out/game_summary.txt";
int choice=0;
bool running=true;
bool quit=false;
bool victory=false;
printHeader("THE LAST TRAIN");
cout<<"1. New game"<<endl;
cout<<"2. Load saved game"<<endl;
cout<<"Choose: ";
cin>>choice;
if(cin.eof())
{
cout<<endl<<"No input. Goodbye."<<endl;
return;
}
if(cin.fail())
{
cin.clear();
cin.ignore(1000,'\n');
choice=1;
}
if(choice==2)
{
if(loadGameStateFromFile(saveFile,playerFloor,playerRoom,energy,time,score,inventory,inventoryCount,objectives,emergencyTripsLeft,roomEntities,entityCounts))
cout<<"Saved game loaded."<<endl;
else
{
cout<<"No valid saved game found. Starting a new game."<<endl;
choice=1;
}
}
if(choice!=2)
{
bool valid=validateStartingRoom(playerFloor,playerRoom,horizontalConn);
for(;valid==false;)
{
cout<<"Choose your starting room."<<endl;
cout<<"Enter floor (1-5): ";
cin>>playerFloor;
if(cin.eof())
{
cout<<endl<<"No input. Goodbye."<<endl;
return;
}
if(cin.fail())
{
cin.clear();
cin.ignore(1000,'\n');
playerFloor=0;
}
cout<<"Enter room (1-4): ";
cin>>playerRoom;
if(cin.eof())
{
cout<<endl<<"No input. Goodbye."<<endl;
return;
}
if(cin.fail())
{
cin.clear();
cin.ignore(1000,'\n');
playerRoom=0;
}
valid=validateStartingRoom(playerFloor,playerRoom,horizontalConn);
if(valid==false)
cout<<"That room does not exist. Try again."<<endl;
}
cout<<"You start in F"<<playerFloor<<"-R"<<playerRoom<<"."<<endl;
}
if(running)
renderAsciiBuilding(playerFloor,playerRoom,roomEntities,entityCounts);
for(;running;)
{
bool acted=false;
renderDashboard(playerFloor,playerRoom,energy,time,score,inventory,inventoryCount,emergencyTripsLeft);
cout<<endl;
cout<<"1. Move to another room"<<endl;
cout<<"2. Inspect this room"<<endl;
cout<<"3. Collect an item"<<endl;
cout<<"4. Use an item"<<endl;
cout<<"5. Unlock the cabinet (enter code)"<<endl;
cout<<"6. Board the train"<<endl;
cout<<"7. Show building map"<<endl;
cout<<"8. Show objectives"<<endl;
cout<<"9. Save game"<<endl;
cout<<"10. Load saved game"<<endl;
cout<<"11. Help"<<endl;
cout<<"0. Quit"<<endl;
cout<<"Choose an option: ";
cin>>choice;
if(cin.eof())
{
cout<<endl<<"Input ended."<<endl;
choice=-2;
quit=true;
running=false;
}
else if(cin.fail())
{
cin.clear();
cin.ignore(1000,'\n');
choice=-1;
}
cout<<endl;
if(choice==1)
{
cout<<"Rooms you can reach from F"<<playerFloor<<"-R"<<playerRoom<<":"<<endl;
for(int f=1;f<=NUM_FLOORS;f++)
{
for(int r=1;r<=ROOMS_PER_FLOOR;r++)
{
char type=CONN_NONE;
if(isDirectlyConnected(playerFloor,playerRoom,f,r,horizontalConn,type))
{
cout<<"  F"<<f<<"-R"<<r<<" by ";
if(type==CONN_DOOR)
cout<<"door";
else if(type==CONN_WINDOW)
cout<<"window";
else if(type==CONN_LOCKED_DOOR)
cout<<"locked door";
else if(type=='S')
cout<<"stairs";
else if(type=='1')
cout<<"Lift 1";
else
cout<<"Lift 2";
cout<<endl;
}
}
}
int targetFloor=0,targetRoom=0;
bool ok=true;
cout<<"Enter target floor (1-5): ";
cin>>targetFloor;
if(cin.eof())
{
quit=true;
running=false;
ok=false;
}
else if(cin.fail())
{
cin.clear();
cin.ignore(1000,'\n');
ok=false;
}
if(ok)
{
cout<<"Enter target room (1-4): ";
cin>>targetRoom;
if(cin.eof())
{
quit=true;
running=false;
ok=false;
}
else if(cin.fail())
{
cin.clear();
cin.ignore(1000,'\n');
ok=false;
}
}
if(ok)
acted=handleMoveCommand(targetFloor,targetRoom,playerFloor,playerRoom,energy,time,horizontalConn,inventory,inventoryCount,emergencyTripsLeft,objectives[OBJ_LIFT2_ACTIVE]);
else if(running)
cout<<"Invalid input. Please enter numbers."<<endl;
}
else if(choice==2)
{
acted=handleInspectCommand(playerFloor,playerRoom,energy,time,roomEntities,entityCounts[playerFloor-1][playerRoom-1],objectives,score);
}
else if(choice==3)
{
renderRoomDetails(playerFloor,playerRoom,roomEntities,entityCounts[playerFloor-1][playerRoom-1]);
char item=ENT_NONE;
cout<<"Enter the symbol of the item to collect: ";
cin>>item;
if(cin.eof())
{
quit=true;
running=false;
}
else
{
bool got=handleCollectCommand(item,playerFloor,playerRoom,energy,time,score,roomEntities,entityCounts[playerFloor-1][playerRoom-1],inventory,inventoryCount,objectives);
acted=got;
if(got&&item==ENT_EMERGENCY_CARD)
{
emergencyTripsLeft=3;
cout<<"You now have 3 emergency trips on Lift 2."<<endl;
}
}
}
else if(choice==4)
{
char item=ENT_NONE;
cout<<"Enter the symbol of the item to use: ";
cin>>item;
if(cin.eof())
{
quit=true;
running=false;
}
else
{
bool used=handleUseCommand(item,playerFloor,playerRoom,energy,time,score,inventory,inventoryCount,objectives);
acted=used;
char gone=ENT_NONE;
if(used&&item==ENT_MEDICAL_KIT)
gone=ENT_PASSENGER;
if(used&&item==ENT_CAT_CARRIER)
gone=ENT_CAT;
if(gone!=ENT_NONE)
{
int f=playerFloor-1;
int r=playerRoom-1;
int place=0;
bool found=false;
for(int i=0;i<entityCounts[f][r]&&found==false;i++)
{
if(roomEntities[f][r][i]==gone)
{
place=i;
found=true;
}
}
if(found)
{
for(int i=place;i<entityCounts[f][r]-1;i++)
roomEntities[f][r][i]=roomEntities[f][r][i+1];
entityCounts[f][r]--;
roomEntities[f][r][entityCounts[f][r]]=ENT_NONE;
}
}
}
}
else if(choice==5)
{
char code[MAX_NAME_LEN];
cout<<"Enter the cabinet code: ";
cin>>setw(MAX_NAME_LEN)>>code;
if(cin.eof())
{
quit=true;
running=false;
}
else
{
trimWhitespace(code);
if(handleUnlockCabinetCommand(code,playerFloor,playerRoom,objectives,score,roomEntities,entityCounts[playerFloor-1][playerRoom-1]))
{
applyResourceDelta(energy,time,COST_ITEM_USE_ENERGY,COST_ITEM_USE_TIME);
addItem(inventory,inventoryCount,ENT_CABINET_TRAIN_KEY);
acted=true;
}
}
}
else if(choice==6)
{
if(playerFloor!=5||playerRoom!=2)
cout<<"The train is at F5-R2 (Train Boarding Platform)."<<endl;
else if(objectives[OBJ_TRAIN_KEY]==false)
cout<<"You need the Train Key. Unlock the cabinet in F5-R1 first."<<endl;
else
{
objectives[OBJ_TRAIN_PREPARED]=true;
acted=true;
applyScoreDelta(score,SCORE_PREPARE_TRAIN);
cout<<"You start the engine and board the last train! (+"<<SCORE_PREPARE_TRAIN<<")"<<endl;
if(objectives[OBJ_PASSENGER_RESCUED]&&objectives[OBJ_CAT_SECURED])
{
objectives[OBJ_MISSION_WON]=true;
applyScoreDelta(score,SCORE_MISSION_VICTORY);
cout<<"The passenger and the cat are safe with you. FULL MISSION VICTORY! (+"<<SCORE_MISSION_VICTORY<<")"<<endl;
}
else
cout<<"You escaped, but not everyone was rescued. No victory bonus."<<endl;
}
}
else if(choice==7)
{
renderAsciiBuilding(playerFloor,playerRoom,roomEntities,entityCounts);
}
else if(choice==8)
{
renderObjectivesChecklist(objectives);
}
else if(choice==9)
{
if(saveGameStateToFile(saveFile,playerFloor,playerRoom,energy,time,score,inventory,inventoryCount,objectives,emergencyTripsLeft,roomEntities,entityCounts))
cout<<"Game saved to "<<saveFile<<endl;
else
cout<<"Could not save the game. Make sure the out folder exists."<<endl;
}
else if(choice==10)
{
if(loadGameStateFromFile(saveFile,playerFloor,playerRoom,energy,time,score,inventory,inventoryCount,objectives,emergencyTripsLeft,roomEntities,entityCounts))
{
cout<<"Saved game loaded."<<endl;
acted=true;
}
else
cout<<"No valid saved game found."<<endl;
}
else if(choice==11)
{
printHeader("HELP");
cout<<"Rescue the injured passenger (F4-R1) with the Medical Kit."<<endl;
cout<<"Secure the cat (F3-R3) with the Cat Carrier."<<endl;
cout<<"Inspect rooms to find the three clue digits."<<endl;
cout<<"Unlock the cabinet in F5-R1 with the code to get the Train Key."<<endl;
cout<<"Install the Fuse at the Control Panel (F3-R4) and carry the Lift Pass to repair Lift 2."<<endl;
cout<<"Board the train at F5-R2 before Energy or Time runs out."<<endl;
cout<<"Costs: door/stairs -2E -1T, window -3E -2T, lift -4E -3T, inspect/pickup/use -1E -1T."<<endl;
}
else if(choice==0)
{
quit=true;
running=false;
}
else if(choice!=-2)
{
cout<<"Invalid option. Choose a number from the menu."<<endl;
}
if(acted)
renderAsciiBuilding(playerFloor,playerRoom,roomEntities,entityCounts);
if(running&&checkEndConditions(energy,time,objectives))
{
running=false;
if(objectives[OBJ_TRAIN_PREPARED])
victory=true;
else
{
objectives[OBJ_MISSION_FAILED]=true;
if(energy<=0)
cout<<"Your Energy has run out. The mission has failed."<<endl;
else
cout<<"Time has run out. The last train left without you. The mission has failed."<<endl;
}
}
}
if(quit)
{
if(saveGameStateToFile(saveFile,playerFloor,playerRoom,energy,time,score,inventory,inventoryCount,objectives,emergencyTripsLeft,roomEntities,entityCounts))
cout<<"Your progress was saved to "<<saveFile<<". Choose Load next time to continue."<<endl;
}
renderObjectivesChecklist(objectives);
cout<<"Final score: "<<score<<" / 520"<<endl;
writeGameSummaryReport(summaryFile,score,energy,time,objectives,victory);
cout<<"Summary written to "<<summaryFile<<endl;
}
bool handleMoveCommand(int targetFloor,int targetRoom,int& currentFloor,int& currentRoom,int& energy,int& time,const char horizontalConn[NUM_FLOORS][ROOMS_PER_FLOOR-1],const char inventory[MAX_INVENTORY_CAPACITY],int inventoryCount,int& emergencyTripsLeft,bool lift2Operational)
{
char type=CONN_NONE;
if(targetFloor<1||targetFloor>NUM_FLOORS||targetRoom<1||targetRoom>ROOMS_PER_FLOOR)
{
cout<<"That room does not exist."<<endl;
return false;
}
if(targetFloor==currentFloor&&targetRoom==currentRoom)
{
cout<<"You are already in this room."<<endl;
return false;
}
if(isDirectlyConnected(currentFloor,currentRoom,targetFloor,targetRoom,horizontalConn,type)==false)
{
if(type==CONN_SOLID_WALL)
cout<<"A solid wall blocks the way. There is no passage here."<<endl;
else
cout<<"There is no direct way from F"<<currentFloor<<"-R"<<currentRoom<<" to F"<<targetFloor<<"-R"<<targetRoom<<"."<<endl;
return false;
}
if(canTraverse(targetFloor,targetRoom,type,inventory,inventoryCount,emergencyTripsLeft,lift2Operational)==false)
{
if(type==CONN_LOCKED_DOOR)
cout<<"The door is locked. You need the Master Key."<<endl;
else if(type=='2')
cout<<"Lift 2 is not working. Install the Fuse and carry the Lift Pass, or use the Emergency Access Card."<<endl;
else
cout<<"You cannot go that way."<<endl;
return false;
}
if(type==CONN_DOOR||type=='S')
applyResourceDelta(energy,time,COST_MOVE_ORDINARY_ENERGY,COST_MOVE_ORDINARY_TIME);
else if(type==CONN_LOCKED_DOOR)
{
applyResourceDelta(energy,time,COST_MOVE_ORDINARY_ENERGY,COST_MOVE_ORDINARY_TIME);
cout<<"You open the locked door with the Master Key."<<endl;
}
else if(type==CONN_WINDOW)
{
applyResourceDelta(energy,time,COST_MOVE_WINDOW_ENERGY,COST_MOVE_WINDOW_TIME);
cout<<"You climb through the window."<<endl;
}
else if(type=='1')
{
applyResourceDelta(energy,time,COST_MOVE_LIFT_ENERGY,COST_MOVE_LIFT_TIME);
cout<<"You ride Lift 1."<<endl;
}
else
{
applyResourceDelta(energy,time,COST_MOVE_LIFT_ENERGY,COST_MOVE_LIFT_TIME);
cout<<"You ride Lift 2."<<endl;
if(lift2Operational==false)
{
emergencyTripsLeft--;
cout<<"Emergency trip used. Trips left: "<<emergencyTripsLeft<<endl;
}
}
currentFloor=targetFloor;
currentRoom=targetRoom;
cout<<"You are now in F"<<currentFloor<<"-R"<<currentRoom<<"."<<endl;
return true;
}
bool handleInspectCommand(int currentFloor,int currentRoom,int& energy,int& time,const char roomEntities[NUM_FLOORS][ROOMS_PER_FLOOR][MAX_ENTITIES_PER_ROOM],int entityCount,bool objectives[NUM_OBJECTIVES],int& score)
{
if(currentFloor<1||currentFloor>NUM_FLOORS||currentRoom<1||currentRoom>ROOMS_PER_FLOOR)
return false;
applyResourceDelta(energy,time,COST_INSPECT_ENERGY,COST_INSPECT_TIME);
renderRoomDetails(currentFloor,currentRoom,roomEntities,entityCount);
for(int i=0;i<entityCount&&i<MAX_ENTITIES_PER_ROOM;i++)
{
char ch=roomEntities[currentFloor-1][currentRoom-1][i];
if(ch==ENT_CLUE_4&&objectives[OBJ_CLUE_4]==false)
{
objectives[OBJ_CLUE_4]=true;
applyScoreDelta(score,SCORE_CLUE_FOUND);
cout<<"You discovered Clue Digit 4! (+"<<SCORE_CLUE_FOUND<<")"<<endl;
}
else if(ch==ENT_CLUE_2&&objectives[OBJ_CLUE_2]==false)
{
objectives[OBJ_CLUE_2]=true;
applyScoreDelta(score,SCORE_CLUE_FOUND);
cout<<"You discovered Clue Digit 2! (+"<<SCORE_CLUE_FOUND<<")"<<endl;
}
else if(ch==ENT_CLUE_7&&objectives[OBJ_CLUE_7]==false)
{
objectives[OBJ_CLUE_7]=true;
applyScoreDelta(score,SCORE_CLUE_FOUND);
cout<<"You discovered Clue Digit 7! (+"<<SCORE_CLUE_FOUND<<")"<<endl;
}
}
return true;
}
bool handleCollectCommand(char itemSymbol,int currentFloor,int currentRoom,int& energy,int& time,int& score,char roomEntities[NUM_FLOORS][ROOMS_PER_FLOOR][MAX_ENTITIES_PER_ROOM],int& entityCount,char inventory[MAX_INVENTORY_CAPACITY],int& inventoryCount,bool objectives[NUM_OBJECTIVES])
{
if(currentFloor<1||currentFloor>NUM_FLOORS||currentRoom<1||currentRoom>ROOMS_PER_FLOOR)
return false;
int f=currentFloor-1;
int r=currentRoom-1;
int place=0;
bool found=false;
for(int i=0;i<entityCount&&i<MAX_ENTITIES_PER_ROOM&&found==false;i++)
{
if(roomEntities[f][r][i]==itemSymbol)
{
place=i;
found=true;
}
}
if(found==false)
{
cout<<"There is no such item in this room."<<endl;
return false;
}
if(itemSymbol==ENT_PASSENGER)
{
cout<<"You cannot carry the passenger. Use the Medical Kit here to rescue them."<<endl;
return false;
}
if(itemSymbol==ENT_CAT)
{
cout<<"The cat is too scared to pick up. Use the Cat Carrier here to secure it."<<endl;
return false;
}
if(itemSymbol==ENT_CONTROL_PANEL)
{
cout<<"The Control Panel is fixed to the wall. Use the Fuse here to install it."<<endl;
return false;
}
if(itemSymbol==ENT_CABINET_TRAIN_KEY)
{
cout<<"The cabinet is locked. Choose option 5 to enter the code."<<endl;
return false;
}
if(itemSymbol==ENT_CLUE_4||itemSymbol==ENT_CLUE_2||itemSymbol==ENT_CLUE_7)
{
cout<<"Clue digits cannot be picked up. Inspect the room to find them."<<endl;
return false;
}
bool bag=true;
if(itemSymbol==ENT_ENERGY_PACK||itemSymbol==ENT_EMERGENCY_TOOLKIT||itemSymbol==ENT_OBSERVATION_TOKEN)
bag=false;
if(bag&&inventoryCount>=MAX_INVENTORY_CAPACITY)
{
cout<<"Your inventory is full."<<endl;
return false;
}
for(int i=place;i<entityCount-1;i++)
roomEntities[f][r][i]=roomEntities[f][r][i+1];
entityCount--;
roomEntities[f][r][entityCount]=ENT_NONE;
if(itemSymbol==ENT_ENERGY_PACK)
{
applyResourceDelta(energy,time,COST_ITEM_PICKUP_ENERGY+BONUS_ENERGY_PACK,COST_ITEM_PICKUP_TIME);
cout<<"You used an Energy Pack. Energy +"<<BONUS_ENERGY_PACK<<endl;
}
else if(itemSymbol==ENT_EMERGENCY_TOOLKIT)
{
applyResourceDelta(energy,time,COST_ITEM_PICKUP_ENERGY+BONUS_EMERGENCY_TOOLKIT,COST_ITEM_PICKUP_TIME);
cout<<"You used the Emergency Toolkit. Energy +"<<BONUS_EMERGENCY_TOOLKIT<<endl;
}
else if(itemSymbol==ENT_OBSERVATION_TOKEN)
{
applyResourceDelta(energy,time,COST_ITEM_PICKUP_ENERGY,COST_ITEM_PICKUP_TIME+BONUS_OBSERVATION_TOKEN);
cout<<"You used the Observation Token. Time +"<<BONUS_OBSERVATION_TOKEN<<endl;
}
else
{
applyResourceDelta(energy,time,COST_ITEM_PICKUP_ENERGY,COST_ITEM_PICKUP_TIME);
addItem(inventory,inventoryCount,itemSymbol);
cout<<"You picked up the "<<getEntityName(itemSymbol)<<"."<<endl;
if(itemSymbol==ENT_MASTER_KEY&&objectives[OBJ_MASTER_KEY]==false)
{
objectives[OBJ_MASTER_KEY]=true;
applyScoreDelta(score,SCORE_KEY_COLLECT);
cout<<"Master Key collected! (+"<<SCORE_KEY_COLLECT<<")"<<endl;
}
else if(itemSymbol==ENT_FUSE)
objectives[OBJ_FUSE_COLLECTED]=true;
else if(itemSymbol==ENT_CAT_CARRIER)
objectives[OBJ_CAT_CARRIER]=true;
else if(itemSymbol==ENT_LIFT_PASS&&objectives[OBJ_LIFT_PASS]==false)
{
objectives[OBJ_LIFT_PASS]=true;
applyScoreDelta(score,SCORE_LIFT_PASS);
cout<<"Lift Pass collected! (+"<<SCORE_LIFT_PASS<<")"<<endl;
if(objectives[OBJ_FUSE_INSTALLED])
{
objectives[OBJ_LIFT2_ACTIVE]=true;
cout<<"Lift 2 is now working normally."<<endl;
}
}
}
return true;
}
bool handleUseCommand(char itemSymbol,int currentFloor,int currentRoom,int& energy,int& time,int& score,char inventory[MAX_INVENTORY_CAPACITY],int& inventoryCount,bool objectives[NUM_OBJECTIVES])
{
if(hasItem(inventory,inventoryCount,itemSymbol)==false)
{
cout<<"You do not have that item."<<endl;
return false;
}
if(itemSymbol==ENT_MEDICAL_KIT)
{
if(currentFloor!=4||currentRoom!=1)
{
cout<<"The injured passenger is in F4-R1 (First Aid Station)."<<endl;
return false;
}
if(objectives[OBJ_PASSENGER_RESCUED])
{
cout<<"The passenger is already rescued."<<endl;
return false;
}
removeItem(inventory,inventoryCount,ENT_MEDICAL_KIT);
applyResourceDelta(energy,time,COST_ITEM_USE_ENERGY,COST_ITEM_USE_TIME);
objectives[OBJ_PASSENGER_RESCUED]=true;
applyScoreDelta(score,SCORE_RESCUE_PASSENGER);
cout<<"You treat the injured passenger with the Medical Kit. Passenger rescued! (+"<<SCORE_RESCUE_PASSENGER<<")"<<endl;
return true;
}
if(itemSymbol==ENT_CAT_CARRIER)
{
if(currentFloor!=3||currentRoom!=3)
{
cout<<"The cat is in F3-R3 (Animal Room)."<<endl;
return false;
}
if(objectives[OBJ_CAT_SECURED])
{
cout<<"The cat is already secured."<<endl;
return false;
}
applyResourceDelta(energy,time,COST_ITEM_USE_ENERGY,COST_ITEM_USE_TIME);
objectives[OBJ_CAT_SECURED]=true;
applyScoreDelta(score,SCORE_SECURE_CAT);
cout<<"You gently put the cat in the Cat Carrier. Cat secured! (+"<<SCORE_SECURE_CAT<<")"<<endl;
return true;
}
if(itemSymbol==ENT_FUSE)
{
if(currentFloor!=3||currentRoom!=4)
{
cout<<"The Control Panel is in F3-R4 (Control Room)."<<endl;
return false;
}
if(installFuseControlPanel(inventory,inventoryCount,objectives,score)==false)
{
cout<<"The Fuse cannot be installed."<<endl;
return false;
}
applyResourceDelta(energy,time,COST_ITEM_USE_ENERGY,COST_ITEM_USE_TIME);
cout<<"Fuse installed at the Control Panel! (+"<<SCORE_INSTALL_FUSE<<")"<<endl;
if(objectives[OBJ_LIFT2_ACTIVE])
cout<<"Lift 2 is now working normally."<<endl;
else
cout<<"Collect the Lift Pass to use Lift 2 normally."<<endl;
return true;
}
if(itemSymbol==ENT_MASTER_KEY)
{
cout<<"The Master Key opens the locked door by itself when you move through it."<<endl;
return false;
}
if(itemSymbol==ENT_EMERGENCY_CARD)
{
cout<<"The Emergency Access Card is used by itself when you ride Lift 2."<<endl;
return false;
}
if(itemSymbol==ENT_CABINET_TRAIN_KEY)
{
cout<<"Go to F5-R2 and choose Board the train."<<endl;
return false;
}
if(itemSymbol==ENT_LIFT_PASS)
{
cout<<"The Lift Pass is used by itself when you ride Lift 2."<<endl;
return false;
}
cout<<"That item cannot be used here."<<endl;
return false;
}
bool handleUnlockCabinetCommand(const char* code,int currentFloor,int currentRoom,bool objectives[NUM_OBJECTIVES],int& score,char roomEntities[NUM_FLOORS][ROOMS_PER_FLOOR][MAX_ENTITIES_PER_ROOM],int& entityCount)
{
if(code==nullptr)
return false;
if(currentFloor!=5||currentRoom!=1)
{
cout<<"The cabinet is in F5-R1 (Security Room)."<<endl;
return false;
}
if(objectives[OBJ_CABINET_UNLOCKED])
{
cout<<"The cabinet is already open."<<endl;
return false;
}
if(objectives[OBJ_CLUE_4]==false||objectives[OBJ_CLUE_2]==false||objectives[OBJ_CLUE_7]==false)
{
cout<<"You need all three clue digits first. Inspect rooms to find them."<<endl;
return false;
}
if(verifyCabinetCode(code,objectives)==false)
{
cout<<"Wrong code. The cabinet stays locked."<<endl;
return false;
}
objectives[OBJ_CABINET_UNLOCKED]=true;
applyScoreDelta(score,SCORE_CABINET_UNLOCK);
cout<<"The cabinet clicks open! (+"<<SCORE_CABINET_UNLOCK<<")"<<endl;
objectives[OBJ_TRAIN_KEY]=true;
applyScoreDelta(score,SCORE_TRAIN_KEY);
cout<<"You take the Train Key. (+"<<SCORE_TRAIN_KEY<<")"<<endl;
int f=currentFloor-1;
int r=currentRoom-1;
int place=0;
bool found=false;
for(int i=0;i<entityCount&&i<MAX_ENTITIES_PER_ROOM&&found==false;i++)
{
if(roomEntities[f][r][i]==ENT_CABINET_TRAIN_KEY)
{
place=i;
found=true;
}
}
if(found)
{
for(int i=place;i<entityCount-1;i++)
roomEntities[f][r][i]=roomEntities[f][r][i+1];
entityCount--;
roomEntities[f][r][entityCount]=ENT_NONE;
}
return true;
}
bool checkEndConditions(int energy,int time,const bool objectives[NUM_OBJECTIVES])
{
if(energy<=0)
return true;
if(time<=0)
return true;
if(objectives[OBJ_TRAIN_PREPARED])
return true;
return false;
}
