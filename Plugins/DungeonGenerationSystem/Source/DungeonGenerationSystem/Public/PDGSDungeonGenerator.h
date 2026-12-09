// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"

#include "Templates/SharedPointer.h"
#include "PDGSDungeonGenerator.generated.h"

class UAC_DungeonConnectionManager; 
class APDGSDungeonRoomMaster;

USTRUCT()
struct FDungeonRoomSpawnInfo
{
	GENERATED_BODY()
	
	TSubclassOf<APDGSDungeonRoomMaster> RoomClass; 
	
	TSharedPtr<FTransform> ConnectionPointToSpawnAt; 
	
	APDGSDungeonRoomMaster* RoomOwner = nullptr; 
};


UCLASS()
class DUNGEONGENERATIONSYSTEM_API APDGSDungeonGenerator : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	APDGSDungeonGenerator();
	
	UPROPERTY(VisibleAnywhere)
	TObjectPtr<UAC_DungeonConnectionManager> DungeonConnectionComponent;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, meta = (ClampMin=1, ClampMax=10)) 
	int32 InitialRoomSpawnChance;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, meta = (ToolTip = "Once this number of rooms are hit, spawn chances will decrease so there are less clusters of rooms."))
	int32 RoomNumberToDecreaseSpawnChance; 
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	int32 MaxNumberOfRooms; 
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TArray<TSubclassOf<APDGSDungeonRoomMaster>> DungeonRooms;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TSubclassOf<APDGSDungeonRoomMaster> StartingRoom;
	
	
	//FIX THIS TOMORROW IMMEDIATELY, JUST ADD ROOM MESH ARRAY HERE INSTEAD OF IN BP
	TArray<UStaticMesh*> RoomMeshes; 
	
private: 
	
	TArray<FDungeonRoomSpawnInfo> UnusedSpawnRequests;
	
	TArray<TObjectPtr<APDGSDungeonRoomMaster>> AllDungeonRooms;
	
	UPROPERTY()
	float TotalRoomWeight; 
	
	UPROPERTY()
	int32 TotalRooms; 
	
	bool bMaxRoomsReached; 
	
	void FinishAllRooms(); 

	TArray<FDungeonRoomSpawnInfo> DecideRoomSpawn(const TArray<TSharedPtr<FTransform>>& RoomConnectionPoints, APDGSDungeonRoomMaster* RoomOwner); 
	

	bool AlignRoom(const TSharedPtr<FTransform>& CurrentConnectionPoint, APDGSDungeonRoomMaster* NewRoom, APDGSDungeonRoomMaster& RoomOwner); 
	

	TSubclassOf<APDGSDungeonRoomMaster> DecideRoomType(const TSharedPtr<FTransform>& ConnectionPointToSpawnAt); 
	

	TArray<FDungeonRoomSpawnInfo> SpawnRoom(TArray<FDungeonRoomSpawnInfo>& CurrentBatch);  
	

	void DecideRoomMesh(APDGSDungeonRoomMaster* NewRoom);
	

	bool AreRoomsCloseEnough(const TSharedPtr<FTransform>& NewRoomConnectionPoint, const TSharedPtr<FTransform>& CurrentConnectionToCheck); 
	

	void SpawnFirstRoom(TSubclassOf<APDGSDungeonRoomMaster> RoomTypeToSpawn, const FTransform& SpawnPoint); 
	
	void GenerateDungeon(const TArray<TSharedPtr<FTransform>> StartingConnections, APDGSDungeonRoomMaster* FirstRoom); 



protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

};
