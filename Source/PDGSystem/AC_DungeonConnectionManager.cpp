// Fill out your copyright notice in the Description page of Project Settings.


#include "AC_DungeonConnectionManager.h"
#include <Components/SceneComponent.h>

#include "PDGSDungeonRoomMaster.h"

// Sets default values for this component's properties
UAC_DungeonConnectionManager::UAC_DungeonConnectionManager()
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
	// off to improve performance if you don't need them.
	PrimaryComponentTick.bCanEverTick = true;

	// ...
}


// Called when the game starts
void UAC_DungeonConnectionManager::BeginPlay()
{
	Super::BeginPlay();

	// ...
	if (APDGSDungeonRoomMaster* ComponentOwner = Cast<APDGSDungeonRoomMaster>(GetOwner()))
	{
		ComponentOwner->GetComponents<USceneComponent>(ConnectionPoints); 
	}
}


// Called every frame
void UAC_DungeonConnectionManager::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	// ...
}

