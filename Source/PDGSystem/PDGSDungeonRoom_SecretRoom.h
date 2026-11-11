// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "PDGSDungeonRoomMaster.h"
#include "PDGSDungeonRoom_SecretRoom.generated.h"

/**
 * 
 */
UCLASS()
class PDGSYSTEM_API APDGSDungeonRoom_SecretRoom : public APDGSDungeonRoomMaster
{
	GENERATED_BODY()
	
public:
	
	APDGSDungeonRoom_SecretRoom();
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TObjectPtr<UStaticMeshComponent> SecretDoorMesh; 
	
	UPROPERTY(EditAnyhwhere, BlueprintReadWrite)
	TObjectPtr<UStaticMeshComponent> LootChest1; 
	
	UPROPERTY(EditAnyhwhere, BlueprintReadWrite)
	TObjectPtr<UStaticMeshComponent> LootChest2;
	
};
