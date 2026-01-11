import unreal
import os

def log(msg):
    unreal.log(f"[AxiomDrive Import] {msg}")

def configure_import_settings():
    options = unreal.FbxImportUI()
    options.import_mesh = True
    options.import_textures = False
    options.import_materials = False
    options.automated_import_should_detect_type = False

    options.static_mesh_import_data.combine_meshes = True
    options.static_mesh_import_data.build_nanite = True # Enable Nanite
    options.static_mesh_import_data.generate_lightmap_u_vs = False
    
    return options

def assign_materials(mesh_asset):
    if not mesh_asset:
        return

    asset_name = mesh_asset.get_name()
    
    # Load base materials (assuming they exist from previous steps)
    mat_carbon_path = "/Game/Materials/Vehicles/M_Substrate_CarPaint_Carbon"
    mat_matte_path = "/Game/Materials/Vehicles/M_Substrate_CarPaint_Matte"
    
    target_mat = None
    if "Carbon" in asset_name:
        target_mat = unreal.EditorAssetLibrary.load_asset(mat_carbon_path)
    elif "Matte" in asset_name:
        target_mat = unreal.EditorAssetLibrary.load_asset(mat_matte_path)
        
    if target_mat:
        # Assign to slot 0 (Simplification)
        mesh_asset.set_material(0, target_mat)
        log(f"Assigned {target_mat.get_name()} to {asset_name}")

def import_vehicles(source_folder="/Users/julietdon/Downloads/Vehicles"):
    destination_path = "/Game/Vehicles/Meshes"
    
    if not os.path.exists(source_folder):
        log(f"Source folder not found: {source_folder}")
        return

    tasks = []
    options = configure_import_settings()
    
    for filename in os.listdir(source_folder):
        if filename.endswith(".fbx"):
            task = unreal.AssetImportTask()
            task.filename = os.path.join(source_folder, filename)
            task.destination_path = destination_path
            task.destination_name = filename.replace(".fbx", "")
            task.replace_existing = True
            task.automated = True
            task.options = options
            task.save = True
            tasks.append(task)
            
    if not tasks:
        log("No FBX files found.")
        return

    log(f"Importing {len(tasks)} vehicles...")
    unreal.AssetToolsHelpers.get_asset_tools().import_asset_tasks(tasks)
    
    # Post-Import Processing
    for task in tasks:
        # Find the imported asset
        imported_paths = task.get_imported_object_paths()
        for path in imported_paths:
            asset = unreal.EditorAssetLibrary.load_asset(path)
            if isinstance(asset, unreal.StaticMesh):
                assign_materials(asset)
                
    log("Import Complete.")

if __name__ == "__main__":
    # Example usage - user should change path
    import_vehicles()
