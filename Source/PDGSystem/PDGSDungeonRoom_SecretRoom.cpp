// Fill out your copyright notice in the Description page of Project Settings.


#include "PDGSDungeonRoom_SecretRoom.h"

APDGSDungeonRoom_SecretRoom::APDGSDungeonRoom_SecretRoom()
{
	
	RoomWeight = 10; 
	SecretDoorMesh = CreateDefaultSubobject<UStaticMeshComponent>("SecretDoorMesh");
	
	LootChest1 = CreateDefaultSubobject<UStaticMeshComponent>("LootChest1"); 
	
	LootChest2 = CreateDefaultSubobject<UStaticMeshComponent>("LootChest2");
}
