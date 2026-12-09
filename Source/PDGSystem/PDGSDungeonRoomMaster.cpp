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

void APDGSDungeonRoomMaster::SpawnBarricades()
{
	
	if (ConnectedRooms.IsEmpty())
	{
		AddDoorSocketsToStruct(DoorSockets);
	}
	
	if (UWorld* World = GetWorld())
	{
		for (FDoorSpawns DoorInfo : DoorSpawns)
		{
			if (!DoorInfo.bHasDoorSpawned)
			{
			
				FActorSpawnParameters SpawnParams; 
				SpawnParams.Owner = this; 
				SpawnParams.Instigator = GetInstigator(); 
				SpawnParams.SpawnCollisionHandlingOverride = 
					ESpawnActorCollisionHandlingMethod::AlwaysSpawn;
		
				AActor* NewBarricade = World->SpawnActor<AActor>(DoorBarricade, DoorInfo.DoorSpawnLocation, SpawnParams); 
		
				FAttachmentTransformRules AttachRules(
					EAttachmentRule::KeepWorld,
					EAttachmentRule::KeepWorld,
					EAttachmentRule::KeepRelative,
					true);  
				
				NewBarricade->AttachToActor(this, AttachRules, DoorInfo.SocketName); 
				RotateDoor(*NewBarricade); 
			}
			
		}
	}
}

void APDGSDungeonRoomMaster::FindDoorSpawn()
{
	AddDoorSocketsToStruct(DoorSockets);



	if (!SocketsThatSpawnedRoom.IsEmpty())
	{

		 
		for (FTransform Socket : SocketsThatSpawnedRoom)
		{
			int32 CurrentIndex = 0;
			FTransform ClosestDoorSocket = {}; 
			float ClosestDistance;
			FName ClosestSocketName; 
			int32 CorrectDoorSpawnIndex; 
			
			for (FDoorSpawns DoorInfo : DoorSpawns)
			{
				if (DoorInfo.bHasDoorSpawned)
				{
					if (CurrentIndex == 0)
					{
						float DistanceApart = FVector::DistSquared(Socket.GetLocation(), DoorInfo.DoorSpawnLocation.GetLocation());
						CorrectDoorSpawnIndex = CurrentIndex; 
						ClosestDistance = DistanceApart;
						ClosestDoorSocket = DoorInfo.DoorSpawnLocation; 
						ClosestSocketName = DoorInfo.SocketName; 
					}
					CurrentIndex++; 
					continue; 
				}
				
				float DistanceApart = FVector::DistSquared(Socket.GetLocation(), DoorInfo.DoorSpawnLocation.GetLocation());
				
				if (CurrentIndex == 0)
				{
					CorrectDoorSpawnIndex = CurrentIndex; 
					ClosestDistance = DistanceApart;
					ClosestDoorSocket = DoorInfo.DoorSpawnLocation; 
					ClosestSocketName = DoorInfo.SocketName; 
				}
				
				if (DistanceApart < ClosestDistance)
				{
					CorrectDoorSpawnIndex = CurrentIndex;
					ClosestDistance = DistanceApart; 
					ClosestDoorSocket = DoorInfo.DoorSpawnLocation; 
					ClosestSocketName = DoorInfo.SocketName; 
					
				}
				
				
				CurrentIndex++; 
			}
			
			DoorSpawns[CorrectDoorSpawnIndex].bHasDoorSpawned = true;
			SpawnDoor(ClosestSocketName, ClosestDoorSocket); 
		}
	}

}

void APDGSDungeonRoomMaster::SpawnDoor(const FName& SocketName, const FTransform& DoorSpawnLocation)
{
	if (UWorld* World = GetWorld())
	{
		FActorSpawnParameters SpawnParams; 
		SpawnParams.Owner = this; 
		SpawnParams.Instigator = GetInstigator(); 
		SpawnParams.SpawnCollisionHandlingOverride = 
			ESpawnActorCollisionHandlingMethod::AlwaysSpawn;
		
		AActor* NewDoor = World->SpawnActor<AActor>(DungeonDoor, DoorSpawnLocation, SpawnParams); 
		
		FAttachmentTransformRules AttachRules(
			EAttachmentRule::KeepWorld,
			EAttachmentRule::KeepWorld,
			EAttachmentRule::KeepRelative,
			true); 
		
		NewDoor->AttachToActor(this, AttachRules, SocketName); 
		RotateDoor(*NewDoor); 
	}
	
		
}

void APDGSDungeonRoomMaster::RotateDoor(AActor& Door)
{
	const float DotVariance = 0.1f; 
	FVector RoomOrigin = this->GetActorLocation();
	FVector DoorOrigin = Door.GetActorLocation(); 
	
	FVector DirectionToDoor = (RoomOrigin - DoorOrigin).GetSafeNormal(); 
	
	FVector DungeonRoomRightVec = this->GetActorRightVector();
	
	float DotProduct = FVector::DotProduct(DungeonRoomRightVec, DirectionToDoor);
	
	//door is on right side
	if (DotProduct > DotVariance)
	{
		Door.AddActorLocalRotation({0.0f, -90.0f, 0.0f});
	} // door is on left side
	else if (DotProduct < -DotVariance)
	{
		Door.AddActorLocalRotation({0.0f, 90.0f, 0.0f});
	}
	else
	{
		
	}
	

}

void APDGSDungeonRoomMaster::AddDoorSocketsToStruct(TArray<FName> Sockets)
{
	FDoorSpawns DoorSpawnInfoHolder; 
	if (!DoorSockets.IsEmpty())
	{
		for (FName Socket: DoorSockets)
		{
			FTransform DoorSocketTransform = DungeonRoomMesh->GetSocketTransform(Socket, RTS_World);
			DoorSpawnInfoHolder.DoorSpawnLocation = DoorSocketTransform; 
			DoorSpawnInfoHolder.SocketName = Socket; 
			DoorSpawns.Add(DoorSpawnInfoHolder);
			
		}
	}
}

// Called every frame
void APDGSDungeonRoomMaster::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

