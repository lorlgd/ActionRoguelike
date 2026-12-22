// Fill out your copyright notice in the Description page of Project Settings.


#include "RogueExplosiveBarrel.h"

#include "NiagaraComponent.h"
#include "Components/AudioComponent.h"
#include "Engine/DamageEvents.h"



// Sets default values
ARogueExplosiveBarrel::ARogueExplosiveBarrel()
{
	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	BarrelMeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("StaticMeshComp"));

	LoopedNiagaraComponent = CreateDefaultSubobject<UNiagaraComponent>(TEXT("LoopedNiagaraComp"));
	LoopedNiagaraComponent->SetupAttachment(BarrelMeshComponent);

	LoopedAudioComponent = CreateDefaultSubobject<UAudioComponent>(TEXT("LoopedAudioComp"));
	LoopedAudioComponent->SetupAttachment(BarrelMeshComponent);
	BarrelMeshComponent.S

}

void ARogueExplosiveBarrel::onReceivedDamage(float DamageAmount, FDamageEvent const& DamageEvent,
	AController* EventInstigator, AActor* DamageCauser)
{
	BarrelMeshComponent->ReceiveComponentDamage(20.0f, DamageEvent, GetInstigatorController(), DamageCauser);
}

void ARogueExplosiveBarrel::OnExplosion(float Delay)
{
}

// Called when the game starts or when spawned
void ARogueExplosiveBarrel::BeginPlay()
{
	Super::BeginPlay();

}

// Called every frame
void ARogueExplosiveBarrel::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}
