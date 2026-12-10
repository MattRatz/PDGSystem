# **A Procedural Dungeon Generation System** 

  I made this system to be a modular, procedural dungeon generation system. I still have a lot more work to do to get it where I would like it to be. 
But as for now I currently have Dungeon Rooms generating with doors for proper connections and barricades generating for rooms that do no connect
to each other.

## **A Quick Breakdown** 

This system works by using **Static Mesh Sockets** to determine where next rooms should connect at. As of now, it takes a little working with 
to make sure everything snaps together cleanly, or generates cleanly. The main pain point is positioning the sockets in a way where they aren't 
to close or too far. Once the dungeon is finished generating, it scales up all the Static Meshes in the dungeon to snap everything together. 

I know it is not the best way to handle snapping rooms together, but as of now it works and if I find something better it will change. 

The reason for this is that I'm checking for overlaps to make sure rooms are not generated on top of each other and if they are rooms are 
deleted. So by offsetting the connection points a bit, rooms would not touch without scaling, however all proportions remain the same. 

## **The Main Classes/Components** 

So far, there are 3 core classes to this system with one of them being a supplemental actor component to help manage the generation.

### 1. PDGSDungeonGenerator
- This is the class mainly responsible for generating the dungeon.
- It handles spawning and aligning rooms in a batch-by-batch process.

### 2. AC_DungeonConnectionManager
- This Actor Component helps keep track of the connection points (more on this later) for each of our Dungeon Rooms.
- It is mainly responsible for sending information back to the generator that it needs to determine where rooms should spawn.

### 3. PDGSDungeonRoomMaster
- This is the master class that all dungeon rooms will inherit from.
- It stores things needed inside the rooms, like doors, barricades, and eventually (hopefully) more.
- Child classes can add more things here depending on needed functionality.

# A More Detailed Breakdown of Classes (For those who care) 

## 1. PDGSDungeonGenerator 

### Editor Breakdown

<img width="514" height="248" alt="image" src="https://github.com/user-attachments/assets/c3155c42-5a9d-4cd6-bc2b-edd7254a9131" />

- **Initial Room Spawn Chance & Rooms to Decrease Spawn Chance**
  - Originally I had intended for this system to generate *approximately* the number of rooms you wanted, but I have slowly moved more
    and more to it just generating the number of rooms that is set.
  - That being said, the lower the number you put for the initial spawn chance does make it harder for the dungeon to hit that max number
    of rooms.
    - It does also seem to make the dungeon generate more erratically. If you set the number to its max the dungeon is usually a large square
      or rectangle.

- **Max Number of Rooms**
  - Self Explanatory, this is number of rooms the dungeon will try to generate. It will not exceed this number.
 
- **Dungeon Rooms/Starting Room**
  - **Dungeon Rooms** - This is where you set what rooms you would like the dungeon to generate.
    - It is important that you make child classes of PDGSDungeonRoomMaster to set here, not the parent class, these rooms set here are the rooms
      the generator will use for the dungeon.
  - **Starting Room**
    - The Dungeon will generate this room first without fail.
   
### Technical Breakdown 


  
     

