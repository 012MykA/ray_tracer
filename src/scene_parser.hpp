#pragma once

#include <filesystem>

#include "camera.hpp"
#include "hittable_list.hpp"

bool ParseScene(const std::filesystem::path& filename, HittableList& world);

bool ParseCamera(const std::filesystem::path& filename, Camera& cam);
