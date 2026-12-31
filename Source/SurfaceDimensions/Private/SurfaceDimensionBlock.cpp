#include "SurfaceDimensionBlock.h"

#include "Components/SceneComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Components/TextRenderComponent.h"
#include "Engine/StaticMesh.h"
#include "Engine/World.h"
#include "Internationalization/Culture.h"
#include "Internationalization/Internationalization.h"
#include "Math/RotationMatrix.h"
#include "Materials/MaterialInterface.h"
#include "UObject/ConstructorHelpers.h"

namespace SurfaceDimensions
{
    const FName FaceNames[] = { TEXT("PositiveX"), TEXT("NegativeX"), TEXT("PositiveY"), TEXT("NegativeY"), TEXT("Top"), TEXT("Bottom") };
    const FVector Normals[] = { FVector(1, 0, 0), FVector(-1, 0, 0), FVector(0, 1, 0), FVector(0, -1, 0), FVector(0, 0, 1), FVector(0, 0, -1) };

    double SafePositive(double Value, double Fallback)
    {
        return FMath::IsFinite(Value) ? FMath::Max(0.1, Value) : Fallback;
    }

    const TCHAR* UnitSuffix(ESurfaceDimensionUnit Unit)
    {
        switch (Unit)
        {
        case ESurfaceDimensionUnit::Centimeters: return TEXT("CM");
        case ESurfaceDimensionUnit::Feet: return TEXT("FT");
        default: return TEXT("M");
        }
    }

    double UnitDivisor(ESurfaceDimensionUnit Unit)
    {
        switch (Unit)
        {
        case ESurfaceDimensionUnit::Centimeters: return 1.0;
        case ESurfaceDimensionUnit::Feet: return 30.48;
        default: return 100.0;
        }
    }

    FString Number(double Centimeters, ESurfaceDimensionUnit Unit, int32 Precision)
    {
        FNumberFormattingOptions Options;
        Options.SetUseGrouping(false);
        Options.SetMinimumFractionalDigits(0);
        Options.SetMaximumFractionalDigits(FMath::Clamp(Precision, 0, 4));
        const double Value = FMath::IsFinite(Centimeters) ? FMath::Abs(Centimeters) / UnitDivisor(Unit) : 0.0;
        return FText::AsNumber(Value, &Options, FInternationalization::Get().GetInvariantCulture()).ToString();
    }
}

ASurfaceDimensionBlock::ASurfaceDimensionBlock()
{
    PrimaryActorTick.bCanEverTick = true;
    PrimaryActorTick.TickInterval = 0.1f;
    RootComponent = CreateDefaultSubobject<USceneComponent>(TEXT("Root"));
    BlockMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("BlockMesh"));
    BlockMesh->SetupAttachment(RootComponent);
    BlockMesh->SetMobility(EComponentMobility::Movable);
    static ConstructorHelpers::FObjectFinder<UStaticMesh> Cube(TEXT("/Engine/BasicShapes/Cube.Cube"));
    if (Cube.Succeeded())
    {
        BlockMesh->SetStaticMesh(Cube.Object);
    }
    static ConstructorHelpers::FObjectFinder<UMaterialInterface> GridMaterial(
        TEXT("/SurfaceDimensions/Materials/M_SurfaceDimensionsGrid.M_SurfaceDimensionsGrid"));
    if (GridMaterial.Succeeded())
    {
        BlockMesh->SetMaterial(0, GridMaterial.Object);
    }

    for (int32 Index = 0; Index < 6; ++Index)
    {
        UTextRenderComponent* Label = CreateDefaultSubobject<UTextRenderComponent>(SurfaceDimensions::FaceNames[Index]);
        Label->SetupAttachment(RootComponent);
        // Labels receive a world transform and never inherit non-uniform/mirrored scale.
        Label->SetAbsolute(true, true, true);
        Label->SetHorizontalAlignment(EHTA_Center);
        Label->SetVerticalAlignment(EVRTA_TextCenter);
        Label->SetCollisionEnabled(ECollisionEnabled::NoCollision);
        Label->SetGenerateOverlapEvents(false);
        Label->SetCastShadow(false);
        Label->SetHiddenInGame(true);
        SurfaceLabels.Add(Label);
    }
}

FString ASurfaceDimensionBlock::FormatLength(double Centimeters, ESurfaceDimensionUnit DisplayUnit, int32 Precision)
{
    return SurfaceDimensions::Number(Centimeters, DisplayUnit, Precision) + TEXT(" ") + SurfaceDimensions::UnitSuffix(DisplayUnit);
}

void ASurfaceDimensionBlock::SetBlockDimensionsCm(FVector NewDimensionsCm)
{
    DimensionsCm = NewDimensionsCm;
    RefreshDimensions();
}

void ASurfaceDimensionBlock::RefreshDimensions()
{
    if (!BlockMesh || !BlockMesh->GetStaticMesh())
    {
        UpdateSurfaceLabels();
        return;
    }
    DimensionsCm.X = SurfaceDimensions::SafePositive(DimensionsCm.X, 100.0);
    DimensionsCm.Y = SurfaceDimensions::SafePositive(DimensionsCm.Y, 100.0);
    DimensionsCm.Z = SurfaceDimensions::SafePositive(DimensionsCm.Z, 200.0);

    FVector Min, Max;
    BlockMesh->GetLocalBounds(Min, Max);
    const FVector Size = Max - Min;
    if (Size.GetMin() <= UE_SMALL_NUMBER)
    {
        UpdateSurfaceLabels();
        return;
    }
    const FVector Scale = DimensionsCm / Size;
    const FVector Center = (Min + Max) * 0.5;
    BlockMesh->SetRelativeScale3D(Scale);
    BlockMesh->SetRelativeLocation(FVector(-Center.X * Scale.X, -Center.Y * Scale.Y, -Min.Z * Scale.Z));
    UpdateSurfaceLabels();
}

FVector ASurfaceDimensionBlock::GetMeasuredDimensionsCm() const
{
    if (!BlockMesh || !BlockMesh->GetStaticMesh())
    {
        return FVector::ZeroVector;
    }
    FVector Min, Max;
    BlockMesh->GetLocalBounds(Min, Max);
    const FVector Size = Max - Min;
    const FTransform& MeshTransform = BlockMesh->GetComponentTransform();
    return FVector(MeshTransform.TransformVector(FVector(Size.X, 0, 0)).Length(),
        MeshTransform.TransformVector(FVector(0, Size.Y, 0)).Length(),
        MeshTransform.TransformVector(FVector(0, 0, Size.Z)).Length());
}

TArray<FSurfaceDimensionFaceInfo> ASurfaceDimensionBlock::GetSurfaceLabelInfo() const
{
    return FaceInfo;
}

void ASurfaceDimensionBlock::UpdateSurfaceLabels()
{
    FaceInfo.Reset();
    if (!BlockMesh || !BlockMesh->GetStaticMesh())
    {
        for (UTextRenderComponent* Label : SurfaceLabels)
        {
            if (Label) Label->SetVisibility(false);
        }
        bHasCachedTransform = false;
        return;
    }

    FVector Min, Max;
    BlockMesh->GetLocalBounds(Min, Max);
    const FVector Center = (Min + Max) * 0.5;
    const FVector Extent = (Max - Min) * 0.5;
    const FVector Size = GetMeasuredDimensionsCm();
    const FTransform MeshTransform = BlockMesh->GetComponentTransform();
    const bool bValidSize = !Size.ContainsNaN() && Size.GetMin() > UE_SMALL_NUMBER;
    const float Offset = FMath::IsFinite(SurfaceOffsetCm) ? FMath::Max(0.01f, SurfaceOffsetCm) : 0.15f;
    const float Fill = FMath::IsFinite(FaceFillFraction) ? FMath::Clamp(FaceFillFraction, 0.05f, 0.9f) : 0.65f;
    const float MaxText = FMath::IsFinite(MaximumTextHeightCm) ? FMath::Max(0.1f, MaximumTextHeightCm) : 24.0f;
    const UTextRenderComponent* DefaultLabel = GetDefault<UTextRenderComponent>();

    for (int32 Index = 0; Index < SurfaceLabels.Num(); ++Index)
    {
        UTextRenderComponent* Label = SurfaceLabels[Index];
        if (!Label) continue;

        const FVector LocalNormal = SurfaceDimensions::Normals[Index];
        const FVector WorldNormal = MeshTransform.TransformVector(LocalNormal).GetSafeNormal();
        const FVector LocalUp = Index < 4 ? FVector::UpVector : FVector::RightVector;
        const FVector WorldUp = MeshTransform.TransformVector(LocalUp).GetSafeNormal();
        const FVector SurfaceCenter = MeshTransform.TransformPosition(Center + LocalNormal * Extent);
        const double FaceWidth = Index < 2 ? Size.Y : Size.X;
        const double FaceHeight = Index < 4 ? Size.Z : Size.Y;

        FString Text;
        if (LabelMode == ESurfaceDimensionLabelMode::FaceDimensions)
        {
            Text = SurfaceDimensions::Number(FaceWidth, Unit, DecimalPlaces) + TEXT(" x ")
                + SurfaceDimensions::Number(FaceHeight, Unit, DecimalPlaces) + TEXT(" ") + SurfaceDimensions::UnitSuffix(Unit);
        }
        else
        {
            Text = FormatLength(LabelMode == ESurfaceDimensionLabelMode::BlockHeight ? Size.Z : FMath::Max(FaceWidth, FaceHeight), Unit, DecimalPlaces);
        }

        const bool bVisible = bValidSize && (Index < 4 ? bShowSideLabels : (Index == 4 ? bShowTopLabel : bShowBottomLabel));
        Label->SetText(FText::FromString(Text));
        Label->SetFont(Font ? Font.Get() : DefaultLabel->Font.Get());
        Label->SetTextMaterial(TextMaterial ? TextMaterial.Get() : DefaultLabel->TextMaterial.Get());
        Label->SetTextRenderColor(TextColor);
        Label->SetWorldSize(MaxText);
        Label->SetWorldScale3D(FVector::OneVector);
        if (bValidSize)
        {
            Label->SetWorldLocationAndRotation(SurfaceCenter + WorldNormal * Offset,
                FRotationMatrix::MakeFromXZ(WorldNormal, WorldUp).Rotator());
            const FVector TextSize = Label->GetTextLocalSize();
            const double WidthFit = TextSize.Y > UE_SMALL_NUMBER ? FaceWidth * Fill / TextSize.Y : 1.0;
            const double HeightFit = TextSize.Z > UE_SMALL_NUMBER ? FaceHeight * Fill / TextSize.Z : 1.0;
            const double Fit = FMath::Min3(1.0, WidthFit, HeightFit);
            Label->SetWorldScale3D(FVector(Fit));
        }
        Label->SetVisibility(bVisible);
        Label->SetHiddenInGame(!bShowLabelsInGame);

        FSurfaceDimensionFaceInfo& Info = FaceInfo.AddDefaulted_GetRef();
        Info.Face = SurfaceDimensions::FaceNames[Index];
        Info.Text = Text;
        Info.SurfaceCenter = SurfaceCenter;
        Info.LabelLocation = Label->GetComponentLocation();
        Info.OutwardNormal = WorldNormal;
        Info.FaceSizeCm = FVector2D(FaceWidth, FaceHeight);
        Info.bVisible = bVisible;
    }
    LastMeshTransform = MeshTransform;
    bHasCachedTransform = true;
}

void ASurfaceDimensionBlock::OnConstruction(const FTransform& Transform)
{
    Super::OnConstruction(Transform);
    RefreshDimensions();
}

void ASurfaceDimensionBlock::BeginPlay()
{
    Super::BeginPlay();
    RefreshDimensions();
    SetActorTickEnabled(bUpdateAtRuntime);
}

void ASurfaceDimensionBlock::Tick(float DeltaSeconds)
{
    Super::Tick(DeltaSeconds);
    if (BlockMesh && (!bHasCachedTransform || !LastMeshTransform.Equals(BlockMesh->GetComponentTransform(), 0.0001)))
    {
        UpdateSurfaceLabels();
    }
}

#if WITH_EDITOR
void ASurfaceDimensionBlock::PostEditMove(bool bFinished)
{
    Super::PostEditMove(bFinished);
    UpdateSurfaceLabels();
}

void ASurfaceDimensionBlock::PostEditUndo()
{
    Super::PostEditUndo();
    RefreshDimensions();
}
#endif
