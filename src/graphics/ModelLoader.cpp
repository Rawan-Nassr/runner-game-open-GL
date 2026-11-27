#include "graphics/ModelLoader.h"

#include <tiny_obj_loader.h>

#include <glm/geometric.hpp>

#include <array>
#include <fstream>
#include <iostream>
#include <limits>
#include <string>
#include <vector>

namespace
{
glm::vec3 readPosition(
    const tinyobj::attrib_t& attributes,
    const int vertexIndex)
{
    const std::size_t offset = static_cast<std::size_t>(vertexIndex) * 3U;
    return glm::vec3(
        attributes.vertices[offset],
        attributes.vertices[offset + 1U],
        attributes.vertices[offset + 2U]);
}

std::filesystem::path referencedMaterialPath(
    const std::filesystem::path& objPath)
{
    std::ifstream file(objPath);
    std::string keyword;
    while (file >> keyword)
    {
        if (keyword == "mtllib")
        {
            std::string materialName;
            file >> materialName;
            return objPath.parent_path() / materialName;
        }
        std::string ignored;
        std::getline(file, ignored);
    }
    return {};
}

std::filesystem::path resolveTexturePath(
    const std::filesystem::path& materialPath,
    const std::string& textureName)
{
    const std::filesystem::path textureReference(textureName);
    const std::filesystem::path relativeToMaterial =
        materialPath.parent_path() / textureReference;
    if (std::filesystem::exists(relativeToMaterial))
    {
        return relativeToMaterial;
    }

    // Kenney kits commonly share one colormap. Trying the dedicated runtime texture
    // directory by filename handles MTL paths such as Textures/colormap.png.
    const std::filesystem::path sharedTexture =
        std::filesystem::path("assets/textures") /
        textureReference.filename();
    if (std::filesystem::exists(sharedTexture))
    {
        return sharedTexture;
    }
    return {};
}

std::filesystem::path sharedColormapPath()
{
    const std::filesystem::path path("assets/textures/colormap.png");
    return std::filesystem::exists(path) ? path : std::filesystem::path{};
}
} // namespace

Model::Model(
    Mesh mesh,
    std::unique_ptr<Texture> texture,
    const glm::vec3& fallbackDiffuseColor,
    const Bounds& bounds)
    : mesh_(std::move(mesh)),
      texture_(std::move(texture)),
      fallbackDiffuseColor_(fallbackDiffuseColor),
      bounds_(bounds)
{
}

void Model::draw(Shader& shader) const
{
    if (texture_ != nullptr)
    {
        texture_->bind(0);
        shader.setInt("diffuseTexture", 0);
        shader.setBool("useTexture", true);
    }
    else
    {
        shader.setBool("useTexture", false);
    }

    mesh_.draw();
}

float Model::normalizeToHeight(const float wantedHeight) const
{
    const float modelHeight = bounds_.max.y - bounds_.min.y;
    if (modelHeight <= 0.0001F)
    {
        return 1.0F;
    }
    return wantedHeight / modelHeight;
}

const Bounds& Model::getBounds() const
{
    return bounds_;
}

std::shared_ptr<Model> ModelLoader::load(
    const std::filesystem::path& objPath,
    const glm::vec3& fallbackDiffuseColor)
{
    if (!std::filesystem::exists(objPath))
    {
        // A missing optional decoration must not prevent the runner from starting.
        // The scenery manager simply omits a model when this loader returns null.
        std::cerr << "Warning: OBJ model file is missing: " << objPath.string()
                  << "; skipping this model.\n";
        return nullptr;
    }

    const std::filesystem::path materialPath = referencedMaterialPath(objPath);
    const bool materialExists =
        !materialPath.empty() && std::filesystem::exists(materialPath);
    const std::filesystem::path sharedColormap = sharedColormapPath();
    if (!materialExists)
    {
        std::cerr << "Warning: material file is missing for " << objPath.string();
        if (!sharedColormap.empty())
        {
            std::cerr << "; using assets/textures/colormap.png.\n";
        }
        else
        {
            std::cerr << "; using fallback color.\n";
        }
    }

    tinyobj::ObjReaderConfig config;
    config.triangulate = true;
    config.mtl_search_path = objPath.parent_path().string();

    tinyobj::ObjReader reader;
    if (!reader.ParseFromFile(objPath.string(), config))
    {
        std::cerr << "Error: OBJ model could not be loaded: " << objPath.string();
        if (!reader.Error().empty())
        {
            std::cerr << " (" << reader.Error() << ')';
        }
        std::cerr << '\n';
        return nullptr;
    }
    // tinyobjloader can repeat the same warning for every face when an optional
    // material file is absent. We already reported that case above, so only
    // forward parser warnings when the referenced material file exists.
    if (materialExists && !reader.Warning().empty())
    {
        std::string warning = reader.Warning();
        const std::size_t firstLineEnd = warning.find('\n');
        if (firstLineEnd != std::string::npos)
        {
            warning.resize(firstLineEnd);
        }

        std::cerr << "Warning while loading " << objPath.string() << ": "
                  << warning << '\n';
    }

    const tinyobj::attrib_t& attributes = reader.GetAttrib();
    const std::vector<tinyobj::shape_t>& shapes = reader.GetShapes();
    if (attributes.vertices.empty() || shapes.empty())
    {
        std::cerr << "Error: OBJ model contains no drawable geometry: "
                  << objPath.string() << '\n';
        return nullptr;
    }

    glm::vec3 minimum(std::numeric_limits<float>::max());
    glm::vec3 maximum(std::numeric_limits<float>::lowest());
    for (std::size_t vertex = 0;
         vertex < attributes.vertices.size() / 3U;
         ++vertex)
    {
        const glm::vec3 position =
            readPosition(attributes, static_cast<int>(vertex));
        minimum = glm::min(minimum, position);
        maximum = glm::max(maximum, position);
    }

    // Moving the model to bottom-center local space lets every decoration use a
    // ground position directly, regardless of how the OBJ author placed its origin.
    const glm::vec3 origin(
        (minimum.x + maximum.x) * 0.5F,
        minimum.y,
        (minimum.z + maximum.z) * 0.5F);

    std::vector<Vertex> vertices;
    std::vector<unsigned int> indices;
    for (const tinyobj::shape_t& shape : shapes)
    {
        std::size_t indexOffset = 0;
        for (const unsigned int faceVertexCount :
             shape.mesh.num_face_vertices)
        {
            if (faceVertexCount != 3)
            {
                indexOffset += faceVertexCount;
                continue;
            }

            std::array<tinyobj::index_t, 3> faceIndices{};
            std::array<glm::vec3, 3> facePositions{};
            for (std::size_t corner = 0; corner < 3U; ++corner)
            {
                faceIndices[corner] = shape.mesh.indices[indexOffset + corner];
                facePositions[corner] =
                    readPosition(attributes, faceIndices[corner].vertex_index);
            }

            glm::vec3 flatNormal = glm::cross(
                facePositions[1] - facePositions[0],
                facePositions[2] - facePositions[0]);
            if (glm::length(flatNormal) > 0.0001F)
            {
                flatNormal = glm::normalize(flatNormal);
            }
            else
            {
                flatNormal = glm::vec3(0.0F, 1.0F, 0.0F);
            }

            for (std::size_t corner = 0; corner < 3U; ++corner)
            {
                const tinyobj::index_t index = faceIndices[corner];
                glm::vec3 normal = flatNormal;
                if (index.normal_index >= 0)
                {
                    const std::size_t normalOffset =
                        static_cast<std::size_t>(index.normal_index) * 3U;
                    normal = glm::vec3(
                        attributes.normals[normalOffset],
                        attributes.normals[normalOffset + 1U],
                        attributes.normals[normalOffset + 2U]);
                }

                glm::vec2 textureCoordinates(0.0F);
                if (index.texcoord_index >= 0)
                {
                    const std::size_t textureOffset =
                        static_cast<std::size_t>(index.texcoord_index) * 2U;
                    textureCoordinates = glm::vec2(
                        attributes.texcoords[textureOffset],
                        attributes.texcoords[textureOffset + 1U]);
                }

                vertices.push_back(Vertex{
                    facePositions[corner] - origin,
                    normal,
                    fallbackDiffuseColor,
                    textureCoordinates});
                indices.push_back(static_cast<unsigned int>(indices.size()));
            }
            indexOffset += faceVertexCount;
        }
    }

    if (vertices.empty())
    {
        std::cerr << "Error: OBJ model produced no triangles: "
                  << objPath.string() << '\n';
        return nullptr;
    }

    std::filesystem::path texturePath;
    if (materialExists && !reader.GetMaterials().empty())
    {
        const std::string& textureName =
            reader.GetMaterials().front().diffuse_texname;
        if (!textureName.empty())
        {
            texturePath = resolveTexturePath(materialPath, textureName);
        }
    }

    // The Holiday Kit models use the same colormap and retain their UVs even when
    // individual MTL files are absent. Applying the shared image keeps those models
    // textured instead of reducing them to one fallback color.
    if (texturePath.empty())
    {
        texturePath = sharedColormap;
    }

    std::unique_ptr<Texture> texture;
    if (!texturePath.empty())
    {
        try
        {
            texture = std::make_unique<Texture>(texturePath.string(), true);
        }
        catch (const std::exception&)
        {
            std::cerr << "Warning: using fallback color for "
                      << objPath.string() << '\n';
        }
    }
    else
    {
        std::cerr << "Warning: no usable texture exists for " << objPath.string()
                  << "; using fallback color.\n";
    }

    const Bounds centeredBounds{
        minimum - origin,
        maximum - origin};
    return std::make_shared<Model>(
        Mesh(vertices, indices),
        std::move(texture),
        fallbackDiffuseColor,
        centeredBounds);
}

