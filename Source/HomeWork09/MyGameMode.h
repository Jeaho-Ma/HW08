#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "MyGameMode.generated.h"

// 웨이브 정보를 담을 구조체
USTRUCT(BlueprintType)
struct FWaveInfo
{
    GENERATED_BODY()

    UPROPERTY(EditAnywhere, BlueprintReadWrite)
    int32 TimeLimit; // 이 웨이브의 제한 시간

    UPROPERTY(EditAnywhere, BlueprintReadWrite)
    int32 SpawnCount; // 이 웨이브의 아이템 스폰 횟수
};

UCLASS()
class HOMEWORK09_API AMyGameMode : public AGameModeBase
{
    GENERATED_BODY()

public:
    AMyGameMode();

protected:
    virtual void BeginPlay() override;

public:
    // 에디터에서 웨이브 1, 2, 3의 난이도를 직접 세팅할 수 있는 배열
    UPROPERTY(EditDefaultsOnly, Category = "Wave Settings")
    TArray<FWaveInfo> WaveLevels;

    // UI 버튼에서 호출할 기능들
    UFUNCTION(BlueprintCallable, Category = "Game Flow")
    void StartGame();

    UFUNCTION(BlueprintCallable, Category = "Game Flow")
    void RestartGame();

    UFUNCTION(BlueprintCallable, Category = "Game Flow")
    void GoToNextLevel(FName NextLevelName);

private:
    int32 CurrentWaveIndex;
    FTimerHandle WaveTimerHandle;

    void StartWave();
    void UpdateWaveTimer();
    void EndWave();
};