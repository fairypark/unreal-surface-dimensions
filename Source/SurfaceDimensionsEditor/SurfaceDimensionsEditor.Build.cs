using UnrealBuildTool;

public class SurfaceDimensionsEditor : ModuleRules
{
    public SurfaceDimensionsEditor(ReadOnlyTargetRules Target) : base(Target)
    {
        PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;
        PrivateDependencyModuleNames.AddRange(new[]
        {
            "Core", "CoreUObject", "Engine", "Slate", "SlateCore",
            "UnrealEd", "PlacementMode", "AssetRegistry", "SurfaceDimensions"
        });
    }
}
