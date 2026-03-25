#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "RandomMoverActor.generated.h"

UCLASS()
class YOURPROJECT_API ARandomMoverActor : public AActor
{
    GENERATED_BODY()

public:
    ARandomMoverActor();

protected:
    virtual void BeginPlay() override;

private:
    void Move(float Distance);
    void Turn(float Angle);
    void TriggerEvent();
    void PrintLocationLog(int32 Step);
    void PrintFinalReport();

private:
    UPROPERTY(VisibleAnywhere)
    UStaticMeshComponent* MeshComponent;

    FVector StartLocation;
    float TotalDistance;
    int32 EventCount;
};