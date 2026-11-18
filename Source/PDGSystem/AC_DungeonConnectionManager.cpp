// Fill out your copyright notice in the Description page of Project Settings.


#include "AC_DungeonConnectionManager.h"
#include <Components/StaticMeshComponent.h>

#include "Engine/StaticMesh.h"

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

}

TArray<FTransform> UAC_DungeonConnectionManager::GetConnectionPoints(const UStaticMeshComponent* MeshToCheck)
{
	TArray<FName> SocketNames = MeshToCheck->GetAllSocketNames(); 
	
	for (const FName& Socket : SocketNames)
	{
		FTransform SocketConnectionPoint = MeshToCheck->GetSocketTransform(Socket, RTS_World); 
		
		ConnectionPoints.Add(SocketConnectionPoint);
		
		if (!ConnectionPoints.IsEmpty())
		{
			UE_LOG(LogTemp, Warning, TEXT("Connection Point added  %s"), *SocketConnectionPoint.ToString()); 
		}
		
	}
	
	return ConnectionPoints; 
}

void UAC_DungeonConnectionManager::ClearConnectionPoints(TArray<FTransform>& ConnectionsToClear)
{
	ConnectionsToClear.Empty();
}

TArray<FTransform> UAC_DungeonConnectionManager::AddUsedConnectionPoint(const FTransform& UsedConnectionPoint)
{
	UsedConnectionPoints.Add(UsedConnectionPoint);
	
	
	return UsedConnectionPoints;
}



// Called every frame
void UAC_DungeonConnectionManager::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	// ...
}

