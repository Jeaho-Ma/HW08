#include "MyObstacleItem.h"
#include "Components/SphereComponent.h"
#include "Components/StaticMeshComponent.h"
#include "MyGameState.h" // 체력/점수를 깎기 위해 필요합니다.
#include "Engine/Engine.h"

AMyObstacleItem::AMyObstacleItem()
{
    PrimaryActorTick.bCanEverTick = false;

    // 1. 충돌체 생성 및 크기 설정
    CollisionComp = CreateDefaultSubobject<USphereComponent>(TEXT("CollisionComp"));
    RootComponent = CollisionComp;
    CollisionComp->SetSphereRadius(50.f);

    // 충돌(Overlap) 이벤트가 발생하면 OnSphereOverlap 함수를 실행하라고 연결해 줍니다.
    CollisionComp->OnComponentBeginOverlap.AddDynamic(this, &AMyObstacleItem::OnSphereOverlap);

    // 2. 외형 메시 생성
    MeshComp = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("MeshComp"));
    MeshComp->SetupAttachment(RootComponent);
}

void AMyObstacleItem::OnSphereOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
    // 나 자신(아이템)이 아닌 다른 것(OtherActor)이 부딪혔고, 그게 "Player" 태그를 가졌는지 확인합니다.
    if (OtherActor && OtherActor != this && OtherActor->ActorHasTag("Player"))
    {
        // 현재 게임의 GameState를 가져옵니다.
        AMyGameState* GS = GetWorld()->GetGameState<AMyGameState>();
        if (GS)
        {
            // 점수 50점 감소, 체력 20 감소
            GS->AddScore(-50);
            GS->AddHealth(-20);

            GEngine->AddOnScreenDebugMessage(-1, 3.f, FColor::Red, TEXT("앗! 폭탄을 밟았습니다!"));
        }

        // 역할을 다한 아이템을 맵에서 삭제합니다.
        Destroy();
    }
}