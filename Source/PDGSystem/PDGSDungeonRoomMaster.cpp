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

void APDGSDungeonRoomMaster::FindDoorSpawn()
{
	TArray<FTransform> DoorSocketTransforms = ConvertDoorSocketsToTransforms(DoorSockets);

	if (!SocketsThatSpawnedRoom.IsEmpty())
	{

		 
		for (FTransform Socket : SocketsThatSpawnedRoom)
		{
			int32 CurrentIndex = 0;
			FTransform ClosestDoorSocket = {}; 
			float ClosestDistance;
			
			for (FTransform DoorSocket : DoorSocketTransforms)
			{
				
				float DistanceApart = FVector::DistSquared(Socket.GetLocation(), DoorSocket.GetLocation());
				if (CurrentIndex == 0)
				{
					ClosestDistance = DistanceApart;
				}
				
				if (DistanceApart < ClosestDistance)
				{
					ClosestDistance = DistanceApart; 
					ClosestDoorSocket = DoorSocket; 
					
				}
				CurrentIndex++; 
			}
			
			SpawnDoor(ClosestDoorSocket); 
		}
	}

}

void APDGSDungeonRoomMaster::SpawnDoor(FTransform& DoorSpawnLocation)
{
	if (UWorld* World = GetWorld())
	{
		FActorSpawnParameters SpawnParams; 
		SpawnParams.Owner = this; 
		SpawnParams.Instigator = GetInstigator(); 
		SpawnParams.SpawnCollisionHandlingOverride = 
			ESpawnActorCollisionHandlingMethod::AlwaysSpawn;
		
		World->SpawnActor<AActor>(DoorBarricade, DoorSpawnLocation, SpawnParams); 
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

