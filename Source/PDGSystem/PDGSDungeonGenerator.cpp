// Fill out your copyright notice in the Description page of Project Settings.


#include "PDGSDungeonGenerator.h"

#include "ComponentUtils.h"

#include "AC_DungeonConnectionManager.h"

#include "PDGSDungeonRoomMaster.h"
#include "../../../../../../../Program Files/Epic Games/UE_5.8/Engine/Plugins/Marketplace/Developer/RiderLink/Source/RD/thirdparty/spdlog/include/spdlog/fmt/bundled/chrono.h"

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
			
			if (TotalRooms < MaxNumberOfRooms)
			{
				DungeonConnectionComponent->AddUsedConnectionPoint(CurrentPointToCheck);
				TSubclassOf<APDGSDungeonRoomMaster> RoomType = DecideRoomType(CurrentPointToCheck);
				SpawnRoom(RoomType, CurrentPointToCheck);
			}
			
		}

	}
	
}

void APDGSDungeonGenerator::AlignRoom(const TArray<FTransform>& NewConnectionPoints, const FTransform& CurrentConnectionPoint,
	APDGSDungeonRoomMaster* NewRoom)
{
	//THIS IS RANDOM FOR NOW NEED BETTER SOLUTION
	for (const FTransform& ConnectionToCheck : NewConnectionPoints)
	{
		FVector RoomOffset = CurrentConnectionPoint.GetLocation() - ConnectionToCheck.GetLocation(); 
		NewRoom->AddActorWorldOffset(RoomOffset); 
		
		
		TArray<AActor*> OverlappingActors; 
		NewRoom->DungeonRoomMesh->GetOverlappingActors(OverlappingActors);
		UE_LOG(LogTemp,Warning, TEXT("Overlapping actors = %i"), OverlappingActors.Num()); 
		
		if (OverlappingActors.Num() < 1)
		{
			
	
			if (TotalRooms < MaxNumberOfRooms)
			{
				UE_LOG(LogTemp,Warning, TEXT("Overlapping actors = %i" " But Still spawning"), OverlappingActors.Num());
				OverlappingActors.Empty();
				TotalRooms++; 
				DungeonConnectionComponent->ClearConnectionPoints();
				TArray<FTransform> ConnectionPoints = DungeonConnectionComponent->GetConnectionPoints(NewRoom->DungeonRoomMesh);
				DecideRoomSpawn(ConnectionPoints); 
			}
			break;
		}
		else
		{
			UE_LOG(LogTemp,Warning, TEXT("NotSpawning"));
			OverlappingActors.Empty();
			//NewRoom->AddActorLocalRotation({0.0f,180.0f,0.0f}); 
		}
		break;

	}
	

}

TSubclassOf<APDGSDungeonRoomMaster> APDGSDungeonGenerator::DecideRoomType(const FTransform& ConnectionPointToSpawnAt)
{
	if (ConnectionPointToSpawnAt.IsValid())
	{
		float GeneratedNumber = FMath::RandRange(0.0f, TotalRoomWeight);
		
		for (TSubclassOf<APDGSDungeonRoomMaster>& Room : DungeonRooms)
		{
			GeneratedNumber -= Room->GetDefaultObject<APDGSDungeonRoomMaster>()->RoomWeight; 
			if (GeneratedNumber <= 0)
			{
				return Room;	
			}
			
		}
	}
	return nullptr;

}

void APDGSDungeonGenerator::SpawnRoom(TSubclassOf<APDGSDungeonRoomMaster> RoomToSpawn, const FTransform& ConnectionSpawnPoint)
{
	UWorld* World = GetWorld(); 
	if (World)
	{
		FActorSpawnParameters SpawnParams; 
		SpawnParams.Owner = this; 
		SpawnParams.Instigator = GetInstigator(); 
		SpawnParams.SpawnCollisionHandlingOverride = 
			ESpawnActorCollisionHandlingMethod::AdjustIfPossibleButAlwaysSpawn;
		
		if (TotalRooms == 0)
		{
			APDGSDungeonRoomMaster* NewRoom = World->SpawnActor<APDGSDungeonRoomMaster>(DungeonRooms[1], 
				this->GetActorLocation(), this->GetActorRotation(), SpawnParams);
			DecideRoomMesh(NewRoom); 
			TArray<FTransform> StartingConnections = DungeonConnectionComponent->GetConnectionPoints(NewRoom->DungeonRoomMesh);
			TotalRooms++;
			DecideRoomSpawn(StartingConnections); 
		}
		else if (TotalRooms < MaxNumberOfRooms)
		{
			APDGSDungeonRoomMaster* NewRoom = World->SpawnActor<APDGSDungeonRoomMaster>(RoomToSpawn, ConnectionSpawnPoint.GetLocation(), 
	ConnectionSpawnPoint.GetRotation().Rotator(), SpawnParams); 
			DungeonConnectionComponent->ClearConnectionPoints(); 
			DecideRoomMesh(NewRoom); 
			TArray<FTransform> NewConnections = DungeonConnectionComponent->GetConnectionPoints(NewRoom->DungeonRoomMesh);
			AlignRoom(NewConnections, ConnectionSpawnPoint, NewRoom); 
			DecideRoomSpawn(NewConnections); 
			TotalRooms++; 
			
		}
	}
	
}

void APDGSDungeonGenerator::DecideRoomMesh(APDGSDungeonRoomMaster* NewRoom)
{
	int32 RandomIndex = FMath::RandRange(0, NewRoom->PossibleRoomMeshes.Num() - 1);
	
	if (NewRoom->PossibleRoomMeshes[RandomIndex])
	{
		NewRoom->DungeonRoomMesh->SetStaticMesh(NewRoom->PossibleRoomMeshes[RandomIndex]);
		
		NewRoom->DungeonRoomMesh->SetCollisionEnabled(ECollisionEnabled::QueryOnly); 
		NewRoom->DungeonRoomMesh->SetCollisionObjectType(ECC_WorldStatic);
		NewRoom->DungeonRoomMesh->SetCollisionResponseToAllChannels(ECR_Ignore);
		NewRoom->DungeonRoomMesh->SetCollisionResponseToChannel(ECC_WorldStatic, ECR_Overlap); 
		NewRoom->DungeonRoomMesh->SetGenerateOverlapEvents(true);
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
	SpawnRoom(DungeonRooms[1], this->GetActorTransform());
	
	
	
}

// Called every frame
void APDGSDungeonGenerator::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

