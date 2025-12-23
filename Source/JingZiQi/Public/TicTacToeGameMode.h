// TicTacToeGameMode.h
#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "TicTacToeTypes.h"
#include "TicTacToeGameMode.generated.h"

/**
 * 井字棋游戏模式
 */
UCLASS()
class JINGZIQI_API ATicTacToeGameMode : public AGameModeBase
{
    GENERATED_BODY()

public:
    ATicTacToeGameMode();

    virtual void BeginPlay() override;

    // 开始新游戏
    UFUNCTION(BlueprintCallable, Category = "TicTacToe|Game")
    void StartNewGame(int32 BoardSize = 3, EAI_Difficulty Difficulty = EAI_Difficulty::Medium);

    // 处理格子点击
    UFUNCTION(BlueprintCallable, Category = "TicTacToe|Game")
    void HandleCellClick(int32 X, int32 Y);

    // 重置游戏
    UFUNCTION(BlueprintCallable, Category = "TicTacToe|Game")
    void ResetGame();

    // 悔棋
    UFUNCTION(BlueprintCallable, Category = "TicTacToe|Game")
    void UndoMove();

    // 设置AI难度
    UFUNCTION(BlueprintCallable, Category = "TicTacToe|Game")
    void SetAIDifficulty(EAI_Difficulty Difficulty);

protected:
    // 获取游戏状态
    class ATicTacToeGameState* GetTicTacToeGameState() const;

    // 获取HUD
    class ATicTacToeHUD* GetTicTacToeHUD() const;

    // 更新UI
    void UpdateUI();

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Game Settings",
        meta = (ClampMin = "3", ClampMax = "10"))
    int32 DefaultBoardSize = 3;

};