// TicTacToeGameMode.cpp
#include "TicTacToeGameMode.h"
#include "TicTacToeGameState.h"
#include "TicTacToeHUD.h"
#include "Kismet/GameplayStatics.h"

ATicTacToeGameMode::ATicTacToeGameMode()
{
    // 设置默认类
    GameStateClass = ATicTacToeGameState::StaticClass();
    HUDClass = ATicTacToeHUD::StaticClass();
    PlayerControllerClass = APlayerController::StaticClass();
}

void ATicTacToeGameMode::BeginPlay()
{
    Super::BeginPlay();

    // 开始新游戏
    StartNewGame(DefaultBoardSize, EAI_Difficulty::Medium);
}

void ATicTacToeGameMode::StartNewGame(int32 BoardSize, EAI_Difficulty Difficulty)
{
    ATicTacToeGameState* GameStateX = GetTicTacToeGameState();
    if (GameStateX)
    {
        GameStateX->InitializeGame(BoardSize, Difficulty);
        UpdateUI();
    }
}

void ATicTacToeGameMode::HandleCellClick(int32 X, int32 Y)
{
    ATicTacToeGameState* GameStateX = GetTicTacToeGameState();
    if (!GameState)
    {
        return;
    }

    // 如果游戏已结束，忽略点击
    if (GameStateX->GetGameResult() != EGameResult::None)
    {
        return;
    }

    // 如果不是玩家回合，忽略点击
    if (!GameStateX->IsPlayerTurn())
    {
        return;
    }

    // 处理玩家移动
    EGameResult Result;
    if (GameStateX->PlayerMove(X, Y, Result))
    {
        UpdateUI();

        // 如果游戏结束，显示结果
        if (Result != EGameResult::None)
        {
            ATicTacToeHUD* HUD = GetTicTacToeHUD();
            if (HUD)
            {
                HUD->ShowGameResult(Result);
            }
        }
    }
}

void ATicTacToeGameMode::ResetGame()
{
    ATicTacToeGameState* GameStateX = GetTicTacToeGameState();
    if (GameState)
    {
        GameStateX->ResetGame();
        UpdateUI();
    }
}

void ATicTacToeGameMode::UndoMove()
{
    ATicTacToeGameState* GameStateX = GetTicTacToeGameState();
    if (GameState && GameStateX->UndoMove())
    {
        UpdateUI();
    }
}

void ATicTacToeGameMode::SetAIDifficulty(EAI_Difficulty Difficulty)
{
    ATicTacToeGameState* GameStateX = GetTicTacToeGameState();
    if (GameStateX)
    {
        GameStateX->SetAIDifficulty(Difficulty);
    }
}

ATicTacToeGameState* ATicTacToeGameMode::GetTicTacToeGameState() const
{
    return Cast<ATicTacToeGameState>(GameState);
}

ATicTacToeHUD* ATicTacToeGameMode::GetTicTacToeHUD() const
{
    APlayerController* PC = UGameplayStatics::GetPlayerController(this, 0);
    if (PC)
    {
        return Cast<ATicTacToeHUD>(PC->GetHUD());
    }
    return nullptr;
}

void ATicTacToeGameMode::UpdateUI()
{
    ATicTacToeHUD* HUD = GetTicTacToeHUD();
    ATicTacToeGameState* GameStateX = GetTicTacToeGameState();

    if (HUD && GameStateX)
    {
        HUD->UpdateBoardDisplay();
        HUD->UpdateTurnDisplay(GameStateX->IsPlayerTurn());
        HUD->UpdateMoveCount(GameStateX->GetMoveCount());
    }
}