// TicTacToeTypes.h
#pragma once

#include "CoreMinimal.h"
#include "TicTacToeTypes.generated.h"

// 棋子类型
UENUM(BlueprintType)
enum class EPieceType : uint8
{
    None    UMETA(DisplayName = "空"),
    X       UMETA(DisplayName = "X"),
    O       UMETA(DisplayName = "O")
};

// 游戏结果
UENUM(BlueprintType)
enum class EGameResult : uint8
{
    None        UMETA(DisplayName = "进行中"),
    Player1Win  UMETA(DisplayName = "玩家胜利"),
    AIWin       UMETA(DisplayName = "AI胜利"),
    Draw        UMETA(DisplayName = "平局")
};

// AI难度级别
UENUM(BlueprintType)
enum class EAI_Difficulty : uint8
{
    Easy    UMETA(DisplayName = "简单"),
    Medium  UMETA(DisplayName = "中等"),
    Hard    UMETA(DisplayName = "困难")
};

// 网格位置结构体
USTRUCT(BlueprintType)
struct FGridPosition
{
    GENERATED_BODY()

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Grid")
    int32 X = 0;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Grid")
    int32 Y = 0;

    FGridPosition() = default;
    FGridPosition(int32 InX, int32 InY) : X(InX), Y(InY) {}

    bool operator==(const FGridPosition& Other) const
    {
        return X == Other.X && Y == Other.Y;
    }

    bool operator!=(const FGridPosition& Other) const
    {
        return !(*this == Other);
    }
};