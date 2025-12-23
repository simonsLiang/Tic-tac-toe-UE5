// TicTacToeHUD.cpp
#include "TicTacToeHUD.h"
#include "Blueprint/UserWidget.h"
#include "Kismet/GameplayStatics.h"
#include "TicTacToeGameMode.h"
#include "TicTacToeGameState.h"

ATicTacToeHUD::ATicTacToeHUD()
{
    // 构造函数
}

void ATicTacToeHUD::BeginPlay()
{
    Super::BeginPlay();

    // 初始化UI
    InitializeUI();
}

void ATicTacToeHUD::InitializeUI()
{
    // 检查是否设置了UI类
    if (!GameWidgetClass)
    {
        UE_LOG(LogTemp, Warning, TEXT("GameWidgetClass未设置，请在蓝图或编辑器中设置"));
        return;
    }

    // 获取玩家控制器
    APlayerController* PlayerController = UGameplayStatics::GetPlayerController(GetWorld(), 0);
    if (!PlayerController)
    {
        //UE_LOG(LogTemp, Error, TEXT("无法获取玩家控制器"));
        return;
    }

    // 创建UI控件
    GameWidget = CreateWidget<UTicTacToeWidget>(PlayerController, GameWidgetClass);
    if (GameWidget)
    {
        // 添加到视图
        GameWidget->AddToViewport();

        // 初始化棋盘
        ATicTacToeGameState* GameState = GetWorld()->GetGameState<ATicTacToeGameState>();
        if (GameState)
        {
            GameWidget->InitializeBoard(GameState->GetBoardSize());
        }

        UE_LOG(LogTemp, Log, TEXT("井字棋UI初始化成功"));
    }
    else
    {
        //UE_LOG(LogTemp, Error, TEXT("创建UI控件失败"));
    }
}

void ATicTacToeHUD::UpdateBoardDisplay()
{
    if (!GameWidget)
    {
        return;
    }

    // 获取游戏状态
    ATicTacToeGameState* GameState = GetWorld()->GetGameState<ATicTacToeGameState>();
    if (!GameState)
    {
        return;
    }

    int32 BoardSize = GameState->GetBoardSize();

    // 更新所有格子显示
    for (int32 Y = 0; Y < BoardSize; Y++)
    {
        for (int32 X = 0; X < BoardSize; X++)
        {
            EPieceType Piece = GameState->GetPieceAt(X, Y);
            GameWidget->UpdateCell(X, Y, Piece);
        }
    }

    // 更新回合显示
    GameWidget->UpdateTurn(GameState->IsPlayerTurn());

    // 更新移动计数
    GameWidget->UpdateMoves(GameState->GetMoveCount());

    GameWidget->ShowResult(GameState->GetGameResult());

}

void ATicTacToeHUD::ShowGameResult(EGameResult Result)
{
    if (!GameWidget)
    {
        return;
    }

    GameWidget->ShowResult(Result);
}

void ATicTacToeHUD::UpdateTurnDisplay(bool bIsPlayerTurn)
{
    if (!GameWidget)
    {
        return;
    }

    GameWidget->UpdateTurn(bIsPlayerTurn);
}

void ATicTacToeHUD::UpdateMoveCount(int32 Count)
{
    if (!GameWidget)
    {
        return;
    }

    GameWidget->UpdateMoves(Count);
}