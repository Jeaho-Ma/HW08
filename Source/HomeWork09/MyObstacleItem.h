#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "MyObstacleItem.generated.h"

class USphereComponent;
class UStaticMeshComponent;

UCLASS()
class HOMEWORK09_API AMyObstacleItem : public AActor
{
    GENERATED_BODY()

public:
    AMyObstacleItem();

protected:
    // 충돌을 감지할 투명한 구형 범위
    UPROPERTY(VisibleAnywhere, Category = "Components")
    USphereComponent* CollisionComp;

    // 눈에 보일 폭탄이나 가시 함정의 외형
    UPROPERTY(VisibleAnywhere, Category = "Components")
    UStaticMeshComponent* MeshComp;

    // 충돌했을 때 실행될 함수 선언
    UFUNCTION()
    void OnSphereOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor,
        UPrimitiveComponent* OtherComp, int32 OtherBodyIndex,
        bool bFromSweep, const FHitResult& SweepResult);
};