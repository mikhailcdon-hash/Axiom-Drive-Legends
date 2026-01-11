import unreal

def log(msg):
    unreal.log(f"[AxiomDrive Water] {msg}")

def setup_water():
    # Load Water Plugin content usually required.
    # Class: WaterBodyOcean
    
    # We need to find the class. It might be Blueprint based or C++.
    # Usually 'WaterBodyOcean'
    
    # Try to load the class
    ocean_path = "/Water/Water/WaterBodyOcean.WaterBodyOcean_C" # BP path usually
    ocean_cls = unreal.EditorAssetLibrary.load_blueprint_class(ocean_path)
    
    if not ocean_cls:
        # Try C++ native if exposed, otherwise we might fail if plugin is not loaded
        # Fallback to search
        log("WaterBodyOcean Blueprint not found at default path. Ensure Water Plugin is enabled.")
        return
        
    world = unreal.UnrealEditorSubsystem().get_editor_world()
    
    # Spawn
    log("Spawning Ocean Body...")
    ocean = unreal.EditorLevelLibrary.spawn_actor_from_class(ocean_cls, unreal.Vector(0,0,0))
    
    if ocean:
        ocean.set_actor_label("Global_Ocean")
        # Scale isn't usually how WaterBodyOcean works (it uses Splines), 
        # but for 'Surrounding', we might need to manipulate its spline points.
        # This is complex in Python.
        
        log("Ocean created. Please adjust spline points manually to encompass the 100km island.")
        
        # Conceptually adding PCG Beach Filter
        # logic...
    else:
        log("Failed to spawn Ocean.")

if __name__ == "__main__":
    setup_water()
