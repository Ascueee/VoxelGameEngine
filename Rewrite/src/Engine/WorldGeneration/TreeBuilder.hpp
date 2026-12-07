#pragma once
#include <StructureStorage.hpp>
#include <random>
#include <sstream>
#include <string>

struct Chunk;

class TreeBuilder{
    public:
        TreeBuilder();
        static void BuildTree(std::string treeName, Chunk& chunk, glm::vec3 voxelPos);
        static void BuildTrunk(Chunk& chunk, TreeStructure* tree, glm::vec3 voxelPos);
        static void BuildBranch(Chunk& chunk, TreeStructure* tree, glm::vec3 rootPos, glm::vec3 direction);
        static void BuildCanopy(Chunk& chunk, TreeStructure* tree, glm::vec3 rootPos);
    private:

};