// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "AC_DungeonConnectionManager.generated.h"

class UStaticMeshSocket; 
class APDGSDungeonRoomMaster; 

UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class PDGSYSTEM_API UAC_DungeonConnectionManager : public UActorComponent
{
	GENERATED_BODY()

public:	
	// Sets default values for this component's properties
	UAC_DungeonConnectionManager();
	
	TArray<TSharedPtr<FTransform>> ConnectionPoints; 
	
	TArray<TSharedPtr<FTransform>> UsedConnectionPoints; 
	
	TArray<TSharedPtr<FTransform>> UnusedConnectionPoints; 
	
	TArray<TSharedPtr<FTransform>> DoorPoints; 
	
	TArray<TSharedPtr<FTransform>> BarricadePoints; 

	TArray<TSharedPtr<FTransform>> GetConnectionPoints(const UStaticMeshComponent* MeshToCheck); 
	
	TArray<TSharedPtr<FTransform>> GetDoorPoints(const UStaticMeshComponent* MeshToCheck); 
	
	void ClearConnectionPoints(); 
	
	TArray<TSharedPtr<FTransform>> AddUsedConnectionPoint(const TSharedPtr<FTransform>& UsedConnectionPoint); 
	
	void AddUnusedConnectionPoint(const TSharedPtr<FTransform>& UnusedConnectionPoint); 
	
	bool CheckForUsedConnection(const TSharedPtr<FTransform>& ConnectionPointToCheck);
	
protected:
	// Called when the game starts
	virtual void BeginPlay() override;
	
private:
	


public:	
	// Called every frame
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

		
};
