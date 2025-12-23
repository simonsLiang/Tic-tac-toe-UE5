// TicTacToeHUD.h
#pragma once

#include "CoreMinimal.h"
#include "GameFramework/HUD.h"
#include "TicTacToeTypes.h"
#include "TicTacToeWidget.h"
#include "TicTacToeHUD.generated.h"

// 前向声明
class UTicTacToeWidget;

/**
 * 井字棋HUD
 * 管理游戏UI
 */
UCLASS()
class JINGZIQI_API ATicTacToeHUD : public AHUD
{
    GENERATED_BODY()

public:
    ATicTacToeHUD();

    // 初始化UI
    UFUNCTION(BlueprintCallable, Category = "TicTacToe|UI")
    void InitializeUI();

    // 更新棋盘显示
    UFUNCTION(BlueprintCallable, Category = "TicTacToe|UI")
    void UpdateBoardDisplay();

    // 显示游戏结果
    UFUNCTION(BlueprintCallable, Category = "TicTacToe|UI")
    void ShowGameResult(EGameResult Result);

    // 更新回合显示
    UFUNCTION(BlueprintCallable, Category = "TicTacToe|UI")
    void UpdateTurnDisplay(bool bIsPlayerTurn);

    // 更新移动计数
    UFUNCTION(BlueprintCallable, Category = "TicTacToe|UI")
    void UpdateMoveCount(int32 Count);

protected:
    virtual void BeginPlay() override;

private:
    // UI控件
    UPROPERTY()
    UTicTacToeWidget* GameWidget = nullptr;

    // UI类引用
    UPROPERTY(EditDefaultsOnly, Category = "UI")
    TSubclassOf<UTicTacToeWidget> GameWidgetClass;
};