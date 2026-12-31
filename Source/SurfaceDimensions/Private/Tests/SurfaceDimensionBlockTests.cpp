#if WITH_DEV_AUTOMATION_TESTS

#include "SurfaceDimensionBlock.h"
#include "Components/StaticMeshComponent.h"
#include "Components/TextRenderComponent.h"
#include "Engine/World.h"
#include "Misc/AutomationTest.h"

namespace SurfaceDimensionTests
{
    struct FTestWorld
    {
        UWorld* World = nullptr;
        FTestWorld()
        {
            const UWorld::InitializationValues InitValues = UWorld::InitializationValues()
                .AllowAudioPlayback(false).CreatePhysicsScene(false).CreateNavigation(false)
                .CreateAISystem(false).ShouldSimulatePhysics(false).SetTransactional(false);
            World = UWorld::CreateWorld(EWorldType::Game, false, NAME_None, nullptr, true, ERHIFeatureLevel::Num, &InitValues);
        }
        ~FTestWorld() { World->DestroyWorld(false); }
    };
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FSurfaceDimensionFormatting,
    "SurfaceDimensions.Formatting", EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)

bool FSurfaceDimensionFormatting::RunTest(const FString& Parameters)
{
    TestEqual(TEXT("meters without unnecessary zeroes"), ASurfaceDimensionBlock::FormatLength(200, ESurfaceDimensionUnit::Meters, 2), FString(TEXT("2 M")));
    TestEqual(TEXT("fractional meters"), ASurfaceDimensionBlock::FormatLength(237.5, ESurfaceDimensionUnit::Meters, 3), FString(TEXT("2.375 M")));
    TestEqual(TEXT("centimeters"), ASurfaceDimensionBlock::FormatLength(200, ESurfaceDimensionUnit::Centimeters, 2), FString(TEXT("200 CM")));
    TestEqual(TEXT("feet"), ASurfaceDimensionBlock::FormatLength(30.48, ESurfaceDimensionUnit::Feet, 2), FString(TEXT("1 FT")));
    TestEqual(TEXT("negative lengths are positive"), ASurfaceDimensionBlock::FormatLength(-200, ESurfaceDimensionUnit::Meters, 2), FString(TEXT("2 M")));
    TestEqual(TEXT("precision is bounded"), ASurfaceDimensionBlock::FormatLength(200, ESurfaceDimensionUnit::Meters, 99), FString(TEXT("2 M")));
    return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FSurfaceDimensionTransforms,
    "SurfaceDimensions.ScaleRotationAndSurfacePlacement", EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)

bool FSurfaceDimensionTransforms::RunTest(const FString& Parameters)
{
    SurfaceDimensionTests::FTestWorld TestWorld;
    ASurfaceDimensionBlock* Block = TestWorld.World->SpawnActor<ASurfaceDimensionBlock>();
    if (!TestNotNull(TEXT("spawn the reflected plugin actor"), Block)) return false;
    TestTrue(TEXT("default measured dimensions"), Block->GetMeasuredDimensionsCm().Equals(FVector(100, 100, 200), 0.01));
    TestEqual(TEXT("six owned face components"), Block->SurfaceLabels.Num(), 6);
    TestEqual(TEXT("screenshot-style label"), Block->GetSurfaceLabelInfo()[0].Text, FString(TEXT("2 M")));

    for (const FVector Scale : { FVector(2, 0.5, 1.5), FVector(-2, 0.5, 1.5) })
    {
        Block->SetActorTransform(FTransform(FRotator(25, 47, -12), FVector(432, -567, 89), Scale));
        Block->RefreshDimensions();
        TestTrue(TEXT("rotation and mirroring do not inflate local-axis dimensions"), Block->GetMeasuredDimensionsCm().Equals(FVector(200, 50, 300), 0.01));
        const auto Faces = Block->GetSurfaceLabelInfo();
        TestEqual(TEXT("face metadata count"), Faces.Num(), 6);
        for (int32 Index = 0; Index < Faces.Num(); ++Index)
        {
            const auto& Face = Faces[Index];
            const FVector Delta = Face.LabelLocation - Face.SurfaceCenter;
            TestTrue(TEXT("label stays exactly outside its face"), Delta.Equals(Face.OutwardNormal * Block->SurfaceOffsetCm, 0.01));
            TestTrue(TEXT("text faces outward, never toward the camera"), FVector::DotProduct(Block->SurfaceLabels[Index]->GetForwardVector(), Face.OutwardNormal) > 0.999);
            const FVector TextSize = Block->SurfaceLabels[Index]->GetTextLocalSize() * Block->SurfaceLabels[Index]->GetComponentScale();
            TestTrue(TEXT("text width fits face"), TextSize.Y <= Face.FaceSizeCm.X * Block->FaceFillFraction + 0.1);
            TestTrue(TEXT("text height fits face"), TextSize.Z <= Face.FaceSizeCm.Y * Block->FaceFillFraction + 0.1);
        }
    }

    Block->LabelMode = ESurfaceDimensionLabelMode::FaceDimensions;
    Block->RefreshDimensions();
    TestEqual(TEXT("face width and height label"), Block->GetSurfaceLabelInfo()[0].Text, FString(TEXT("0.5 x 3 M")));

    // Simulate a transform changed outside the Details panel or Construction Script.
    Block->SetActorScale3D(FVector(1, 1, 2));
    Block->Tick(0.1f);
    TestEqual(TEXT("editor fallback notices changed transform"), Block->GetSurfaceLabelInfo()[0].Text, FString(TEXT("1 x 4 M")));
    return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FSurfaceDimensionVisibility,
    "SurfaceDimensions.VisibilityAndDegenerateInputs", EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)

bool FSurfaceDimensionVisibility::RunTest(const FString& Parameters)
{
    SurfaceDimensionTests::FTestWorld TestWorld;
    ASurfaceDimensionBlock* Block = TestWorld.World->SpawnActor<ASurfaceDimensionBlock>();
    if (!TestNotNull(TEXT("spawn block"), Block)) return false;
    TestFalse(TEXT("bottom hidden by default"), Block->GetSurfaceLabelInfo()[5].bVisible);
    TestTrue(TEXT("game labels hidden by default"), Block->SurfaceLabels[0]->bHiddenInGame);

    Block->bShowLabelsInGame = true;
    Block->bShowBottomLabel = true;
    Block->bShowSideLabels = false;
    Block->RefreshDimensions();
    TestFalse(TEXT("side visibility toggle"), Block->GetSurfaceLabelInfo()[0].bVisible);
    TestTrue(TEXT("bottom visibility toggle"), Block->GetSurfaceLabelInfo()[5].bVisible);
    TestFalse(TEXT("game visibility opt-in"), Block->SurfaceLabels[0]->bHiddenInGame);

    Block->SetActorScale3D(FVector(0, 1, 1));
    Block->RefreshDimensions();
    for (const auto& Face : Block->GetSurfaceLabelInfo()) TestFalse(TEXT("collapsed block hides labels"), Face.bVisible);

    Block->SetActorScale3D(FVector::OneVector);
    Block->SetBlockDimensionsCm(FVector(-1, 0, 1));
    TestTrue(TEXT("non-positive authored dimensions sanitized"), Block->GetMeasuredDimensionsCm().Equals(FVector(0.1, 0.1, 1), 0.01));

    Block->BlockMesh->SetStaticMesh(nullptr);
    Block->RefreshDimensions();
    TestTrue(TEXT("missing mesh reports zero dimensions"), Block->GetMeasuredDimensionsCm().IsNearlyZero());
    TestEqual(TEXT("missing mesh clears stale surface data"), Block->GetSurfaceLabelInfo().Num(), 0);
    for (UTextRenderComponent* Label : Block->SurfaceLabels) TestFalse(TEXT("missing mesh hides text"), Label->IsVisible());
    return true;
}

#endif
