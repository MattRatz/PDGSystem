// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "PDGSDungeonRoomMaster.generated.h"

class UAC_DungeonConnectionManager;
class USceneComponent;

USTRUCT()
struct FDoorSpawns
{
	GENERATED_BODY()
	
	FTransform DoorSpawnLocation; 
	
	FName SocketName; 
	
	bool bHasDoorSpawned = false; 
	
};

UCLASS()
class DUNGEONGENERATIONSYSTEM_API APDGSDungeonRoomMaster : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	APDGSDungeonRoomMaster();
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TObjectPtr<UStaticMeshComponent> DungeonRoomMesh;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TArray<TObjectPtr<UStaticMesh>> PossibleRoomMeshes; 
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TSubclassOf<AActor>  DoorBarricade;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TSubclassOf<AActor> DungeonDoor; 
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite) 
	float RoomWeight; 
	
	UPROPERTY(VisibleAnywhere, BlueprintReadWrite)
	TArray<TObjectPtr<APDGSDungeonRoomMaster>> ConnectedRooms; 
	
	UPROPERTY()
	TArray<FTransform> SocketsThatSpawnedRoom; 
	
	UPROPERTY()
	TArray<FName> DoorSockets;
	
	TArray<FDoorSpawns> DoorSpawns; 
	
	void SpawnBarricades(); 
	
	void FindDoorSpawn(); 

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;
	
	void SpawnDoor(const FName& SocketName, const FTransform& DoorSpawnLocation); 
	
	void RotateDoor(AActor& Door); 
	
	void AddDoorSocketsToStruct(TArray<FName> Sockets); 



public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

};
