// Fill out your copyright notice in the Description page of Project Settings.


#include "PDGSDungeonGenerator.h"

#include "ComponentUtils.h"
#include "Kismet/GameplayStatics.h"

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
	SpawnFirstRoom(StartingRoom, GetActorTransform());
	
}

void APDGSDungeonGenerator::SpawnFirstRoom(TSubclassOf<APDGSDungeonRoomMaster> RoomTypeToSpawn,
	const FTransform& SpawnPoint)
{

	if (UWorld* World = GetWorld())
	{
		FActorSpawnParameters SpawnParams; 
		SpawnParams.Owner = this; 
		SpawnParams.Instigator = GetInstigator(); 
		SpawnParams.SpawnCollisionHandlingOverride = 
			ESpawnActorCollisionHandlingMethod::AlwaysSpawn;
		
		APDGSDungeonRoomMaster* NewRoom = World->SpawnActor<APDGSDungeonRoomMaster>(RoomTypeToSpawn, 
		SpawnPoint, SpawnParams);
		DecideRoomMesh(NewRoom); 
			
		//Get our new connection points once room mesh is set
		TArray<TSharedPtr<FTransform>> StartingConnections = DungeonConnectionComponent->GetConnectionPoints(NewRoom->DungeonRoomMesh);
			
		TotalRooms++;
		DecideRoomSpawn(StartingConnections, *NewRoom); 
	}
}


void APDGSDungeonGenerator::SpawnRoom(TArray<TSubclassOf<APDGSDungeonRoomMaster>> RoomsToSpawn, const TArray<TSharedPtr<FTransform>>& ConnectionSpawnPoints, APDGSDungeonRoomMaster& RoomOwner)
{
	if (UWorld* World = GetWorld())
	{
		FActorSpawnParameters SpawnParams; 
		SpawnParams.Owner = this; 
		SpawnParams.Instigator = GetInstigator(); 
		SpawnParams.SpawnCollisionHandlingOverride = 
			ESpawnActorCollisionHandlingMethod::AdjustIfPossibleButAlwaysSpawn;
		
		int32 CurrentIndex = 0; 
		
		for (const TSharedPtr<FTransform>& CurrentConnectionToSpawn : ConnectionSpawnPoints)
		{
			
			
			if (TotalRooms < MaxNumberOfRooms)
			{
				
				if (RoomsToSpawn.IsValidIndex(CurrentIndex))
				{
					APDGSDungeonRoomMaster* NewRoom = World->SpawnActor<APDGSDungeonRoomMaster>(RoomsToSpawn[CurrentIndex], CurrentConnectionToSpawn->GetLocation(), 
			CurrentConnectionToSpawn->GetRotation().Rotator(), SpawnParams);
					DecideRoomMesh(NewRoom); 
					TotalRooms++;
					AlignRoom(CurrentConnectionToSpawn, NewRoom, RoomOwner); 
					CurrentIndex++; 
				}
				else
				{
					APDGSDungeonRoomMaster* NewRoom = World->SpawnActor<APDGSDungeonRoomMaster>(RoomsToSpawn[0], CurrentConnectionToSpawn->GetLocation(), 
			CurrentConnectionToSpawn->GetRotation().Rotator(), SpawnParams);
					DecideRoomMesh(NewRoom); 
					TotalRooms++;
					AlignRoom(CurrentConnectionToSpawn, NewRoom, RoomOwner); 
					CurrentIndex++; 
				}
			
			}
			else
			{
				bMaxRoomsReached = true; 
				TArray<AActor*> AllRooms; 
				UGameplayStatics::GetAllActorsOfClass(GetWorld(), APDGSDungeonRoomMaster::StaticClass(), AllRooms );
				for (AActor* Actor : AllRooms)
				{
					Actor->SetActorScale3D(FVector(1.05)); 
					
				}
				UE_LOG(LogTemp, Warning, TEXT("Number of used points is %i"), DungeonConnectionComponent->UsedConnectionPoints.Num());
				
			}
			if (bMaxRoomsReached)
			{
				
				break; 
			}
		}
	}
	
}

void APDGSDungeonGenerator::DecideRoomSpawn(const TArray<TSharedPtr<FTransform>>& RoomConnectionPoints, APDGSDungeonRoomMaster& RoomOwner)
{
	TArray<TSharedPtr<FTransform>> ConnectionsWaitingToSpawn;
	TArray<TSubclassOf<APDGSDungeonRoomMaster>> RoomTypesToSpawn;
	
	TArray<TSharedPtr<FTransform>> PointsToEvaluate = RoomConnectionPoints; 
	


	for (const TSharedPtr<FTransform>& CurrentPointToCheck : PointsToEvaluate)
	{
		DungeonConnectionComponent->ConnectionPoints.Remove(CurrentPointToCheck); 
		if (DungeonConnectionComponent->UnusedConnectionPoints.Contains(CurrentPointToCheck))
		{
			continue; 
		}
		
		if (DungeonConnectionComponent->CheckForUsedConnection(CurrentPointToCheck))
		{
			continue; 
		}
		//1-10 to match our spawn chance that is set in defaults
		int32 GeneratedNumber = FMath::RandRange(1,10);
		if (GeneratedNumber <= InitialRoomSpawnChance)
		{
			ConnectionsWaitingToSpawn.AddUnique(CurrentPointToCheck); 
			
			//Don't really need connection point here, may fix later
			TSubclassOf<APDGSDungeonRoomMaster> RoomType = DecideRoomType(CurrentPointToCheck);
			RoomTypesToSpawn.Add(RoomType); 
			
		}
		else
		{
			DungeonConnectionComponent->AddUnusedConnectionPoint(CurrentPointToCheck); 
		}

		
	}
	TArray<TSharedPtr<FTransform>> ConnectionsToProcess = ConnectionsWaitingToSpawn; 
	SpawnRoom(RoomTypesToSpawn, ConnectionsToProcess, RoomOwner);
	RoomTypesToSpawn.Empty(); 
	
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


TSubclassOf<APDGSDungeonRoomMaster> APDGSDungeonGenerator::DecideRoomType(const TSharedPtr<FTransform>& ConnectionPointToSpawnAt)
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
	return DungeonRooms[0]; 

}

//FOR 12/1 WHY ITERATE THROUGH CONNECTION POINTS WHEN ALL WE NEED TO DO IS ROTATE ON SPAWN TO FIND A POSITION THAT DOESN'T OVERLAP
void APDGSDungeonGenerator::AlignRoom(const TSharedPtr<FTransform>& CurrentConnectionPoint, APDGSDungeonRoomMaster* NewRoom, APDGSDungeonRoomMaster& RoomOwner)
{
	//We try to rotate the mesh in case of overlaps, in theory, the way we spawn things makes it so that all we need to do is rotate
	//to make sure our new room fits and doesn't overlap with another room. If rotating 3 times doesn't work, then it must be too cramped to add another room. 
	int32 MaxRotations = 4; 
	bool bRoomPlacedSuccessfully = false; 
	
	//UE_LOG(LogTemp,Warning, TEXT("RoomMesh to align = %s"), NewRoom->GetName());
		

		
	for (int32 NumberOfRotations = 0; NumberOfRotations < MaxRotations; NumberOfRotations++)
	{
		TArray<AActor*> OverlappingActors; 
		NewRoom->DungeonRoomMesh->GetOverlappingActors(OverlappingActors);
		UE_LOG(LogTemp,Warning, TEXT("Overlapping actors = %i"), OverlappingActors.Num()); 
		
		if (OverlappingActors.Num() < 1)
		{	
			bRoomPlacedSuccessfully = true; 
			NewRoom->DoorSockets = DungeonConnectionComponent->GetDoorPoints(NewRoom->DungeonRoomMesh);  
			RoomOwner.ConnectedRooms.Add(NewRoom);
			RoomOwner.SocketsThatSpawnedRoom.Add(*CurrentConnectionPoint); 
			
			UE_LOG(LogTemp,Warning, TEXT("NewRoom is %s" " Connected To: %s " "Owning Room Connections: %i")
				, *NewRoom->GetName(), *RoomOwner.GetName(), RoomOwner.ConnectedRooms.Num());
			
			DungeonConnectionComponent->AddUsedConnectionPoint(CurrentConnectionPoint);
			
			UE_LOG(LogTemp,Warning, TEXT("Overlapping actors = %i" " But Still spawning"), OverlappingActors.Num());
			
			OverlappingActors.Empty();
			RoomOwner.FindDoorSpawn(); 
			
			
			DungeonConnectionComponent->ConnectionPoints.Remove(CurrentConnectionPoint); 
			if (NewRoom)
			{
				DungeonConnectionComponent->GetConnectionPoints(NewRoom->DungeonRoomMesh);
			}
			
			//
			// 	NewRoom->DungeonRoomMesh->GetOverlappingActors(OverlappingActors);
			// 	UE_LOG(LogTemp,Warning, TEXT("Overlapping actors = %i"), OverlappingActors.Num()); 
			// }
				
			//Clearing Connections here because our room has moved and we need to update where our connections are currently at
			//DungeonConnectionComponent->ClearConnectionPoints();
			//DungeonConnectionComponent->GetConnectionPoints(NewRoom->DungeonRoomMesh); 
			break; 
			
		}
		else
		{
			NewRoom->AddActorLocalRotation({0.0f,90.0f,0.0f});
			OverlappingActors.Empty();
			// -1 so it rotates 3 times
			if (NumberOfRotations <= MaxRotations - 1)
			{
				UE_LOG(LogTemp,Warning, TEXT("NotSpawning"));
			}
			//NewRoom->DungeonRoomMesh->GetOverlappingActors(OverlappingActors);
			//UE_LOG(LogTemp,Warning, TEXT("Overlapping actors = %i"), OverlappingActors.Num()); 
		}
		
	}
	if (bRoomPlacedSuccessfully)
	{
		TArray<TSharedPtr<FTransform>> NewRoomConnections = DungeonConnectionComponent->GetConnectionPoints(NewRoom->DungeonRoomMesh);
		
		DecideRoomSpawn(DungeonConnectionComponent->ConnectionPoints, *NewRoom);
		//DecideRoomSpawn(DungeonConnectionComponent->UnusedConnectionPoints, *NewRoom);
	}
	else
	{
		NewRoom->Destroy(); 
		TotalRooms--; 
	}

}


bool APDGSDungeonGenerator::AreRoomsCloseEnough(const TSharedPtr<FTransform>& NewRoomConnectionPoint,
	const TSharedPtr<FTransform>& CurrentConnectionToCheck)
{
	float MaxDistanceApart = 50.0f; 
	FVector NewRoomConnectionLocation = NewRoomConnectionPoint->GetLocation(); 
	FVector CurrentRoomConnectionLocation = CurrentConnectionToCheck->GetLocation();
	float DistApart = FVector::DistSquared(CurrentRoomConnectionLocation, NewRoomConnectionLocation);
	
	if (FVector::Dist(CurrentRoomConnectionLocation, NewRoomConnectionLocation) < MaxDistanceApart)
	{
		return true; 
	}
	else
	{
		return false; 
	}
	
	
}




// Called every frame
void APDGSDungeonGenerator::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

