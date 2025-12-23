// TicTacToeWidget.cpp
#include "TicTacToeWidget.h"
#include "CellWidget.h"
#include "Components/UniformGridPanel.h"
#include "Components/TextBlock.h"
#include "Components/ComboBoxString.h"
#include "Components/Button.h"
#include "TicTacToeGameMode.h"
#include "TicTacToeGameState.h"
#include "Kismet/GameplayStatics.h"

void UTicTacToeWidget::NativeConstruct()
{
    Super::NativeConstruct();

    // 绑定按钮事件
    if (ResetButton)
    {
        ResetButton->OnClicked.AddDynamic(this, &UTicTacToeWidget::OnResetClicked);
    }

    if (UndoButton)
    {
        UndoButton->OnClicked.AddDynamic(this, &UTicTacToeWidget::OnUndoClicked);
    }

    if (DifficultyComboBox)
    {
        // 添加难度选项
        DifficultyComboBox->AddOption(TEXT("Easy"));
        DifficultyComboBox->AddOption(TEXT("Medium"));
        DifficultyComboBox->AddOption(TEXT("Difficult"));

        // 设置默认选择
        DifficultyComboBox->SetSelectedIndex(static_cast<int32>(CurrentDifficulty));

        // 绑定选择改变事件
        DifficultyComboBox->OnSelectionChanged.AddDynamic(this, &UTicTacToeWidget::OnDifficultyChanged);
    }
}

void UTicTacToeWidget::InitializeBoard(int32 InBoardSize)
{
    BoardSize = InBoardSize;

    if (!BoardGrid)
    {
        UE_LOG(LogTemp, Error, TEXT("BoardGrid Not Bind"));
        return;
    }

    if (!CellWidgetClass)
    {
        UE_LOG(LogTemp, Error, TEXT("CellWidgetClass Not Set"));
        return;
    }

    // 清空现有格子
    CellWidgets.Empty();
    BoardGrid->ClearChildren();

    // 创建棋盘格子
    for (int32 Y = 0; Y < BoardSize; Y++)
    {
        for (int32 X = 0; X < BoardSize; X++)
        {
            UCellWidget* CellWidget = CreateWidget<UCellWidget>(this, CellWidgetClass);
            if (CellWidget)
            {
                CellWidget->SetPosition(X, Y);

                // 绑定点击事件
                CellWidget->OnClickedDelegate.AddDynamic(this, &UTicTacToeWidget::OnCellClicked);

                // 添加到网格
                BoardGrid->AddChildToUniformGrid(CellWidget, Y, X);
                CellWidgets.Add(CellWidget);
            }
        }
    }

    // 更新初始显示
    UpdateTurn(true);
    UpdateMoves(0);
}

void UTicTacToeWidget::UpdateCell(int32 X, int32 Y, EPieceType Piece)
{
    if (X < 0 || X >= BoardSize || Y < 0 || Y >= BoardSize)
    {
        return;
    }

    int32 Index = Y * BoardSize + X;
    if (Index >= 0 && Index < CellWidgets.Num())
    {
        CellWidgets[Index]->UpdateDisplay(Piece);
    }
}

void UTicTacToeWidget::ShowResult(EGameResult Result)
{
    if (ResultText)
    {
        FString ResultString;
        switch (Result)
        {
        case EGameResult::Player1Win:
            ResultString = TEXT("Player Win");
            UGameplayStatics::PlaySound2D(
                GetWorld(),
                WinSound
            );
            break;
        case EGameResult::AIWin:
            ResultString = TEXT("AI Win");
            UGameplayStatics::PlaySound2D(
                GetWorld(),
                LoseSound
            );
            break;
        case EGameResult::Draw:
            ResultString = TEXT("Draw");
            break;
        default:
            ResultString = TEXT("");
            break;
        }

        ResultText->SetText(FText::FromString(ResultString));
    }
}

void UTicTacToeWidget::UpdateTurn(bool bIsPlayerTurn)
{
    if (TurnText)
    {
        FString TurnString = bIsPlayerTurn ? TEXT("Player Turn") : TEXT("AI Turn");
        TurnText->SetText(FText::FromString(TurnString));
    }
}

void UTicTacToeWidget::UpdateMoves(int32 Count)
{
    if (MoveCountText)
    {
        FString MoveString = FString::Printf(TEXT("Move Count: %d"), Count);
        MoveCountText->SetText(FText::FromString(MoveString));
    }
}

void UTicTacToeWidget::SetAIDifficulty(EAI_Difficulty Difficulty)
{
    CurrentDifficulty = Difficulty;

    // 通知游戏模式
    ATicTacToeGameMode* GameMode = Cast<ATicTacToeGameMode>(UGameplayStatics::GetGameMode(this));
    if (GameMode)
    {
        GameMode->SetAIDifficulty(Difficulty);
    }
}

void UTicTacToeWidget::OnCellClicked(int32 X, int32 Y)
{
    ATicTacToeGameMode* GameMode = Cast<ATicTacToeGameMode>(UGameplayStatics::GetGameMode(this));
    if (GameMode)
    {
        GameMode->HandleCellClick(X, Y);
    }
}

void UTicTacToeWidget::OnResetClicked()
{
    ATicTacToeGameMode* GameMode = Cast<ATicTacToeGameMode>(UGameplayStatics::GetGameMode(this));
    if (GameMode)
    {
        GameMode->ResetGame();
    }
}

void UTicTacToeWidget::OnUndoClicked()
{
    ATicTacToeGameMode* GameMode = Cast<ATicTacToeGameMode>(UGameplayStatics::GetGameMode(this));
    if (GameMode)
    {
        GameMode->UndoMove();
    }
}

void UTicTacToeWidget::OnDifficultyChanged(FString SelectedItem, ESelectInfo::Type SelectionType)
{
    EAI_Difficulty NewDifficulty = EAI_Difficulty::Hard;

    if (SelectedItem == TEXT("Easy"))
    {
        NewDifficulty = EAI_Difficulty::Easy;
    }
    else if (SelectedItem == TEXT("Medium"))
    {
        NewDifficulty = EAI_Difficulty::Medium;
    }
    else if (SelectedItem == TEXT("Difficult"))
    {
        NewDifficulty = EAI_Difficulty::Hard;
    }

    SetAIDifficulty(NewDifficulty);
}