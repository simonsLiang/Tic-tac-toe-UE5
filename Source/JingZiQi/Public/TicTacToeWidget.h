// TicTacToeWidget.h
#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "TicTacToeTypes.h"
#include "TicTacToeWidget.generated.h"

// 棋盘格子控件
class UCellWidget;

/**
 * 井字棋主UI控件
 */
UCLASS()
class JINGZIQI_API UTicTacToeWidget : public UUserWidget
{
    GENERATED_BODY()

public:
    // 初始化棋盘
    UFUNCTION(BlueprintCallable, Category = "TicTacToe|UI")
    void InitializeBoard(int32 BoardSize);

    // 更新格子显示
    UFUNCTION(BlueprintCallable, Category = "TicTacToe|UI")
    void UpdateCell(int32 X, int32 Y, EPieceType Piece);

    // 显示游戏结果
    UFUNCTION(BlueprintCallable, Category = "TicTacToe|UI")
    void ShowResult(EGameResult Result);

    // 更新回合显示
    UFUNCTION(BlueprintCallable, Category = "TicTacToe|UI")
    void UpdateTurn(bool bIsPlayerTurn);

    // 更新移动计数
    UFUNCTION(BlueprintCallable, Category = "TicTacToe|UI")
    void UpdateMoves(int32 Count);

    // 设置AI难度
    UFUNCTION(BlueprintCallable, Category = "TicTacToe|UI")
    void SetAIDifficulty(EAI_Difficulty Difficulty);

    // 获取当前AI难度
    UFUNCTION(BlueprintPure, Category = "TicTacToe|UI")
    EAI_Difficulty GetAIDifficulty() const { return CurrentDifficulty; }

    // 事件绑定
    UFUNCTION(BlueprintCallable, Category = "TicTacToe|UI")
    void OnCellClicked(int32 X, int32 Y);

    // 按钮事件
    UFUNCTION(BlueprintCallable, Category = "TicTacToe|UI")
    void OnResetClicked();

    UFUNCTION(BlueprintCallable, Category = "TicTacToe|UI")
    void OnUndoClicked();

    UFUNCTION(BlueprintCallable, Category = "TicTacToe|UI")
    void OnDifficultyChanged(FString SelectedItem, ESelectInfo::Type SelectionType);


    // 蓝图可编辑的声效
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Sound")
    USoundBase* WinSound = nullptr;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Sound")
    USoundBase* LoseSound = nullptr;

protected:
    virtual void NativeConstruct() override;

private:

    // UI组件绑定
    UPROPERTY(meta = (BindWidget))
    class UUniformGridPanel* BoardGrid = nullptr;

    UPROPERTY(meta = (BindWidget))
    class UTextBlock* TurnText = nullptr;

    UPROPERTY(meta = (BindWidget))
    class UTextBlock* ResultText = nullptr;

    UPROPERTY(meta = (BindWidget))
    class UTextBlock* MoveCountText = nullptr;

    UPROPERTY(meta = (BindWidget))
    class UComboBoxString* DifficultyComboBox = nullptr;

    UPROPERTY(meta = (BindWidget))
    class UButton* ResetButton = nullptr;

    UPROPERTY(meta = (BindWidget))
    class UButton* UndoButton = nullptr;

    // 格子控件类
    UPROPERTY(EditDefaultsOnly, Category = "UI")
    TSubclassOf<UCellWidget> CellWidgetClass;

    // 格子控件数组
    TArray<UCellWidget*> CellWidgets;
    
    // 当前棋盘大小
    int32 BoardSize = 3;

    // 当前AI难度
    EAI_Difficulty CurrentDifficulty = EAI_Difficulty::Medium;

    // 事件委托
    DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnCellClicked, int32, X, int32, Y);
    UPROPERTY(BlueprintAssignable, Category = "TicTacToe|Events")
    FOnCellClicked OnCellClickedEvent;
};