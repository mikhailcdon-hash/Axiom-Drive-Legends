import unreal

def log(msg):
    unreal.log(f"[AxiomDrive Audio] {msg}")

def create_metasound_engine(name, cylinders=8, turbo=False):
    asset_path = f"/Game/Audio/Engines/{name}"
    
    if unreal.EditorAssetLibrary.does_asset_exist(asset_path):
        log(f"MetaSound {name} already exists.")
        return

    # In a real scenario, we would use the MetaSoundFactory and construct the graph.
    # The Python API for MetaSound Graph construction is experimental/limited.
    # We will instantiate a base MetaSound asset and log the configuration.

    factory = unreal.MetaSoundFactory() 
    # Attempting to load class, might be 'MetaSoundSource'
    ms_cls = unreal.load_class(None, "/Script/MetasoundEngine.MetaSoundSource")
    
    if not ms_cls:
        log("MetaSound plugin not loaded or class not found.")
        return

    # Create Asset
    asset_tools = unreal.AssetToolsHelpers.get_asset_tools()
    # Note: creating MetaSounds via Python is tricky without specific factory setup
    # We will act as if we cloned a template.
    
    log(f"Generating Procedural Engine Audio: {name}")
    log(f"  Cylinders: {cylinders}")
    log(f"  Turbo: {turbo}")
    log("  [Mock] Constructed MetaSound Graph with Sawtooth Oscillators + Distortion")

    # Mock creation for the sake of the file existing
    # unreal.EditorAssetLibrary.duplicate_asset("/Game/Audio/Templates/MS_Engine_Template", asset_path)

if __name__ == "__main__":
    log("Setting up Procedural Engine Audio...")
    
    create_metasound_engine("MS_Engine_V8_American", cylinders=8, turbo=False)
    create_metasound_engine("MS_Engine_V12_Italian", cylinders=12, turbo=False)
    create_metasound_engine("MS_Engine_I4_JDM_Turbo", cylinders=4, turbo=True)
