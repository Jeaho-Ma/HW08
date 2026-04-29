#include "MyGameState.h"

AMyGameState::AMyGameState()
{
    Score = 0;
    Health = 100; // 기본 체력 100
    CurrentWave = 1;
    TimeLeft = 0;
}

void AMyGameState::AddScore(int32 Amount)
{
    Score += Amount;
}

void AMyGameState::AddHealth(int32 Amount)
{
    Health += Amount;
    if (Health <= 0)
    {
        // 체력이 0이 되면 게임 오버 처리 (GameMode 호출)
    }
}