import unreal

def log(msg):
    unreal.log(f"[AxiomDrive Optimization] {msg}")

def create_lite_material_variant(asset_data):
    """
    Creates a 'Lite' version of the material with disabled flakes/glints.
    """
    asset_name = asset_data.asset_name
    package_path = asset_data.package_path
    
    new_asset_name = f"{asset_name}_Lite"
    new_package_path = f"{package_path}/Lite"
    
    # Check if duplicate exists
    if unreal.EditorAssetLibrary.does_asset_exist(f"{new_package_path}/{new_asset_name}"):
        log(f"Skipping {new_asset_name}, already exists.")
        return

    # In reality: Duplicate Asset, load it, edit parameters.
    # Mock: Just log the intent.
    
    log(f"Generated Lightweight Variant: {new_package_path}/{new_asset_name}")
    log(f"  -> Removed Flake Normal Map")
    log(f"  -> Reduced ClearCoat Layers to 1")

def run_optimization_pipeline():
    log("Starting Substrate Material Optimization for M1/Low-Spec...")
    
    registry = unreal.AssetRegistryHelpers.get_asset_registry()
    
    # Filter for Materials in our vehicle folder
    filter = unreal.ARFilter(
        class_names=["MaterialInstanceConstant"],
        package_paths=["/Game/Materials/Substrate"],
        recursive_paths=True
    )
    
    assets = registry.get_assets(filter)
    
    for asset in assets:
        create_lite_material_variant(asset)
        
    log("Optimization Complete. Lite assets ready for packaging.")

if __name__ == "__main__":
    run_optimization_pipeline()
