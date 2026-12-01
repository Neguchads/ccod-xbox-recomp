#pragma once
// Materials PCSX2 - nomes PCSX2 e materiais normal/ORM/altura/parallax
// Inspirado no jmafort/CastlevaniaCOD-PC
// Inclui suporte a texturas de material (normal, ORM, height/parallax)

#pragma once
#include <cstdint>
#include <string>
#include <unordered_map>
#include <vector>
#include <optional>
#include <span>

namespace dev {
namespace material {

// IDs de materiais PCSX2 conhecidos
enum class Pcsx2Material : uint32_t {
    // Materiais básicos
    Unknown = 0,
    Stone = 1,
    Wood = 2,
    Metal = 3,
    StoneWall = 4,
    WoodWall = 5,
    MetalWall = 6,
    StoneFloor = 7,
    WoodFloor = 8,
    MetalFloor = 9,
    Water = 10,
    Glass = 11,
    Cloth = 12,
    Leather = 13,
    StoneStairs = 14,
    WoodStairs = 15,
    MetalStairs = 16,
    StoneCeiling = 17,
    WoodCeiling = 18,
    MetalCeiling = 19,
    
    // Materiais especiais
    Crystal = 20,
    Gold = 21,
    Silver = 22,
    Copper = 23,
    Iron = 24,
    Bronze = 25,
    Marble = 26,
    Granite = 27,
    Slate = 28,
    Sandstone = 29,
    Limestone = 30,
    Obsidian = 31,
    Diamond = 32,
    Ruby = 33,
    Sapphire = 34,
    Emerald = 35,
    Amethyst = 36,
    
    // Materiais do castelo
    CastleWall = 37,
    CastleFloor = 38,
    CastleCeiling = 39,
    CastleDoor = 40,
    CastleWindow = 41,
    CastleStairs = 42,
    CastleGate = 43,
    CastleWallTorch = 44,
    CastleWallSconce = 45,
    
    // Materiais de Abandoned Castle
    CastleRuins = 46,
    CastleRubble = 47,
    CastleDebris = 48,
    CastleMoss = 49,
    CastleVines = 50,
    CastleMossyStone = 51,
    CastleMossyWood = 52,
    CastleMossyMetal = 53,
    
    // Materiais de Baljhet Mountains
    MountainStone = 54,
    MountainRock = 55,
    MountainSnow = 56,
    MountainIce = 57,
    MountainCrystal = 58,
    
    // Materiais de Garibaldi Temple
    TempleStone = 59,
    TempleGold = 60,
    TempleMarble = 61,
    TempleBronze = 62,
    TempleCopper = 63,
    
    // Materiais de Mortvia Aqueduct
    AqueductStone = 64,
    AqueductWater = 65,
    AqueductMoss = 66,
    AqueductAlgae = 67,
    
    // Materiais de Forest of Jigramunt
    ForestWood = 68,
    ForestLeaf = 69,
    ForestMoss = 70,
    ForestMushroom = 71,
    ForestVine = 72,
    
    // Materiais de Cordova Town
    TownStone = 73,
    TownWood = 74,
    TownTile = 75,
    TownRoof = 76,
    TownDoor = 77,
    TownWindow = 78,
    
    // Materiais de Eneomaos Machine Tower
    TowerMetal = 79,
    TowerGlass = 80,
    TowerCrystal = 81,
    TowerMachine = 82,
    TowerGear = 83,
    
    // Materiais de Aiolon Ruins
    RuinsStone = 84,
    RuinsMoss = 85,
    RuinsVine = 86,
    RuinsCrystal = 87,
    
    // Materiais de Infinite Corridor
    CorridorStone = 88,
    CorridorMirror = 89,
    CorridorVoid = 90,
    
    // Materiais de Dracula's Castle
    CastleDarkStone = 91,
    CastleDarkWood = 92,
    CastleDarkMetal = 93,
    CastleDarkCrystal = 94,
    CastleDarkGlass = 95,
    
    // Materiais especiais
    Blood = 96,
    Bone = 97,
    Ash = 98,
    Smoke = 99,
    Fire = 100,
    Ice = 101,
    Lightning = 102,
    Poison = 103,
    Curse = 104,
    Holy = 105,
    Dark = 106,
    Light = 107,
    Shadow = 108,
    
    MaxMaterials = 255
};

// Estrutura de material com mapas
struct MaterialPack {
    Pcsx2Material material_id = Pcsx2Material::Unknown;
    
    // Texturas
    uint64_t diffuse_hash = 0;      // Textura difusa (albedo)
    uint64_t normal_hash = 0;       // Normal map
    uint64_t orm_hash = 0;          // ORM (Occlusion, Roughness, Metallic)
    uint64_t height_hash = 0;       // Height map (para parallax)
    uint64_t emissive_hash = 0;     // Emissive map
    uint64_t opacity_hash = 0;      // Opacity map
    uint64_t displacement_hash = 0; // Displacement map
    
    // Flags de material
    bool has_normal_map = false;
    bool has_orm_map = false;
    bool has_height_map = false;
    bool has_emissive_map = false;
    bool has_opacity_map = false;
    bool has_displacement_map = false;
    
    // Parâmetros de material
    float roughness = 0.5f;
    float metallic = 0.0f;
    float ao = 1.0f;
    float height_scale = 0.1f;      // Para parallax mapping
    float parallax_bias = 0.05f;
    
    // Cores
    float base_color[3] = {1.0f, 1.0f, 1.0f};
    float emissive_color[3] = {0.0f, 0.0f, 0.0f};
    float emissive_intensity = 0.0f;
    
    // Flags de renderização
    bool is_transparent = false;
    bool is_animated = false;
    float animation_speed = 1.0f;
    bool casts_shadow = true;
    bool receives_shadow = true;
    bool casts_reflection = true;
    bool receives_reflection = true;
};

// Catálogo de materiais PCSX2
class MaterialCatalog {
public:
    MaterialCatalog() = default;
    
    // Registrar um material
    void RegisterMaterial(const MaterialPack& material);
    
    // Obter material por ID
    std::optional<MaterialPack> GetMaterial(Pcsx2Material id) const;
    
    // Obter material por hash de textura
    std::optional<MaterialPack> GetMaterial(uint64_t hash) const;
    
    // Obter material por hash de textura (alias)
    std::optional<MaterialPack> GetMaterialByTextureHash(uint64_t hash) const;
    
    // Registrar mapeamento de hash de textura para material
    void RegisterTextureHash(uint64_t hash, Pcsx2Material material_id);
    
    // Carregar materiais de um arquivo
    bool LoadFromFile(const std::string& path);
    
    // Salvar materiais em um arquivo
    bool SaveToFile(const std::string& path) const;
    
    // Obter todos os materiais
    const std::unordered_map<uint64_t, MaterialPack>& GetAllMaterials() const;
    
    size_t Size() const { return materials_.size(); }
    
private:
    std::unordered_map<uint64_t, MaterialPack> materials_;  // key = hash da textura
    std::unordered_map<uint64_t, Pcsx2Material> hash_to_material_;  // key = hash da textura, value = material_id
    std::unordered_map<Pcsx2Material, MaterialPack> material_by_id_;
};

// Instância global do catálogo
extern MaterialCatalog g_material_catalog;

// Função para inicializar materiais padrão
void InitializeDefaultMaterials();

} // namespace texture_lookup
} // namespace dev
