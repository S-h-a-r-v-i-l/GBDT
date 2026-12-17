#pragma once
#include <cstdint>
#include <vector>
#include <span>

std::vector<std::vector<double>> find_all_feature_edges(
    std::span<const std::vector<double>>& features,
    size_t max_bin
);
std::vector<std::vector<uint8_t>> get_binned_features(
    std::span<const std::vector<double>>& all_feature_edges,
    std::span<const std::vector<double>>& features
);