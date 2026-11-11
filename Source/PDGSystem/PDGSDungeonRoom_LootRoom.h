// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "PDGSDungeonRoomMaster.h"
#include "PDGSDungeonRoom_LootRoom.generated.h"

/**
 * 
 */
UCLASS()
class PDGSYSTEM_API APDGSDungeonRoom_LootRoom : public APDGSDungeonRoomMaster
{
	GENERATED_BODY()
	
public:
	
	APDGSDungeonRoom_LootRoom();
	
	UPROPERTY(EditAnyhwhere, BlueprintReadWrite)
	TObjectPtr<UStaticMeshComponent> LootChest1; 
	
	UPROPERTY(EditAnyhwhere, BlueprintReadWrite)
	TObjectPtr<UStaticMeshComponent> LootChest2;
	
};
