// CellWidget.cpp
#include "CellWidget.h"
#include "Components/Button.h"
#include "Components/TextBlock.h"
#include "Components/Image.h"
#include <Kismet/GameplayStatics.h>

void UCellWidget::NativeConstruct()
{
    Super::NativeConstruct();

    // 绑定按钮点击事件
    if (CellButton)
    {
        CellButton->OnClicked.AddDynamic(this, &UCellWidget::OnClicked);
    }
}

void UCellWidget::SetPosition(int32 InX, int32 InY)
{
    X = InX;
    Y = InY;
}

void UCellWidget::UpdateDisplay(EPieceType Piece)
{
    CurrentPiece = Piece;

    if (PieceText)
    {
        FString PieceString;
        FSlateColor TextColor = FSlateColor(FLinearColor::White);

        switch (Piece)
        {
        case EPieceType::X:
            PieceString = TEXT("X");
            TextColor = FSlateColor(FLinearColor::Red);
            UGameplayStatics::PlaySound2D(
                GetWorld(),
                XPlaceSound
            );

            break;
        case EPieceType::O:
            PieceString = TEXT("O");
            TextColor = FSlateColor(FLinearColor::Blue);
            UGameplayStatics::PlaySound2D(
                GetWorld(),
                OPlaceSound
            );
            break;
        default:
            PieceString = TEXT("");
            break;
        }

        PieceText->SetText(FText::FromString(PieceString));
        PieceText->SetColorAndOpacity(TextColor);
    }
}


void UCellWidget::OnClicked()
{
    // 触发点击事件
    OnClickedDelegate.Broadcast(X, Y);
}