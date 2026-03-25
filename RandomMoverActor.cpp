#include "RandomMoverActor.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/Engine.h"

ARandomMoverActor::ARandomMoverActor()
{
    PrimaryActorTick.bCanEverTick = false;

    MeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("MeshComponent"));
    RootComponent = MeshComponent;

    StartLocation = FVector(0.f, 50.f, 0.f);
    TotalDistance = 0.f;
    EventCount = 0;
}

void ARandomMoverActor::BeginPlay()
{
    Super::BeginPlay();

    // 시작 위치 고정
    SetActorLocation(StartLocation);

    for (int32 Step = 1; Step <= 10; Step++)
    {
        FVector PreviousLocation = GetActorLocation();

        // 랜덤 이동 거리
        float RandomDistance = FMath::RandRange(100.f, 300.f);
        Move(RandomDistance);

        // 이동 거리 누적
        FVector CurrentLocation = GetActorLocation();
        TotalDistance += FVector::Dist(PreviousLocation, CurrentLocation);

        // 랜덤 회전 각도
        float RandomAngle = FMath::RandRange(30.f, 90.f);
        Turn(RandomAngle);

        // 이동 로그 출력
        PrintLocationLog(Step);

        // 50% 확률 이벤트
        if (FMath::RandRange(0, 1) == 1)
        {
            TriggerEvent();
        }
    }

    PrintFinalReport();
}

void ARandomMoverActor::Move(float Distance)
{
    FVector CurrentLocation = GetActorLocation();
    FVector ForwardVector = GetActorForwardVector();

    FVector NewLocation = CurrentLocation + (ForwardVector * Distance);
    SetActorLocation(NewLocation);
}

void ARandomMoverActor::Turn(float Angle)
{
    FRotator CurrentRotation = GetActorRotation();
    CurrentRotation.Yaw += Angle;
    SetActorRotation(CurrentRotation);
}

void ARandomMoverActor::TriggerEvent()
{
    EventCount++;

    if (GEngine)
    {
        GEngine->AddOnScreenDebugMessage(
            -1,
            2.f,
            FColor::Yellow,
            TEXT("이벤트 발생!")
        );
    }
}

void ARandomMoverActor::PrintLocationLog(int32 Step)
{
    FVector CurrentLocation = GetActorLocation();

    FString Message = FString::Printf(
        TEXT("%d번째 이동 | 현재 좌표: X=%.1f Y=%.1f Z=%.1f"),
        Step,
        CurrentLocation.X,
        CurrentLocation.Y,
        CurrentLocation.Z
    );

    if (GEngine)
    {
        GEngine->AddOnScreenDebugMessage(
            -1,
            3.f,
            FColor::Green,
            Message
        );
    }
}

void ARandomMoverActor::PrintFinalReport()
{
    FString FinalMessage = FString::Printf(
        TEXT("이동 종료 | 총 이동 거리: %.1f | 총 이벤트 발생 횟수: %d"),
        TotalDistance,
        EventCount
    );

    if (GEngine)
    {
        GEngine->AddOnScreenDebugMessage(
            -1,
            5.f,
            FColor::Cyan,
            FinalMessage
        );
    }
}