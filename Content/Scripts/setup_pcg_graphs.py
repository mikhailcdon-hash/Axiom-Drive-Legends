import unreal

def log(msg):
    unreal.log(f"[AxiomDrive PCG] {msg}")

def setup_pcg_volumes():
    world = unreal.UnrealEditorSubsystem().get_editor_world()
    
    # Define Biome Zones
    # Map Size 100km x 100km.
    # South: Y -50000 to -15000
    # Middle: Y -15000 to 15000
    # North: Y 15000 to 50000
    
    biomes = [
        {
            "Name": "PCGVolume_Bustlong_City",
            "Location": unreal.Vector(0, -32500, 0),
            "Scale": unreal.Vector(1000, 350, 500) # Covers X dim, Y dim/2
        },
        {
            "Name": "PCGVolume_Arora_Falls",
            "Location": unreal.Vector(0, 0, 5000),
            "Scale": unreal.Vector(1000, 300, 500)
        },
        {
            "Name": "PCGVolume_Wasteland",
            "Location": unreal.Vector(0, 32500, 0),
            "Scale": unreal.Vector(1000, 350, 500)
        }
    ]
    
    # Check for PCG Volume class
    # In 5.2+ it's APCGVolume
    pcg_vol_cls = unreal.PCGVolume
    
    for biome in biomes:
        log(f"Setting up volume for {biome['Name']}...")
        
        # Spawn
        vol = unreal.EditorLevelLibrary.spawn_actor_from_class(pcg_vol_cls, biome["Location"])
        if vol:
            vol.set_actor_label(biome["Name"])
            vol.set_actor_scale3d(biome["Scale"])
            
            # Here we would assign the PCG Graph if we had assets.
            # vol.pcg_component.set_graph(load_graph_asset(...))
            
            log(f"Spawned {biome['Name']}")
        else:
            log(f"Failed to spawn volume for {biome['Name']}")

if __name__ == "__main__":
    setup_pcg_volumes()
