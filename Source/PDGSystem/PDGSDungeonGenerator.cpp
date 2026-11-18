// Fill out your copyright notice in the Description page of Project Settings.


#include "PDGSDungeonGenerator.h"

#include "ComponentUtils.h"

#include "AC_DungeonConnectionManager.h"

#include "PDGSDungeonRoomMaster.h"

// Sets default values
APDGSDungeonGenerator::APDGSDungeonGenerator()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
	
	DungeonConnectionComponent = CreateDefaultSubobject<UAC_DungeonConnectionManager>(TEXT("DungeonConnectionComponent"));

}

void APDGSDungeonGenerator::DecideRoomSpawn(TArray<FTransform>& RoomConnectionPoints)
{
	
	for (const FTransform& CurrentPointToCheck : RoomConnectionPoints)
	{
		//1-10 to match our spawn chance that is set in defaults
		int32 GeneratedNumber = FMath::RandRange(1,10);
		if (GeneratedNumber <= InitialRoomSpawnChance)
		{
			SpawnRandomRoom(CurrentPointToCheck); 
			DungeonConnectionComponent->AddUsedConnectionPoint(CurrentPointToCheck); 
		}

	}
	DungeonConnectionComponent->ClearConnectionPoints(RoomConnectionPoints); 
	
}

void APDGSDungeonGenerator::AlignRoom(const TArray<FTransform>& NewConnectionPoints, const FTransform& CurrentConnectionPoint,
	APDGSDungeonRoomMaster* NewRoom)
{
	//THIS IS RANDOM FOR NOW NEED BETTER SOLUTION
	int32 RandPoint = FMath::RandRange(0, NewConnectionPoints.Num() -1); 
	
	FTransform ChosenPoint = NewConnectionPoints[RandPoint];
	
	FVector RoomOffset = CurrentConnectionPoint.GetLocation() - ChosenPoint.GetLocation(); 
	NewRoom->AddActorWorldOffset(RoomOffset); 
	
	if (TotalRooms < MaxNumberOfRooms)
	{
		TArray<FTransform> ConnectionPoints = DungeonConnectionComponent->GetConnectionPoints(NewRoom->DungeonRoomMesh);
		DecideRoomSpawn(ConnectionPoints); 
	}

}

void APDGSDungeonGenerator::SpawnRandomRoom(const FTransform& ConnectionPointToSpawnAt)
{
	if (ConnectionPointToSpawnAt.IsValid())
	{
		float GeneratedNumber = FMath::RandRange(0.0f, TotalRoomWeight);
		
		for (TSubclassOf<APDGSDungeonRoomMaster>& Room : DungeonRooms)
		{
			GeneratedNumber -= Room->GetDefaultObject<APDGSDungeonRoomMaster>()->RoomWeight; 
			if (GeneratedNumber <= 0)
			{
				UWorld* World = GetWorld(); 
				
				if (World && Room)
				{
					FActorSpawnParameters SpawnParams; 
					SpawnParams.Owner = this; 
					SpawnParams.Instigator = GetInstigator(); 
					SpawnParams.SpawnCollisionHandlingOverride = 
						ESpawnActorCollisionHandlingMethod::AdjustIfPossibleButDontSpawnIfColliding;
					
					APDGSDungeonRoomMaster* NewRoom = World->SpawnActor<APDGSDungeonRoomMaster>(Room, ConnectionPointToSpawnAt.GetLocation(), 
						ConnectionPointToSpawnAt.GetRotation().Rotator(), SpawnParams); 
					
					DecideRoomMesh(NewRoom); 
					
					TArray<FTransform> NewConnections = DungeonConnectionComponent->GetConnectionPoints(NewRoom->DungeonRoomMesh);
					AlignRoom(NewConnections, ConnectionPointToSpawnAt, NewRoom);
					
					TotalRooms++;
			
					
				}
			}
			
		}
	}
}

void APDGSDungeonGenerator::DecideRoomMesh(APDGSDungeonRoomMaster* NewRoom)
{
	int32 RandomIndex = FMath::RandRange(0, NewRoom->PossibleRoomMeshes.Num() - 1);
	
	if (NewRoom->PossibleRoomMeshes[RandomIndex])
	{
		NewRoom->DungeonRoomMesh->SetStaticMesh(NewRoom->PossibleRoomMeshes[RandomIndex]);
	}
	
}

// Called when the game starts or when spawned
void APDGSDungeonGenerator::BeginPlay()
{
	Super::BeginPlay();
	
	if (!DungeonRooms.IsEmpty())
	{
		for (const TSubclassOf<APDGSDungeonRoomMaster>& Room : DungeonRooms)
		{
			TotalRoomWeight += Room->GetDefaultObject<APDGSDungeonRoomMaster>()->RoomWeight;
		}
	}
	UWorld* World = GetWorld();
	if (World)
	{
		FActorSpawnParameters SpawnParams; 
		SpawnParams.Owner = this; 
		SpawnParams.Instigator = GetInstigator(); 
		SpawnParams.SpawnCollisionHandlingOverride = 
			ESpawnActorCollisionHandlingMethod::AdjustIfPossibleButDontSpawnIfColliding;
		
		APDGSDungeonRoomMaster* NewRoom = World->SpawnActor<APDGSDungeonRoomMaster>(DungeonRooms[1], this->GetActorLocation(), this->GetActorRotation(), SpawnParams);
		DecideRoomMesh(NewRoom); 
		DungeonConnectionComponent->GetConnectionPoints(NewRoom->DungeonRoomMesh);
	}
	
	
	
}

// Called every frame
void APDGSDungeonGenerator::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

