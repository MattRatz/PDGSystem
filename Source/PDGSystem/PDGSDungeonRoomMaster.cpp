// Fill out your copyright notice in the Description page of Project Settings.


#include "PDGSDungeonRoomMaster.h"
#include "AC_DungeonConnectionManager.h"

// Sets default values
APDGSDungeonRoomMaster::APDGSDungeonRoomMaster()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
	
	DungeonRoomMesh = CreateDefaultSubobject<UStaticMeshComponent>("DungeonRoomMesh"); 
	SetRootComponent(DungeonRoomMesh); 
	
	AC_DungeonConnectionManager = CreateDefaultSubobject<UAC_DungeonConnectionManager>("AC_DungeonConnectionManager");

}

// Called when the game starts or when spawned
void APDGSDungeonRoomMaster::BeginPlay()
{
	Super::BeginPlay();
	
}

// Called every frame
void APDGSDungeonRoomMaster::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

