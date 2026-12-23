// Fill out your copyright notice in the Description page of Project Settings.


#include "RogueExplosiveBarrel.h"

#include "NiagaraComponent.h"
#include "NiagaraFunctionLibrary.h"
#include "ActionRoguelike/Projectiles/RogueProjectileMagic.h"
#include "Components/AudioComponent.h"
#include "Engine/DamageEvents.h"
#include "Kismet/GameplayStatics.h"
#include "PhysicsEngine/RadialForceComponent.h"


// Sets default values
ARogueExplosiveBarrel::ARogueExplosiveBarrel()
{
	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	BarrelMeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("StaticMeshComp"));

	RadialForceComponent = CreateDefaultSubobject<URadialForceComponent>(TEXT("RadialForceComp"));
	RadialForceComponent->SetupAttachment(BarrelMeshComponent);

	LoopedNiagaraComponent = CreateDefaultSubobject<UNiagaraComponent>(TEXT("LoopedNiagaraComp"));
	LoopedNiagaraComponent->SetupAttachment(BarrelMeshComponent);

	LoopedAudioComponent = CreateDefaultSubobject<UAudioComponent>(TEXT("LoopedAudioComp"));
	LoopedAudioComponent->SetupAttachment(BarrelMeshComponent);

}

void ARogueExplosiveBarrel::PostInitializeComponents()
{
	Super::PostInitializeComponents();
	BarrelMeshComponent->OnComponentHit.AddDynamic(this, &ARogueExplosiveBarrel::OnReceivedDamage);

}

void ARogueExplosiveBarrel::OnReceivedDamage(UPrimitiveComponent* HitComponent, AActor* OtherActor,
	UPrimitiveComponent* OtherComp, FVector NormalImpulse, const FHitResult& Hit)
{
	if (OtherActor->IsA(ARogueProjectileMagic::StaticClass()))
	{
		FTimerHandle ExplosionTimeHandle;
		const float ExplosionDelayTime = 3.0f;
		FVector HitFromDirection = GetActorRotation().Vector();
		FPointDamageEvent PointDamageEvent(20.0f, Hit, HitFromDirection, DmgTypeClass);
		float DamagedReceived = ARogueExplosiveBarrel::TakeDamage(20.0f, PointDamageEvent, GetInstigatorController(), OtherActor);
		if (DamagedReceived)
		{
			LoopedNiagaraComponent->Activate();
			LoopedAudioComponent->Activate();
			GetWorldTimerManager().SetTimer(ExplosionTimeHandle, this, &ARogueExplosiveBarrel::OnExplosion, ExplosionDelayTime);
		}
	}

}

void ARogueExplosiveBarrel::OnExplosion()
{
	UNiagaraFunctionLibrary::SpawnSystemAtLocation(this, ExplosionEffect, GetActorLocation());
	UGameplayStatics::PlaySoundAtLocation(this, ExplosionSound, GetActorLocation(), FRotator::ZeroRotator);
	RadialForceComponent->Activate();
	RadialForceComponent->FireImpulse();
	Destroy();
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
