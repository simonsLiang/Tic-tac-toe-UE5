// TicTacToeAI.cpp
#include "TicTacToeAI.h"

UTicTacToeAI::UTicTacToeAI()
{
    // 默认中等难度
    CurrentDifficulty = EAI_Difficulty::Medium;
}

FGridPosition UTicTacToeAI::CalculateBestMove(
    const TArray<TArray<EPieceType>>& Board,
    EPieceType AIPiece,
    EPieceType PlayerPiece,
    int32 BoardSize,
    int32 WinCondition,
    bool bAllowDiagonal)
{
    BoardSizeCache = BoardSize;

    switch (CurrentDifficulty)
    {
    case EAI_Difficulty::Easy:
        return EasyAI(Board, BoardSize);

    case EAI_Difficulty::Medium:
        return MediumAI(Board, BoardSize, AIPiece, PlayerPiece);

    case EAI_Difficulty::Hard:
        return HardAI(Board, BoardSize, AIPiece, PlayerPiece);

    default:
        return EasyAI(Board, BoardSize);
    }
}

void UTicTacToeAI::SetDifficulty(EAI_Difficulty Difficulty)
{
    CurrentDifficulty = Difficulty;
    UE_LOG(LogTemp, Log, TEXT("AI难度设置为: %d"), (int32)Difficulty);
}

FGridPosition UTicTacToeAI::EasyAI(const TArray<TArray<EPieceType>>& Board, int32 BoardSize)
{
    // 简单AI：随机选择一个空位
    TArray<FGridPosition> ValidMoves = GetValidMoves(Board, BoardSize);

    if (ValidMoves.Num() > 0)
    {
        int32 RandomIndex = FMath::RandRange(0, ValidMoves.Num() - 1);
        return ValidMoves[RandomIndex];
    }

    return FGridPosition(-1, -1);
}

FGridPosition UTicTacToeAI::MediumAI(const TArray<TArray<EPieceType>>& Board, int32 BoardSize, EPieceType AIPiece, EPieceType PlayerPiece)
{
    // 中等AI：检查立即获胜/阻止，否则随机
    TArray<TArray<EPieceType>> TempBoard = Board;
    FGridPosition BestMove(-1, -1);

    // 1. 检查AI是否能立即获胜
    if (CheckImmediateWin(TempBoard, AIPiece, BestMove))
    {
        return BestMove;
    }

    // 2. 检查是否需要阻止玩家获胜
    if (CheckImmediateBlock(TempBoard, PlayerPiece, BestMove))
    {
        return BestMove;
    }

    // 3. 随机选择
    return EasyAI(Board, BoardSize);
}

FGridPosition UTicTacToeAI::HardAI(const TArray<TArray<EPieceType>>& Board, int32 BoardSize, EPieceType AIPiece, EPieceType PlayerPiece)
{
    // 困难AI：使用Minimax算法
    TArray<FGridPosition> ValidMoves = GetValidMoves(Board, BoardSize);

    if (ValidMoves.Num() == 0)
    {
        return FGridPosition(-1, -1);
    }

    // 如果是开局，可以随机选择一个位置以减少计算
    if (ValidMoves.Num() >= 8)
    {
        int32 RandomIndex = FMath::RandRange(0, ValidMoves.Num() - 1);
        return ValidMoves[RandomIndex];
    }

    int32 BestScore = -10000;
    FGridPosition BestMove = ValidMoves[0];

    for (const FGridPosition& Move : ValidMoves)
    {
        TArray<TArray<EPieceType>> NewBoard = Board;
        NewBoard[Move.Y][Move.X] = AIPiece;

        int32 Score = Minimax(NewBoard, HardDepth, false, AIPiece, PlayerPiece);

        if (Score > BestScore)
        {
            BestScore = Score;
            BestMove = Move;
        }
    }

    return BestMove;
}

int32 UTicTacToeAI::Minimax(
    TArray<TArray<EPieceType>>& Board,
    int32 Depth,
    bool bIsMaximizing,
    EPieceType AIPiece,
    EPieceType PlayerPiece,
    int32 Alpha,
    int32 Beta)
{
    // 评估终端状态
    int32 Score = EvaluateBoard(Board, AIPiece, PlayerPiece);

    // AI获胜
    if (Score >= 1000)
    {
        return Score - Depth;  // 深度优先
    }

    // 玩家获胜
    if (Score <= -1000)
    {
        return Score + Depth;  // 深度优先
    }

    // 平局或达到最大深度
    TArray<FGridPosition> ValidMoves = GetValidMoves(Board, BoardSizeCache);
    if (ValidMoves.Num() == 0 || Depth == 0)
    {
        return Score;
    }

    if (bIsMaximizing)  // AI回合
    {
        int32 BestScore = -10000;

        for (const FGridPosition& Move : ValidMoves)
        {
            TArray<TArray<EPieceType>> NewBoard = Board;
            NewBoard[Move.Y][Move.X] = AIPiece;

            int32 CurrentScore = Minimax(NewBoard, Depth - 1, false, AIPiece, PlayerPiece, Alpha, Beta);

            BestScore = FMath::Max(BestScore, CurrentScore);
            Alpha = FMath::Max(Alpha, BestScore);

            if (Beta <= Alpha)
            {
                break;  // Alpha-Beta剪枝
            }
        }

        return BestScore;
    }
    else  // 玩家回合
    {
        int32 BestScore = 10000;

        for (const FGridPosition& Move : ValidMoves)
        {
            TArray<TArray<EPieceType>> NewBoard = Board;
            NewBoard[Move.Y][Move.X] = PlayerPiece;

            int32 CurrentScore = Minimax(NewBoard, Depth - 1, true, AIPiece, PlayerPiece, Alpha, Beta);

            BestScore = FMath::Min(BestScore, CurrentScore);
            Beta = FMath::Min(Beta, BestScore);

            if (Beta <= Alpha)
            {
                break;  // Alpha-Beta剪枝
            }
        }

        return BestScore;
    }
}

int32 UTicTacToeAI::EvaluateBoard(const TArray<TArray<EPieceType>>& Board, EPieceType AIPiece, EPieceType PlayerPiece) const
{
    int32 Score = 0;

    // 检查所有可能的3子连线
    for (int32 Y = 0; Y < BoardSizeCache; Y++)
    {
        for (int32 X = 0; X < BoardSizeCache; X++)
        {
            // 水平方向
            if (X <= BoardSizeCache - 3)
            {
                int32 AI_Count = 0;
                int32 Player_Count = 0;

                for (int32 i = 0; i < 3; i++)
                {
                    EPieceType Piece = Board[Y][X + i];
                    if (Piece == AIPiece) AI_Count++;
                    else if (Piece == PlayerPiece) Player_Count++;
                }

                if (AI_Count == 3) return 1000;  // AI获胜
                if (Player_Count == 3) return -1000;  // 玩家获胜
                if (AI_Count == 2 && Player_Count == 0) Score += 10;
                if (AI_Count == 1 && Player_Count == 0) Score += 1;
                if (Player_Count == 2 && AI_Count == 0) Score -= 10;
                if (Player_Count == 1 && AI_Count == 0) Score -= 1;
            }

            // 垂直方向
            if (Y <= BoardSizeCache - 3)
            {
                int32 AI_Count = 0;
                int32 Player_Count = 0;

                for (int32 i = 0; i < 3; i++)
                {
                    EPieceType Piece = Board[Y + i][X];
                    if (Piece == AIPiece) AI_Count++;
                    else if (Piece == PlayerPiece) Player_Count++;
                }

                if (AI_Count == 3) return 1000;
                if (Player_Count == 3) return -1000;
                if (AI_Count == 2 && Player_Count == 0) Score += 10;
                if (AI_Count == 1 && Player_Count == 0) Score += 1;
                if (Player_Count == 2 && AI_Count == 0) Score -= 10;
                if (Player_Count == 1 && AI_Count == 0) Score -= 1;
            }

            // 对角线（左上到右下）
            if (X <= BoardSizeCache - 3 && Y <= BoardSizeCache - 3)
            {
                int32 AI_Count = 0;
                int32 Player_Count = 0;

                for (int32 i = 0; i < 3; i++)
                {
                    EPieceType Piece = Board[Y + i][X + i];
                    if (Piece == AIPiece) AI_Count++;
                    else if (Piece == PlayerPiece) Player_Count++;
                }

                if (AI_Count == 3) return 1000;
                if (Player_Count == 3) return -1000;
                if (AI_Count == 2 && Player_Count == 0) Score += 10;
                if (AI_Count == 1 && Player_Count == 0) Score += 1;
                if (Player_Count == 2 && AI_Count == 0) Score -= 10;
                if (Player_Count == 1 && AI_Count == 0) Score -= 1;
            }

            // 对角线（右上到左下）
            if (X >= 2 && Y <= BoardSizeCache - 3)
            {
                int32 AI_Count = 0;
                int32 Player_Count = 0;

                for (int32 i = 0; i < 3; i++)
                {
                    EPieceType Piece = Board[Y + i][X - i];
                    if (Piece == AIPiece) AI_Count++;
                    else if (Piece == PlayerPiece) Player_Count++;
                }

                if (AI_Count == 3) return 1000;
                if (Player_Count == 3) return -1000;
                if (AI_Count == 2 && Player_Count == 0) Score += 10;
                if (AI_Count == 1 && Player_Count == 0) Score += 1;
                if (Player_Count == 2 && AI_Count == 0) Score -= 10;
                if (Player_Count == 1 && AI_Count == 0) Score -= 1;
            }
        }
    }

    return Score;
}

bool UTicTacToeAI::CheckImmediateWin(TArray<TArray<EPieceType>>& Board, EPieceType Piece, FGridPosition& OutPosition) const
{
    TArray<FGridPosition> ValidMoves = GetValidMoves(Board, BoardSizeCache);

    for (const FGridPosition& Move : ValidMoves)
    {
        TArray<TArray<EPieceType>> TestBoard = Board;
        TestBoard[Move.Y][Move.X] = Piece;

        // 检查是否获胜
        for (int32 Y = 0; Y < BoardSizeCache; Y++)
        {
            for (int32 X = 0; X < BoardSizeCache; X++)
            {
                // 检查所有方向
                if (CheckLineWin(TestBoard, X, Y, 1, 0, Piece) ||
                    CheckLineWin(TestBoard, X, Y, 0, 1, Piece) ||
                    CheckLineWin(TestBoard, X, Y, 1, 1, Piece) ||
                    CheckLineWin(TestBoard, X, Y, -1, 1, Piece))
                {
                    OutPosition = Move;
                    return true;
                }
            }
        }
    }

    return false;
}

bool UTicTacToeAI::CheckImmediateBlock(TArray<TArray<EPieceType>>& Board, EPieceType OpponentPiece, FGridPosition& OutPosition) const
{
    // 检查是否需要阻止对手
    return CheckImmediateWin(Board, OpponentPiece, OutPosition);
}

TArray<FGridPosition> UTicTacToeAI::GetValidMoves(const TArray<TArray<EPieceType>>& Board, int32 BoardSize) const
{
    TArray<FGridPosition> ValidMoves;

    for (int32 Y = 0; Y < BoardSize; Y++)
    {
        for (int32 X = 0; X < BoardSize; X++)
        {
            if (Board[Y][X] == EPieceType::None)
            {
                ValidMoves.Add(FGridPosition(X, Y));
            }
        }
    }

    return ValidMoves;
}

bool UTicTacToeAI::CheckLineWin(const TArray<TArray<EPieceType>>& Board, int32 StartX, int32 StartY, int32 DeltaX, int32 DeltaY, EPieceType Piece) const
{
    for (int32 i = 0; i < 3; i++)
    {
        int32 X = StartX + DeltaX * i;
        int32 Y = StartY + DeltaY * i;

        if (X < 0 || X >= BoardSizeCache || Y < 0 || Y >= BoardSizeCache)
        {
            return false;
        }

        if (Board[Y][X] != Piece)
        {
            return false;
        }
    }

    return true;
}