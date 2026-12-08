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
		NewRoom->DoorSockets = DungeonConnectionComponent->GetDoorPoints(NewRoom->DungeonRoomMesh);
		//Get our new connection points once room mesh is set
		TArray<TSharedPtr<FTransform>> StartingConnections = DungeonConnectionComponent->GetConnectionPoints(NewRoom->DungeonRoomMesh);
			
		TotalRooms++;
		
		GenerateDungeon(StartingConnections, NewRoom); 
	}
	

}

void APDGSDungeonGenerator::GenerateDungeon(const TArray<TSharedPtr<FTransform>> StartingConnections, APDGSDungeonRoomMaster* FirstRoom)
{
	TArray<FDungeonRoomSpawnInfo> CurrentRoomSpawnBatch = DecideRoomSpawn(StartingConnections, FirstRoom); 
	
	while (!CurrentRoomSpawnBatch.IsEmpty() && TotalRooms < MaxNumberOfRooms)
	{
		UE_LOG(LogTemp, Warning, TEXT("Batch size: %d | Total rooms: %d"),
	CurrentRoomSpawnBatch.Num(), TotalRooms);
		TArray<FDungeonRoomSpawnInfo> NextRoomSpawnBatch = SpawnRoom(CurrentRoomSpawnBatch); 
		
		CurrentRoomSpawnBatch = MoveTemp(NextRoomSpawnBatch); 
	}
	
	if (TotalRooms < MaxNumberOfRooms && !UnusedSpawnRequests.IsEmpty())
	{
		TArray<FDungeonRoomSpawnInfo> RetrySpawnBatch = UnusedSpawnRequests; 
		
		UnusedSpawnRequests.Empty(); 
		
		while (!RetrySpawnBatch.IsEmpty() && TotalRooms < MaxNumberOfRooms)
		{
			RetrySpawnBatch = SpawnRoom(RetrySpawnBatch); 
		}
	}
	
	bMaxRoomsReached = TotalRooms >= MaxNumberOfRooms; 
	TArray<AActor*> AllRooms; 
	UGameplayStatics::GetAllActorsOfClass(GetWorld(), APDGSDungeonRoomMaster::StaticClass(), AllRooms );
	for (AActor* Actor : AllRooms)
	{
		Actor->SetActorScale3D(FVector(1.075)); 
		
		
		
	}
	UE_LOG(LogTemp, Warning, TEXT("Number of used points is %i"), DungeonConnectionComponent->UsedConnectionPoints.Num());
	UE_LOG(LogTemp, Warning, TEXT("Dungeon generation finished. Rooms: %i"), TotalRooms);

	
}


TArray<FDungeonRoomSpawnInfo> APDGSDungeonGenerator::SpawnRoom(TArray<FDungeonRoomSpawnInfo>& CurrentBatch)
{
	TArray<FDungeonRoomSpawnInfo> NewBatch; 
	
	TArray<APDGSDungeonRoomMaster*> RoomOwners;
	RoomOwners.Empty(); 
	
	if (UWorld* World = GetWorld())
	{
		FActorSpawnParameters SpawnParams; 
		SpawnParams.Owner = this; 
		SpawnParams.Instigator = GetInstigator(); 
		SpawnParams.SpawnCollisionHandlingOverride = 
			ESpawnActorCollisionHandlingMethod::AlwaysSpawn;
		

		for (const FDungeonRoomSpawnInfo& CurrentRoomInfo : CurrentBatch)
		{
			if (TotalRooms >= MaxNumberOfRooms)
			{
				break; 
			}
				if (CurrentRoomInfo.ConnectionPointToSpawnAt.IsValid() && CurrentRoomInfo.RoomClass && IsValid(CurrentRoomInfo.RoomOwner))
				{
					APDGSDungeonRoomMaster* NewRoom = World->SpawnActor<APDGSDungeonRoomMaster>(CurrentRoomInfo.RoomClass, 
						CurrentRoomInfo.ConnectionPointToSpawnAt->GetLocation(), 
						CurrentRoomInfo.ConnectionPointToSpawnAt->GetRotation().Rotator(),
						SpawnParams);
					
					DecideRoomMesh(NewRoom); 
					
					if (!AlignRoom(CurrentRoomInfo.ConnectionPointToSpawnAt, NewRoom, *CurrentRoomInfo.RoomOwner))
					{
						NewRoom->Destroy(); 
						continue; 
					}
					
					RoomOwners.AddUnique(CurrentRoomInfo.RoomOwner);
					TotalRooms++; 
					
					TArray<TSharedPtr<FTransform>> NewConnectionPoints = 
						DungeonConnectionComponent->GetConnectionPoints(NewRoom->DungeonRoomMesh);
					
					TArray<FDungeonRoomSpawnInfo> NewBatchSpawns = DecideRoomSpawn(NewConnectionPoints, NewRoom); 
					
					NewBatch.Append(NewBatchSpawns);
				}
			else
			{
				break; 
			}
			

		}
		
	}
	for (APDGSDungeonRoomMaster* CurrentRoom : RoomOwners)
	{
		CurrentRoom->FindDoorSpawn(); 
	}
	
	return NewBatch; 
}


TArray<FDungeonRoomSpawnInfo> APDGSDungeonGenerator::DecideRoomSpawn(const TArray<TSharedPtr<FTransform>>& RoomConnectionPoints, APDGSDungeonRoomMaster* RoomOwner)
{
	TArray<FDungeonRoomSpawnInfo> RoomSpawnBatch; 
	
	TArray<TSharedPtr<FTransform>> PointsToEvaluate = RoomConnectionPoints; 
	


	for (const TSharedPtr<FTransform>& CurrentPointToCheck : PointsToEvaluate)
	{
		DungeonConnectionComponent->ConnectionPoints.Remove(CurrentPointToCheck);
		if (!CurrentPointToCheck.IsValid())
		{
			continue; 
		}
		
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
			FDungeonRoomSpawnInfo NewSpawnRequest; 
			
			NewSpawnRequest.RoomClass = DecideRoomType(CurrentPointToCheck); 
			NewSpawnRequest.ConnectionPointToSpawnAt = CurrentPointToCheck;
			NewSpawnRequest.RoomOwner = RoomOwner; 
			
			RoomSpawnBatch.Add(NewSpawnRequest);
			
		}
		else
		{
			FDungeonRoomSpawnInfo UnusedRequest;

			UnusedRequest.ConnectionPointToSpawnAt = CurrentPointToCheck;
			UnusedRequest.RoomOwner = RoomOwner;
			UnusedRequest.RoomClass = DecideRoomType(CurrentPointToCheck);

			UnusedSpawnRequests.Add(UnusedRequest);

			DungeonConnectionComponent->AddUnusedConnectionPoint(CurrentPointToCheck);
		}

		
	}
	
	return RoomSpawnBatch; 
	
	/*
	TArray<TSharedPtr<FTransform>> ConnectionsToProcess = ConnectionsWaitingToSpawn; 
	SpawnRoom(RoomTypesToSpawn, ConnectionsToProcess, RoomOwner);
	RoomTypesToSpawn.Empty(); 
	*/
	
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
bool APDGSDungeonGenerator::AlignRoom(const TSharedPtr<FTransform>& CurrentConnectionPoint, APDGSDungeonRoomMaster* NewRoom, APDGSDungeonRoomMaster& RoomOwner)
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
			
			
			// if (NewRoom)
			// {
			// 	DungeonConnectionComponent->GetConnectionPoints(NewRoom->DungeonRoomMesh);
			// }
			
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
			bRoomPlacedSuccessfully = false; 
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
	return bRoomPlacedSuccessfully; 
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

