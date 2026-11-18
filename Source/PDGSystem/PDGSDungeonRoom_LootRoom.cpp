// Fill out your copyright notice in the Description page of Project Settings.


#include "PDGSDungeonRoom_LootRoom.h"

APDGSDungeonRoom_LootRoom::APDGSDungeonRoom_LootRoom()
{
	RoomWeight = 20; 
	
	LootChest1 = CreateDefaultSubobject<UStaticMeshComponent>("LootChest1"); 
	
	LootChest2 = CreateDefaultSubobject<UStaticMeshComponent>("LootChest2");
}
