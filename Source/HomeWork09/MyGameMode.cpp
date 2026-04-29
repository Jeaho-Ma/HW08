#include "MyGameMode.h"
#include "MyGameState.h"
#include "Kismet/GameplayStatics.h"

AMyGameMode::AMyGameMode()
{
    WaveLevels.Add({ 60, 3 });
    WaveLevels.Add({ 45, 2 });
    WaveLevels.Add({ 30, 1 });
}

void AMyGameMode::BeginPlay()
{
    Super::BeginPlay();
    CurrentWaveIndex = 0;
    StartWave();
}

void AMyGameMode::StartWave()
{
    if (WaveLevels.IsValidIndex(CurrentWaveIndex))
    {
        AMyGameState* GS = GetGameState<AMyGameState>();
        if (GS)
        {
            GS->CurrentWave = CurrentWaveIndex + 1;
            GS->TimeLeft = WaveLevels[CurrentWaveIndex].TimeLimit;

            FString WaveMessage = FString::Printf(TEXT("Wave %d Start!"), GS->CurrentWave);
            GEngine->AddOnScreenDebugMessage(-1, 5.f, FColor::Yellow, WaveMessage);
            UE_LOG(LogTemp, Warning, TEXT("%s"), *WaveMessage);

            GetWorldTimerManager().SetTimer(WaveTimerHandle, this, &AMyGameMode::UpdateWaveTimer, 1.0f, true);
        }
    }
}

void AMyGameMode::UpdateWaveTimer()
{
    AMyGameState* GS = GetGameState<AMyGameState>();
    if (GS)
    {
        GS->TimeLeft--;

        if (GS->TimeLeft <= 0)
        {
            EndWave();
        }
    }
}

void AMyGameMode::EndWave()
{
    GetWorldTimerManager().ClearTimer(WaveTimerHandle);
    CurrentWaveIndex++;

    if (CurrentWaveIndex < WaveLevels.Num())
    {
        StartWave();
    }
    else
    {
        GEngine->AddOnScreenDebugMessage(-1, 5.f, FColor::Green, TEXT("Level Clear!"));
    }
}

void AMyGameMode::GoToNextLevel(FName NextLevelName)
{
    UGameplayStatics::OpenLevel(this, NextLevelName);
}

void AMyGameMode::RestartGame()
{
    UGameplayStatics::OpenLevel(this, FName(*GetWorld()->GetName()));
}

void AMyGameMode::StartGame()
{
    // Start Game Logic
    // UGameplayStatics::OpenLevel(this, FName("Level1"));
}