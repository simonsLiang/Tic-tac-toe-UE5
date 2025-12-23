// TicTacToeAI.h
#pragma once

#include "CoreMinimal.h"
#include "TicTacToeTypes.h"
#include "TicTacToeAI.generated.h"

using FPieceRow = TArray<EPieceType>;
/**
 * AI基类
 * 提供不同难度的AI实现
 */
UCLASS(Blueprintable)
class JINGZIQI_API UTicTacToeAI : public UObject
{
    GENERATED_BODY()

public:
    UTicTacToeAI();
    // 1. 先为内部类型定义别名
    
    
    // 计算最佳移动
    //UFUNCTION(BlueprintCallable, Category = "TicTacToe|AI")
    FGridPosition CalculateBestMove(
        const TArray<TArray<EPieceType>>& Board,
        EPieceType AIPiece,
        EPieceType PlayerPiece,
        int32 BoardSize,
        int32 WinCondition = 3,
        bool bAllowDiagonal = true
    );

    // 设置难度
    UFUNCTION(BlueprintCallable, Category = "TicTacToe|AI")
    void SetDifficulty(EAI_Difficulty Difficulty);

    // 获取当前难度
    UFUNCTION(BlueprintPure, Category = "TicTacToe|AI")
    EAI_Difficulty GetDifficulty() const { return CurrentDifficulty; }

protected:
    // 不同难度的实现
    FGridPosition EasyAI(const TArray<TArray<EPieceType>>& Board, int32 BoardSize);
    FGridPosition MediumAI(const TArray<TArray<EPieceType>>& Board, int32 BoardSize, EPieceType AIPiece, EPieceType PlayerPiece);
    FGridPosition HardAI(const TArray<TArray<EPieceType>>& Board, int32 BoardSize, EPieceType AIPiece, EPieceType PlayerPiece);

    // Minimax算法
    int32 Minimax(
        TArray<TArray<EPieceType>>& Board,
        int32 Depth,
        bool bIsMaximizing,
        EPieceType AIPiece,
        EPieceType PlayerPiece,
        int32 Alpha = -1000,
        int32 Beta = 1000
    );

    // 评估棋盘状态
    int32 EvaluateBoard(const TArray<TArray<EPieceType>>& Board, EPieceType AIPiece, EPieceType PlayerPiece) const;

    // 检查是否有立即获胜的机会
    bool CheckImmediateWin(TArray<TArray<EPieceType>>& Board, EPieceType Piece, FGridPosition& OutPosition) const;
    bool CheckImmediateBlock(TArray<TArray<EPieceType>>& Board, EPieceType OpponentPiece, FGridPosition& OutPosition) const;

    // 辅助方法
    TArray<FGridPosition> GetValidMoves(const TArray<TArray<EPieceType>>& Board, int32 BoardSize) const;
    bool CheckLineWin(const TArray<TArray<EPieceType>>& Board, int32 StartX, int32 StartY, int32 DeltaX, int32 DeltaY, EPieceType Piece) const;

private:
    EAI_Difficulty CurrentDifficulty = EAI_Difficulty::Medium;
    int32 BoardSizeCache = 3;

    // 搜索深度
    int32 EasyDepth = 2;
    int32 MediumDepth = 4;
    int32 HardDepth = 6;
};