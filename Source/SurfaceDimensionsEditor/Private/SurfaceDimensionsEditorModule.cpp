#include "Modules/ModuleManager.h"

#include "AssetRegistry/AssetData.h"
#include "IPlacementModeModule.h"
#include "Styling/AppStyle.h"
#include "SurfaceDimensionBlock.h"

#if WITH_DEV_AUTOMATION_TESTS
#include "Misc/AutomationTest.h"
#endif

#define LOCTEXT_NAMESPACE "SurfaceDimensionsEditor"

namespace SurfaceDimensionsEditor
{
    const FName CategoryHandle(TEXT("SurfaceDimensionsPrototyping"));
}

class FSurfaceDimensionsEditorModule : public IModuleInterface
{
public:
    virtual void StartupModule() override
    {
        // PostEngineInit runs after the Editor's actor factories are available.
        IPlacementModeModule& Placement = IPlacementModeModule::Get();
        FPlacementCategoryInfo Category(
            LOCTEXT("PrototypingCategory", "프로토타이핑"),
            FSlateIcon(FAppStyle::GetAppStyleSetName(), "PlacementBrowser.Icons.Basic"),
            SurfaceDimensionsEditor::CategoryHandle,
            TEXT("SurfaceDimensions.Prototyping"), 24);
        Category.ShortDisplayName = Category.DisplayName;
        bRegistered = Placement.RegisterPlacementCategory(Category);
        if (!bRegistered)
        {
            UE_LOG(LogTemp, Warning, TEXT("Surface Dimensions: placement category registration failed"));
            return;
        }

        const TOptional<FPlacementModeID> Item = Placement.RegisterPlaceableItem(
            Category.UniqueHandle, MakeShared<FPlaceableItem>(
                static_cast<UActorFactory*>(nullptr), FAssetData(ASurfaceDimensionBlock::StaticClass())));
        if (!Item.IsSet())
        {
            Placement.UnregisterPlacementCategory(Category.UniqueHandle);
            bRegistered = false;
            UE_LOG(LogTemp, Warning, TEXT("Surface Dimensions: block placement item registration failed"));
        }
        else
        {
            UE_LOG(LogTemp, Display, TEXT("Surface Dimensions: Prototyping placement category registered"));
        }
    }

    virtual void ShutdownModule() override
    {
        if (bRegistered && IPlacementModeModule::IsAvailable())
        {
            IPlacementModeModule::Get().UnregisterPlacementCategory(
                SurfaceDimensionsEditor::CategoryHandle);
        }
        bRegistered = false;
    }

private:
    bool bRegistered = false;
};

#if WITH_DEV_AUTOMATION_TESTS
IMPLEMENT_SIMPLE_AUTOMATION_TEST(FSurfaceDimensionsPlacementCategoryTest,
    "SurfaceDimensions.Editor.PrototypingCategory",
    EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)

bool FSurfaceDimensionsPlacementCategoryTest::RunTest(const FString& Parameters)
{
    if (!TestTrue(TEXT("Placement module available"), IPlacementModeModule::IsAvailable()))
    {
        return false;
    }
    IPlacementModeModule& Placement = IPlacementModeModule::Get();
    const FPlacementCategoryInfo* Category = Placement.GetRegisteredPlacementCategory(
        SurfaceDimensionsEditor::CategoryHandle);
    if (!TestNotNull(TEXT("Dedicated Prototyping category"), Category))
    {
        return false;
    }
    TestEqual(TEXT("User-requested Korean category title"),
        Category->DisplayName.ToString(), FString(TEXT("프로토타이핑")));
    TArray<TSharedPtr<FPlaceableItem>> Items;
    Placement.GetItemsForCategory(Category->UniqueHandle, Items);
    TestTrue(TEXT("Surface Dimension Block is available for placement"),
        Items.ContainsByPredicate([](const TSharedPtr<FPlaceableItem>& Item)
        {
            return Item.IsValid() && Item->AssetData.GetAsset() == ASurfaceDimensionBlock::StaticClass();
        }));
    return true;
}
#endif

#undef LOCTEXT_NAMESPACE

IMPLEMENT_MODULE(FSurfaceDimensionsEditorModule, SurfaceDimensionsEditor)
