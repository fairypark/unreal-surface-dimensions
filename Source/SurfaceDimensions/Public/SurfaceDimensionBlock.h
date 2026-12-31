#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "SurfaceDimensionBlock.generated.h"

class UStaticMeshComponent;
class UTextRenderComponent;
class UFont;
class UMaterialInterface;

UENUM(BlueprintType)
enum class ESurfaceDimensionUnit : uint8
{
    Meters,
    Centimeters,
    Feet
};

UENUM(BlueprintType)
enum class ESurfaceDimensionLabelMode : uint8
{
    LongestFaceEdge UMETA(DisplayName = "Longest Face Edge (2 M)"),
    FaceDimensions UMETA(DisplayName = "Face Width x Height (1 x 2 M)"),
    BlockHeight UMETA(DisplayName = "Block Height on Every Face")
};

/** Introspectable surface placement, useful for editor scripts and verification. */
USTRUCT(BlueprintType)
struct SURFACEDIMENSIONS_API FSurfaceDimensionFaceInfo
{
    GENERATED_BODY()

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Surface Dimensions")
    FName Face;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Surface Dimensions")
    FString Text;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Surface Dimensions")
    FVector SurfaceCenter = FVector::ZeroVector;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Surface Dimensions")
    FVector LabelLocation = FVector::ZeroVector;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Surface Dimensions")
    FVector OutwardNormal = FVector::ForwardVector;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Surface Dimensions")
    FVector2D FaceSizeCm = FVector2D::ZeroVector;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Surface Dimensions")
    bool bVisible = false;
};

/**
 * A bottom-pivot prototyping box with six surface-aligned, non-billboard labels.
 * Measurements follow mesh-local axes; actor rotation never inflates the values.
 * This tool labels box faces, not arbitrary curved or concave mesh surfaces.
 */
UCLASS(Blueprintable, ClassGroup = "Level Design", meta = (DisplayName = "Surface Dimension Block"))
class SURFACEDIMENSIONS_API ASurfaceDimensionBlock : public AActor
{
    GENERATED_BODY()

public:
    ASurfaceDimensionBlock();

    /** Unscaled box size in centimeters. Actor scale is applied on top. */
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Surface Dimensions|Block", meta = (ClampMin = "0.1", Units = "cm"))
    FVector DimensionsCm = FVector(100.0, 100.0, 200.0);

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Surface Dimensions|Labels")
    ESurfaceDimensionLabelMode LabelMode = ESurfaceDimensionLabelMode::LongestFaceEdge;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Surface Dimensions|Labels")
    ESurfaceDimensionUnit Unit = ESurfaceDimensionUnit::Meters;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Surface Dimensions|Labels", meta = (ClampMin = "0", ClampMax = "4"))
    int32 DecimalPlaces = 2;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Surface Dimensions|Labels")
    FColor TextColor = FColor::White;

    /** Optional offline font. The engine's default Text Render font is used otherwise. */
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Surface Dimensions|Labels")
    TObjectPtr<UFont> Font;

    /** Optional compatible Text Render material; null restores the engine default. */
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Surface Dimensions|Labels")
    TObjectPtr<UMaterialInterface> TextMaterial;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Surface Dimensions|Labels", meta = (ClampMin = "0.1", Units = "cm"))
    float MaximumTextHeightCm = 24.0f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Surface Dimensions|Labels", meta = (ClampMin = "0.05", ClampMax = "0.9"))
    float FaceFillFraction = 0.65f;

    /** Small world-space offset prevents z-fighting. Labels remain aligned to the face. */
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Surface Dimensions|Labels", meta = (ClampMin = "0.01", Units = "cm"))
    float SurfaceOffsetCm = 0.15f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Surface Dimensions|Visibility")
    bool bShowSideLabels = true;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Surface Dimensions|Visibility")
    bool bShowTopLabel = true;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Surface Dimensions|Visibility")
    bool bShowBottomLabel = false;

    /** Off by default so measurement labels do not appear in a packaged game. */
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Surface Dimensions|Visibility")
    bool bShowLabelsInGame = false;

    /** Enable only when the block must update its dimensions during gameplay. */
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Surface Dimensions|Visibility")
    bool bUpdateAtRuntime = false;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Surface Dimensions|Components")
    TObjectPtr<UStaticMeshComponent> BlockMesh;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Surface Dimensions|Components")
    TArray<TObjectPtr<UTextRenderComponent>> SurfaceLabels;

    /** Reapply the configured dimensions and refresh all surface labels. */
    UFUNCTION(BlueprintCallable, CallInEditor, Category = "Surface Dimensions")
    void RefreshDimensions();

    UFUNCTION(BlueprintCallable, Category = "Surface Dimensions")
    void SetBlockDimensionsCm(FVector NewDimensionsCm);

    UFUNCTION(BlueprintPure, Category = "Surface Dimensions")
    FVector GetMeasuredDimensionsCm() const;

    UFUNCTION(BlueprintPure, Category = "Surface Dimensions")
    TArray<FSurfaceDimensionFaceInfo> GetSurfaceLabelInfo() const;

    static FString FormatLength(double Centimeters, ESurfaceDimensionUnit DisplayUnit, int32 Precision);

    virtual void OnConstruction(const FTransform& Transform) override;
    virtual void Tick(float DeltaSeconds) override;
    virtual void BeginPlay() override;

#if WITH_EDITOR
    virtual void PostEditMove(bool bFinished) override;
    virtual void PostEditUndo() override;
    virtual bool ShouldTickIfViewportsOnly() const override { return true; }
#endif

private:
    void UpdateSurfaceLabels();
    FTransform LastMeshTransform = FTransform::Identity;
    bool bHasCachedTransform = false;
    TArray<FSurfaceDimensionFaceInfo> FaceInfo;
};
