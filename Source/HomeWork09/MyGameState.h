#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameStateBase.h"
#include "MyGameState.generated.h"

UCLASS()
class HOMEWORK09_API AMyGameState : public AGameStateBase
{
    GENERATED_BODY()

public:
    AMyGameState();

    // UI에서 쉽게 가져다 쓸 수 있도록 BlueprintReadOnly로 설정합니다.
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Status")
    int32 Score;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Status")
    int32 Health;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Status")
    int32 CurrentWave;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Status")
    int32 TimeLeft;

    // 점수 및 체력 변동 함수
    UFUNCTION(BlueprintCallable, Category = "Status")
    void AddScore(int32 Amount);

    UFUNCTION(BlueprintCallable, Category = "Status")
    void AddHealth(int32 Amount);
};