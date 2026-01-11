import unreal
import json
import random

def log(msg):
    unreal.log(f"[AxiomDrive Scraper] {msg}")

# Mock Database of "Global Roster"
MOCK_DB = [
    {"Brand": "Mercedes-Benz", "Model": "CLK GTR Roadster", "Type": "Legend", "Units": 2, "Personality": "Luxury"},
    {"Brand": "Lamborghini", "Model": "Veneno Roadster", "Type": "Legend", "Units": 9, "Personality": "Hyper"},
    {"Brand": "Pagani", "Model": "Huayra Hermes", "Type": "Legend", "Units": 1, "Personality": "Hyper"},
    {"Brand": "Ferrari", "Model": "250 GTO", "Type": "Legend", "Units": 36, "Personality": "Classic"},
    {"Brand": "Toyota", "Model": "Corolla 2005", "Type": "Commuter", "Units": 5000000, "Personality": "Utility"},
    {"Brand": "Ford", "Model": "Bronco Raptor", "Type": "Offroad", "Units": 50000, "Personality": "Utility"},
    {"Brand": "Axiom", "Model": "Dakar Raider", "Type": "Offroad", "Units": 1, "Personality": "Utility"},
    {"Brand": "Nissan", "Model": "Skyline R34 GT-R M-Spec", "Type": "Sport", "Units": 366, "Personality": "Tuner"},
    {"Brand": "Rolls-Royce", "Model": "Phantom VIII", "Type": "Commuter", "Units": 5000, "Personality": "Luxury"},
]

def fetch_manufacturer_data():
    """
    Simulates web scraping or API calls to get vehicle data.
    """
    log("Connecting to Global Manufacturer API...")
    # In reality: requests.get("https://api.cars.com/v1/...")
    return MOCK_DB

def mock_nano_banana_pro_api(vehicle_name):
    """
    Mocks the Nano Banana Pro API to generate a procedural proxy mesh.
    Returns a path to the generated mesh.
    """
    log(f"Requesting procedural model for: {vehicle_name} from Nano Banana Pro...")
    # Output: We would return a path to a generated assets.
    # For now, return a placeholder path.
    return "/Game/Vehicles/Proxies/SM_Procedural_Placeholder"

def create_data_asset(data):
    # Construct details
    name_sanitized = f"{data['Brand']}_{data['Model']}".replace(" ", "_")
    asset_name = f"DA_{name_sanitized}"
    package_path = "/Game/Data/Vehicles"
    
    # Check existence
    if unreal.EditorAssetLibrary.does_asset_exist(f"{package_path}/{asset_name}"):
        log(f"Asset {asset_name} already exists. Skipping.")
        return

    # Create Asset
    # We need the class UVehicleRarityData.
    # In Python, valid class names might need _C suffix if BP or full reflection name.
    # "VehicleRarityData"
    
    asset_cls = unreal.load_class(None, "/Script/AxiomDriveLegends.VehicleRarityData")
    if not asset_cls:
        log("Could not load UVehicleRarityData class. Ensure C++ is compiled.")
        return

    factory = unreal.DataAssetFactory()
    factory.data_asset_class = asset_cls
    
    asset = unreal.AssetToolsHelpers.get_asset_tools().create_asset(
        asset_name=asset_name,
        package_path=package_path,
        asset_class=asset_cls,
        factory=factory
    )
    
    if asset:
        # Set Properties
        # Note: Setting header-defined properties via Python requires them to be BlueprintReadWrite
        asset.set_editor_property("VehicleName", f"{data['Brand']} {data['Model']}")
        asset.set_editor_property("UnitCount", data['Units'])
        # OriginalUnitsMade would be set here too once we add it to C++
        # asset.set_editor_property("OriginalUnitsMade", data['Units'])
        
        # Vehicle Type Tag logic
        # e.g. GameplayTags or Enum.
        
        # Procedural Mesh Logic
        if data['Units'] > 1000:
             # Common car, maybe we don't have a model yet
             proxy_path = mock_nano_banana_pro_api(data['Model'])
             # Assign proxy_path to some property if we had one
        
        unreal.EditorAssetLibrary.save_loaded_asset(asset)
        log(f"Created Data Asset: {asset_name}")

def run_scraper_pipeline():
    data_list = fetch_manufacturer_data()
    for entry in data_list:
        create_data_asset(entry)

if __name__ == "__main__":
    run_scraper_pipeline()
