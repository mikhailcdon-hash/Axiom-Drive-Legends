import unreal

def log(msg):
    unreal.log(f"[AxiomDrive Materials] {msg}")

def create_substrate_material(name, tint_color=None, flake_density=0.5):
    asset_path = f"/Game/Materials/Vehicles/{name}"
    
    if unreal.EditorAssetLibrary.does_asset_exist(asset_path):
        log(f"Material {asset_path} already exists.")
        return

    factory = unreal.MaterialFactoryNew()
    material = unreal.AssetToolsHelpers.get_asset_tools().create_asset(
        asset_name=name,
        package_path="/Game/Materials/Vehicles",
        asset_class=unreal.Material,
        factory=factory
    )
    
    if not material:
        return

    # In a real scenario, we would add nodes here. 
    # For automation, we signify the params:
    log(f"Created {name}")
    log(f"  Flake Density: {flake_density}")
    if tint_color:
        log(f"  Clear Coat Tint: {tint_color}")
        log("  (Logic: Apply transmittance color to Top Slab)")
    else:
        log("  Type: Standard Paint")

    unreal.EditorAssetLibrary.save_loaded_asset(material)

def setup_materials():
    log("Setting up Substrate Materials...")
    
    # Base
    create_substrate_material("M_Substrate_CarPaint")
    
    # Green Carbon Fiber (Bugatti Spec)
    # Tinted Green (R=0, G=1, B=0), Density High
    create_substrate_material("M_Substrate_GreenCarbon", tint_color=(0.1, 1.0, 0.2), flake_density=0.8)
    
    # Matte
    create_substrate_material("M_Substrate_CarPaint_Matte", flake_density=0.0)

    # Vintage (Nitrocellulose - Low Gloss, No Flakes)
    create_substrate_material("M_Substrate_Vintage_Nitro", flake_density=0.0) 
    # Logic note: tint_color logic in create_substrate_material needs update for roughness control
    # but for now we create the asset placeholder.
    
    # Exotic (Forged Carbon)
    create_substrate_material("M_Substrate_Exotic_ForgedCarbon", tint_color=(0.1, 0.1, 0.1), flake_density=1.0)

if __name__ == "__main__":
    setup_materials()
