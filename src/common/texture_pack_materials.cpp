#include "texture_pack_materials.h"
#include "core/log.h"
#include <fstream>
#include <sstream>
#include <algorithm>

namespace dev {
namespace material {

MaterialCatalog g_material_catalog;

void MaterialCatalog::RegisterMaterial(const MaterialPack& material) {
    materials_[material.diffuse_hash] = material;
    material_by_id_[material.material_id] = material;
    
    // Também registrar texturas relacionadas
    if (material.normal_hash != 0) {
        materials_[material.normal_hash] = material;
    }
    if (material.orm_hash != 0) {
        materials_[material.orm_hash] = material;
    }
    if (material.height_hash != 0) {
        materials_[material.height_hash] = material;
    }
    if (material.emissive_hash != 0) {
        materials_[material.emissive_hash] = material;
    }
    if (material.opacity_hash != 0) {
        materials_[material.opacity_hash] = material;
    }
    if (material.displacement_hash != 0) {
        materials_[material.displacement_hash] = material;
    }
}

std::optional<MaterialPack> MaterialCatalog::GetMaterial(uint64_t hash) const {
    auto it = materials_.find(hash);
    if (it != materials_.end()) {
        return it->second;
    }
    return std::nullopt;
}

std::optional<MaterialPack> MaterialCatalog::GetMaterial(Pcsx2Material id) const {
    auto it = material_by_id_.find(id);
    if (it != material_by_id_.end()) {
        return it->second;
    }
    return std::nullopt;
}

std::optional<MaterialPack> MaterialCatalog::GetMaterialByTextureHash(uint64_t hash) const {
    // Chama explicitamente a versão que aceita uint64_t
    return GetMaterial(hash);
}

void MaterialCatalog::RegisterTextureHash(uint64_t hash, Pcsx2Material material_id) {
    auto material = GetMaterial(material_id);
    if (material.has_value()) {
        materials_[hash] = *material;
    }
}

bool MaterialCatalog::LoadFromFile(const std::string& path) {
    std::ifstream file(path);
    if (!file.is_open()) {
        LOGE("material: cannot open %s", path.c_str());
        return false;
    }
    
    std::string line;
    while (std::getline(file, line)) {
        // Pular comentários e linhas vazias
        if (line.empty() || line[0] == '#') continue;
        
        std::istringstream iss(line);
        std::string key;
        if (!(iss >> key)) continue;
        
        if (key == "material") {
            MaterialPack mat;
            std::string id_str;
            if (!(iss >> id_str)) continue;
            
            // Converter ID de string para enum
            try {
                size_t pos = 0;
                int id_val = std::stoi(id_str, &pos);
                mat.material_id = static_cast<Pcsx2Material>(id_val);
            } catch (...) {
                continue;
            }
            
            iss >> mat.diffuse_hash;
            iss >> mat.normal_hash;
            iss >> mat.orm_hash;
            iss >> mat.height_hash;
            iss >> mat.emissive_hash;
            iss >> mat.opacity_hash;
            iss >> mat.displacement_hash;
            iss >> mat.roughness;
            iss >> mat.metallic;
            iss >> mat.ao;
            iss >> mat.height_scale;
            iss >> mat.parallax_bias;
            iss >> mat.base_color[0] >> mat.base_color[1] >> mat.base_color[2];
            iss >> mat.emissive_color[0] >> mat.emissive_color[1] >> mat.emissive_color[2];
            iss >> mat.emissive_intensity;
            
            uint32_t flags;
            iss >> flags;
            mat.has_normal_map = (flags & 0x1) != 0;
            mat.has_orm_map = (flags & 0x2) != 0;
            mat.has_height_map = (flags & 0x4) != 0;
            mat.has_emissive_map = (flags & 0x8) != 0;
            mat.has_opacity_map = (flags & 0x10) != 0;
            mat.has_displacement_map = (flags & 0x20) != 0;
            mat.is_transparent = (flags & 0x40) != 0;
            mat.is_animated = (flags & 0x80) != 0;
            
            RegisterMaterial(mat);
        }
    }
    
    LOGI("material: loaded %zu materials from %s", materials_.size(), path.c_str());
    return true;
}

bool MaterialCatalog::SaveToFile(const std::string& path) const {
    std::ofstream file(path);
    if (!file.is_open()) {
        LOGE("material: cannot save to %s", path.c_str());
        return false;
    }
    
    for (const auto& [hash, mat] : materials_) {
        // Só salvar materiais únicos (não texturas duplicadas)
        if (material_by_id_.find(mat.material_id) != material_by_id_.end() &&
            material_by_id_.at(mat.material_id).diffuse_hash == mat.diffuse_hash) {
            
            file << "material "
                 << static_cast<int>(mat.material_id) << " "
                 << mat.diffuse_hash << " "
                 << mat.normal_hash << " "
                 << mat.orm_hash << " "
                 << mat.height_hash << " "
                 << mat.emissive_hash << " "
                 << mat.opacity_hash << " "
                 << mat.displacement_hash << " "
                 << mat.roughness << " "
                 << mat.metallic << " "
                 << mat.ao << " "
                 << mat.height_scale << " "
                 << mat.parallax_bias << " "
                 << mat.base_color[0] << " " << mat.base_color[1] << " " << mat.base_color[2] << " "
                 << mat.emissive_color[0] << " " << mat.emissive_color[1] << " " << mat.emissive_color[2] << " "
                 << mat.emissive_intensity << " ";
            
            uint32_t flags = 0;
            if (mat.has_normal_map) flags |= 0x1;
            if (mat.has_orm_map) flags |= 0x2;
            if (mat.has_height_map) flags |= 0x4;
            if (mat.has_emissive_map) flags |= 0x8;
            if (mat.has_opacity_map) flags |= 0x10;
            if (mat.has_displacement_map) flags |= 0x20;
            if (mat.is_transparent) flags |= 0x40;
            if (mat.is_animated) flags |= 0x80;
            file << flags << "\n";
        }
    }
    
    LOGI("material: saved %zu materials to %s", materials_.size(), path.c_str());
    return true;
}

void InitializeDefaultMaterials() {
    // Registrar materiais básicos do jogo
    MaterialPack stone;
    stone.material_id = Pcsx2Material::Stone;
    stone.diffuse_hash = 0; // Será preenchido quando carregarmos texturas
    stone.roughness = 0.7f;
    stone.metallic = 0.1f;
    g_material_catalog.RegisterMaterial(stone);
    
    MaterialPack wood;
    wood.material_id = Pcsx2Material::Wood;
    wood.roughness = 0.8f;
    wood.metallic = 0.1f;
    g_material_catalog.RegisterMaterial(wood);
    
    MaterialPack metal;
    metal.material_id = Pcsx2Material::Metal;
    metal.roughness = 0.3f;
    metal.metallic = 0.9f;
    g_material_catalog.RegisterMaterial(metal);
    
    LOGI("material: initialized default materials");
}

} // namespace material
} // namespace dev
