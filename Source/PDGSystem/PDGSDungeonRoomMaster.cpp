// Fill out your copyright notice in the Description page of Project Settings.


#include "PDGSDungeonRoomMaster.h"
#include "AC_DungeonConnectionManager.h"

// Sets default values
APDGSDungeonRoomMaster::APDGSDungeonRoomMaster()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
	
	DungeonRoomMesh = CreateDefaultSubobject<UStaticMeshComponent>("DungeonRoomMesh"); 
	SetRootComponent(DungeonRoomMesh);
	
	DungeonRoomMesh->SetRelativeLocation(FVector(0.0f, 0.0f, 0.0f));

}

// Called when the game starts or when spawned
void APDGSDungeonRoomMaster::BeginPlay()
{
	Super::BeginPlay();
	
}

void APDGSDungeonRoomMaster::SpawnDoors()
{
	TArray<FTransform> DoorSocketTransforms = ConvertDoorSocketsToTransforms(DoorSockets);
	
	if (!SocketsThatSpawnedRoom.IsEmpty())
	{
		int32 CurrentIndex = 0; 
		for (FTransform Socket : SocketsThatSpawnedRoom)
		{
			float DistanceApart = FVector::Dist(Socket.GetLocation(), DoorSocketTransforms[CurrentIndex].GetLocation());
			
			
		}
	}

}

TArray<FTransform> APDGSDungeonRoomMaster::ConvertDoorSocketsToTransforms(TArray<FName> Sockets)
{
	TArray<FTransform> DoorSocketTransforms;
	
	if (!DoorSockets.IsEmpty())
	{
		for (FName Socket: DoorSockets)
		{
			FTransform DoorSocketTransform = DungeonRoomMesh->GetSocketTransform(Socket, RTS_World);
			DoorSocketTransforms.Add(DoorSocketTransform); 
			
		}
	}
	return DoorSocketTransforms;
}

// Called every frame
void APDGSDungeonRoomMaster::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

