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

TArray<TSharedPtr<FTransform>> UAC_DungeonConnectionManager::GetConnectionPoints(const UStaticMeshComponent* MeshToCheck)
{
	TArray<FName> SocketNames = MeshToCheck->GetAllSocketNames(); 
	TArray<TSharedPtr<FTransform>> NewConnectionPoints; 
	
	for (const FName& Socket : SocketNames)
	{
		if (Socket.ToString().Contains(TEXT("Connection")))
		{
			FTransform SocketTransform = MeshToCheck->GetSocketTransform(Socket, RTS_World); 
		
			TSharedPtr<FTransform> SocketConnectionPoint = MakeShared<FTransform>(SocketTransform);
			
			NewConnectionPoints.Add(SocketConnectionPoint);
			ConnectionPoints.Add(SocketConnectionPoint);
		
		
			if (!ConnectionPoints.IsEmpty())
			{
				UE_LOG(LogTemp, Warning, TEXT("Connection Point added  %s"), *SocketConnectionPoint->ToString()); 
			}
		}
		
	}
	
	return NewConnectionPoints; 
}

TArray<FName> UAC_DungeonConnectionManager::GetDoorPoints(const UStaticMeshComponent* MeshToCheck)
{
	TArray<FName> SocketNames = MeshToCheck->GetAllSocketNames(); 
	
	for (const FName& Socket : SocketNames)
	{
		if (Socket.ToString().Contains(TEXT("Door")))
		{
			FTransform SocketTransform = MeshToCheck->GetSocketTransform(Socket, RTS_World); 
		
			TSharedPtr<FTransform> SocketConnectionPoint = MakeShared<FTransform>(SocketTransform);
		
			DoorPointsTransforms.Add(SocketConnectionPoint);
		
		
			if (!DoorPointsTransforms.IsEmpty())
			{
				UE_LOG(LogTemp, Warning, TEXT("Connection Point added  %s"), *SocketConnectionPoint->ToString()); 
			}
		}
		
	}
	
	return SocketNames; 
}

void UAC_DungeonConnectionManager::ClearConnectionPoints()
{
	ConnectionPoints.Empty();
}

void UAC_DungeonConnectionManager::AddUsedConnectionPoint(const TSharedPtr<FTransform>& UsedConnectionPoint)
{
	if (!UsedConnectionPoint.IsValid())
	{
		return; 
	}

	if (CheckForUsedConnection(UsedConnectionPoint))
	{
		return; 
	}
	UsedConnectionPoints.Add(UsedConnectionPoint);
	
}

void UAC_DungeonConnectionManager::AddUnusedConnectionPoint(const TSharedPtr<FTransform>& UnusedConnectionPoint)
{
	
	UnusedConnectionPoints.Add(UnusedConnectionPoint);
}

bool UAC_DungeonConnectionManager::CheckForUsedConnection(const TSharedPtr<FTransform>& ConnectionPointToCheck)
{
	for (const TSharedPtr<FTransform>& ConnectionPoint : UsedConnectionPoints)
	{
		if (ConnectionPoint->Equals(*ConnectionPointToCheck, .10f))
		{
			return true; 
		}
	}
	return false; 
}




// Called every frame
void UAC_DungeonConnectionManager::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	// ...
}

