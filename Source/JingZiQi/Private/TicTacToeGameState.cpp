// TicTacToeGameState.cpp
#include "TicTacToeGameState.h"
#include "TicTacToeAI.h"
#include "Net/UnrealNetwork.h"

ATicTacToeGameState::ATicTacToeGameState()
{
    PrimaryActorTick.bCanEverTick = false;
    bReplicates = true;

    // 创建AI实例
    AI = NewObject<UTicTacToeAI>();
}

void ATicTacToeGameState::InitializeGame(int32 InBoardSize, EAI_Difficulty Difficulty)
{
    // 设置棋盘大小
    BoardSize = FMath::Clamp(InBoardSize, 3, 10);

    // 初始化棋盘
    BoardState.SetNum(BoardSize * BoardSize);
    for (int32 i = 0; i < BoardState.Num(); i++)
    {
        BoardState[i] = EPieceType::None;
    }

    // 设置AI难度
    SetAIDifficulty(Difficulty);

    // 重置游戏状态
    GameResult = EGameResult::None;
    bIsPlayerTurn = true;
    MoveHistory.Empty();
    WinningLine.Empty();

    UE_LOG(LogTemp, Log, TEXT("TicTacToe Size: %dx%d"), BoardSize, BoardSize);
}

bool ATicTacToeGameState::PlayerMove(int32 X, int32 Y, EGameResult& OutResult)
{
    if (!bIsPlayerTurn || GameResult != EGameResult::None)
    {
        OutResult = GameResult;
        return false;
    }

    // 玩家移动
    if (MakeMove(X, Y, EPieceType::X, OutResult))
    {
        bIsPlayerTurn = false;  // 切换为AI回合

        // 如果游戏未结束，AI可以立即移动
        if (OutResult == EGameResult::None)
        {
            FGridPosition AIPosition;
            AIMove(AIPosition, OutResult);
        }

        return true;
    }

    return false;
}

bool ATicTacToeGameState::AIMove(FGridPosition& OutPosition, EGameResult& OutResult)
{
    if (bIsPlayerTurn || GameResult != EGameResult::None)
    {
        OutResult = GameResult;
        return false;
    }

    if (!AI)
    {
        AI = NewObject<UTicTacToeAI>(this);
        if (!AI)
        {
            UE_LOG(LogTemp, Error, TEXT("AI not Init"));
            return false;
        }
        
    }

    // AI计算最佳移动
    TArray<TArray<EPieceType>> BoardArray;
    BoardArray.SetNum(BoardSize);

    for (int32 Y = 0; Y < BoardSize; Y++)
    {
        BoardArray[Y].SetNum(BoardSize);
        for (int32 X = 0; X < BoardSize; X++)
        {
            BoardArray[Y][X] = GetPieceAt(X, Y);
        }
    }

    OutPosition = AI->CalculateBestMove(BoardArray, EPieceType::O, EPieceType::X, BoardSize, 3, true);

    // AI移动
    if (MakeMove(OutPosition.X, OutPosition.Y, EPieceType::O, OutResult))
    {
        bIsPlayerTurn = true;  // 切换为玩家回合
        return true;
    }

    return false;
}

bool ATicTacToeGameState::MakeMove(int32 X, int32 Y, EPieceType Piece, EGameResult& OutResult)
{
    if (!IsPositionValid(X, Y) || !IsPositionEmpty(X, Y))
    {
        UE_LOG(LogTemp, Warning, TEXT("无效移动: (%d, %d)"), X, Y);
        OutResult = GameResult;
        return false;
    }

    // 记录移动
    FMoveRecord NewMove(FGridPosition(X, Y), Piece);
    MoveHistory.Add(NewMove);

    // 更新棋盘状态
    int32 Index = Y * BoardSize + X;
    BoardState[Index] = Piece;

    // 检查游戏结果
    OutResult = CheckGameResult();
    GameResult = OutResult;

    // 广播事件
    OnRep_BoardState();

    UE_LOG(LogTemp, Log, TEXT("移动: %s 在 (%d, %d)"),
        Piece == EPieceType::X ? TEXT("玩家X") : TEXT("AI O"), X, Y);

    return true;
}

bool ATicTacToeGameState::UndoMove()
{
    if (MoveHistory.Num() < 1)
    {
        return false;
    }

    // 移除最后一次移动
    FMoveRecord LastMove = MoveHistory.Pop();

    // 恢复棋盘状态
    int32 Index = LastMove.Position.Y * BoardSize + LastMove.Position.X;
    BoardState[Index] = EPieceType::None;

    // 切换回合
    bIsPlayerTurn = true;

    // 重新检查游戏结果
    GameResult = CheckGameResult();
    WinningLine.Empty();

    // 广播更新
    OnRep_BoardState();


    /*if (!bIsPlayerTurn)
    {
        EGameResult OutResult;
        FGridPosition AIPosition;
        AIMove(AIPosition, OutResult);
    }*/

    return true;
}

EPieceType ATicTacToeGameState::GetPieceAt(int32 X, int32 Y) const
{
    if (!IsPositionValid(X, Y))
    {
        return EPieceType::None;
    }

    int32 Index = Y * BoardSize + X;
    return BoardState[Index];
}

EGameResult ATicTacToeGameState::CheckGameResult() const
{
    // 检查所有可能的连线
    for (int32 Y = 0; Y < BoardSize; Y++)
    {
        for (int32 X = 0; X < BoardSize; X++)
        {
            EPieceType Winner = EPieceType::None;

            // 水平方向
            if (X <= BoardSize - 3)
            {
                if (CheckLine(X, Y, 1, 0, Winner) && Winner != EPieceType::None)
                {
                    return Winner == EPieceType::X ? EGameResult::Player1Win : EGameResult::AIWin;
                }
            }

            // 垂直方向
            if (Y <= BoardSize - 3)
            {
                if (CheckLine(X, Y, 0, 1, Winner) && Winner != EPieceType::None)
                {
                    return Winner == EPieceType::X ? EGameResult::Player1Win : EGameResult::AIWin;
                }
            }

            // 对角线（左上到右下）
            if (X <= BoardSize - 3 && Y <= BoardSize - 3)
            {
                if (CheckLine(X, Y, 1, 1, Winner) && Winner != EPieceType::None)
                {
                    return Winner == EPieceType::X ? EGameResult::Player1Win : EGameResult::AIWin;
                }
            }

            // 对角线（右上到左下）
            if (X >= 2 && Y <= BoardSize - 3)
            {
                if (CheckLine(X, Y, -1, 1, Winner) && Winner != EPieceType::None)
                {
                    return Winner == EPieceType::X ? EGameResult::Player1Win : EGameResult::AIWin;
                }
            }
        }
    }

    // 检查平局
    if (CheckForDraw())
    {
        return EGameResult::Draw;
    }

    return EGameResult::None;
}

bool ATicTacToeGameState::CheckLine(int32 StartX, int32 StartY, int32 DeltaX, int32 DeltaY, EPieceType& OutWinner) const
{
    EPieceType FirstPiece = GetPieceAt(StartX, StartY);

    if (FirstPiece == EPieceType::None)
    {
        return false;
    }

    for (int32 i = 1; i < 3; i++)
    {
        int32 X = StartX + DeltaX * i;
        int32 Y = StartY + DeltaY * i;

        EPieceType CurrentPiece = GetPieceAt(X, Y);
        if (CurrentPiece != FirstPiece)
        {
            return false;
        }
    }

    OutWinner = FirstPiece;
    return true;
}

bool ATicTacToeGameState::CheckForDraw() const
{
    for (int32 Y = 0; Y < BoardSize; Y++)
    {
        for (int32 X = 0; X < BoardSize; X++)
        {
            if (GetPieceAt(X, Y) == EPieceType::None)
            {
                return false;
            }
        }
    }

    return true;
}

bool ATicTacToeGameState::IsPositionValid(int32 X, int32 Y) const
{
    return X >= 0 && X < BoardSize && Y >= 0 && Y < BoardSize;
}

bool ATicTacToeGameState::IsPositionEmpty(int32 X, int32 Y) const
{
    return GetPieceAt(X, Y) == EPieceType::None;
}

void ATicTacToeGameState::ResetGame()
{
    InitializeGame(BoardSize, EAI_Difficulty::Medium);
}

void ATicTacToeGameState::SetAIDifficulty(EAI_Difficulty Difficulty)
{
    if (AI)
    {
        AI->SetDifficulty(Difficulty);
    }
}

void ATicTacToeGameState::OnRep_BoardState()
{
    // 这里可以触发UI更新
    // 在蓝图中实现具体逻辑
}

void ATicTacToeGameState::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
    Super::GetLifetimeReplicatedProps(OutLifetimeProps);

    DOREPLIFETIME(ATicTacToeGameState, BoardState);
    DOREPLIFETIME(ATicTacToeGameState, GameResult);
    DOREPLIFETIME(ATicTacToeGameState, bIsPlayerTurn);
    DOREPLIFETIME(ATicTacToeGameState, BoardSize);
}