// TicTacToeGameState.h
#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameStateBase.h"
#include "TicTacToeTypes.h"
#include "TicTacToeGameState.generated.h"

// 声明前置
class UTicTacToeAI;

/**
 * 井字棋游戏状态
 * 管理游戏数据和状态同步
 */
UCLASS()
class JINGZIQI_API ATicTacToeGameState : public AGameStateBase
{
    GENERATED_BODY()

public:
    ATicTacToeGameState();

    // 初始化游戏
    UFUNCTION(BlueprintCallable, Category = "TicTacToe|Game")
    void InitializeGame(int32 InBoardSize = 3, EAI_Difficulty Difficulty = EAI_Difficulty::Medium);

    // 玩家移动
    UFUNCTION(BlueprintCallable, Category = "TicTacToe|Game")
    bool PlayerMove(int32 X, int32 Y, EGameResult& OutResult);

    // AI移动
    UFUNCTION(BlueprintCallable, Category = "TicTacToe|Game")
    bool AIMove(FGridPosition& OutPosition, EGameResult& OutResult);

    // 悔棋
    UFUNCTION(BlueprintCallable, Category = "TicTacToe|Game")
    bool UndoMove();

    // 获取游戏数据
    UFUNCTION(BlueprintPure, Category = "TicTacToe|Game")
    EPieceType GetPieceAt(int32 X, int32 Y) const;

    UFUNCTION(BlueprintPure, Category = "TicTacToe|Game")
    bool IsPlayerTurn() const { return bIsPlayerTurn; }

    UFUNCTION(BlueprintPure, Category = "TicTacToe|Game")
    EGameResult GetGameResult() const { return GameResult; }

    UFUNCTION(BlueprintPure, Category = "TicTacToe|Game")
    int32 GetBoardSize() const { return BoardSize; }

    UFUNCTION(BlueprintPure, Category = "TicTacToe|Game")
    TArray<FGridPosition> GetWinningLine() const { return WinningLine; }

    UFUNCTION(BlueprintPure, Category = "TicTacToe|Game")
    int32 GetMoveCount() const { return MoveHistory.Num(); }

    UFUNCTION(BlueprintCallable, Category = "TicTacToe|Game")
    void ResetGame();

    // 设置AI难度
    UFUNCTION(BlueprintCallable, Category = "TicTacToe|AI")
    void SetAIDifficulty(EAI_Difficulty Difficulty);

protected:
    // 游戏状态
    UPROPERTY(ReplicatedUsing = OnRep_BoardState)
    TArray<EPieceType> BoardState;  // 棋盘状态

    UPROPERTY(Replicated)
    EGameResult GameResult = EGameResult::None;

    UPROPERTY(Replicated)
    bool bIsPlayerTurn = true;  // true=玩家回合, false=AI回合

    UPROPERTY(Replicated)
    int32 BoardSize = 3;

    // AI系统
    UPROPERTY()
    UTicTacToeAI* AI = nullptr;
    // 移动记录结构
    struct FMoveRecord
    {
        FGridPosition Position;
        EPieceType Piece;
        float Timestamp;

        FMoveRecord() = default;
        FMoveRecord(const FGridPosition& Pos, EPieceType InPiece)
            : Position(Pos), Piece(InPiece), Timestamp(FPlatformTime::Seconds()) {}
    };

    // 移动历史
    TArray<FMoveRecord> MoveHistory;
    TArray<FGridPosition> WinningLine;

    // 网络同步回调
    UFUNCTION()
    void OnRep_BoardState();

    // 内部辅助方法
    bool MakeMove(int32 X, int32 Y, EPieceType Piece, EGameResult& OutResult);
    EGameResult CheckGameResult() const;
    bool CheckLine(int32 StartX, int32 StartY, int32 DeltaX, int32 DeltaY, EPieceType& OutWinner) const;
    bool CheckForDraw() const;
    bool IsPositionValid(int32 X, int32 Y) const;
    bool IsPositionEmpty(int32 X, int32 Y) const;

    

    // 网络复制
    virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;
};