// CellWidget.h
#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "TicTacToeTypes.h"
#include "CellWidget.generated.h"

/**
 * 棋盘格子控件
 */
UCLASS()
class JINGZIQI_API UCellWidget : public UUserWidget
{
    GENERATED_BODY()

public:
    // 设置位置
    UFUNCTION(BlueprintCallable, Category = "TicTacToe|Cell")
    void SetPosition(int32 InX, int32 InY);

    // 更新显示
    UFUNCTION(BlueprintCallable, Category = "TicTacToe|Cell")
    void UpdateDisplay(EPieceType Piece);


    // 获取位置
    UFUNCTION(BlueprintPure, Category = "TicTacToe|Cell")
    FGridPosition GetPosition() const { return FGridPosition(X, Y); }

    DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnCellClickedDelegate, int32, X, int32, Y);
    UPROPERTY(BlueprintAssignable, Category = "TicTacToe|Cell")
    FOnCellClickedDelegate OnClickedDelegate;


    // 蓝图可编辑的声效
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Sound")
    USoundBase* XPlaceSound = nullptr;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Sound")
    USoundBase* OPlaceSound = nullptr;

protected:
    virtual void NativeConstruct() override;

    // 点击事件
    UFUNCTION(BlueprintCallable, Category = "TicTacToe|Cell")
    void OnClicked();

private:
    // 位置
    int32 X = 0;
    int32 Y = 0;

    // 当前棋子
    EPieceType CurrentPiece = EPieceType::None;

    // UI组件绑定
    UPROPERTY(meta = (BindWidget))
    class UButton* CellButton = nullptr;

    UPROPERTY(meta = (BindWidget))
    class UTextBlock* PieceText = nullptr;

};