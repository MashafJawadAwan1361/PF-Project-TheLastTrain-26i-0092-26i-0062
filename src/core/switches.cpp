# include "switches.h"
# include "physics.h"
# include "util.h"
using namespace std;

// Door lock mechanics, lifts, and cabinet verification without structures

bool canUseLift1(int fromFloor,int toFloor)
{
if(fromFloor==1&&toFloor==2)
return true;
if(fromFloor==2&&toFloor==1)
return true;
return false;
}

bool canUseLift2(int fromFloor,int toFloor,bool lift2Operational,int emergencyTripsLeft)
{
bool fromOk=false,toOk=false;
if(fromFloor==2||fromFloor==4||fromFloor==5)
fromOk=true;
if(toFloor==2||toFloor==4||toFloor==5)
toOk=true;
if(fromOk==false||toOk==false)
return false;
if(fromFloor==toFloor)
return false;
if(lift2Operational==true)
return true;
if(emergencyTripsLeft>0)
return true;
return false;
}

bool unlockFloor3Door(const char inventory[MAX_INVENTORY_CAPACITY],int inventoryCount)
{
if(hasItem(inventory,inventoryCount,ENT_MASTER_KEY)==true)
return true;
return false;
}

bool installFuseControlPanel(char inventory[MAX_INVENTORY_CAPACITY],int& inventoryCount,bool objectives[NUM_OBJECTIVES],int& score)
{
if(objectives[OBJ_FUSE_INSTALLED]==true)
return false;
if(hasItem(inventory,inventoryCount,ENT_FUSE)==false)
return false;
removeItem(inventory,inventoryCount,ENT_FUSE);
objectives[OBJ_FUSE_INSTALLED]=true;
applyScoreDelta(score,SCORE_INSTALL_FUSE);
if(hasItem(inventory,inventoryCount,ENT_LIFT_PASS)==true)
objectives[OBJ_LIFT2_ACTIVE]=true;
return true;
}

bool verifyCabinetCode(const char* enteredCode,const bool objectives[NUM_OBJECTIVES])
{
if(enteredCode==nullptr)
return false;
if(objectives[OBJ_CLUE_4]==false)
return false;
if(objectives[OBJ_CLUE_2]==false)
return false;
if(objectives[OBJ_CLUE_7]==false)
return false;
if(stringEquals(enteredCode,"427")==true)
return true;
return false;
}
