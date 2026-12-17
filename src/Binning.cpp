#include "Binning.h"
#include <algorithm>
#include <cassert>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <iterator>
#include <limits>
#include <numeric>
#include <string>
#include <format>

namespace{

struct ValueCount{
    double value;
    size_t count;

    const std::string toString(){
        return std::format("({}, {})", value, count);
    }
};

// takes a column from the original table, condenses it into a vector of valuecounts
std::vector<ValueCount> 
make_valuecount_feature(
    std::span<const double> feature
){
    assert(!std::ranges::any_of(feature, [](double x) {
        return std::isnan(x);
    }));
    if(feature.empty()) return {};

    std::vector<double> sorted_feature(feature.begin(), feature.end());
    std::ranges::sort(sorted_feature.begin(), sorted_feature.end());

    std::vector<ValueCount> ret_vec;

    double last_val = sorted_feature[0];
    size_t start_index = 0;
    for(size_t i = 0; i < sorted_feature.size(); i++){
        double curr_val = sorted_feature[i];
        if(last_val != curr_val){
            ret_vec.push_back(ValueCount{last_val, i - start_index});
            start_index = i;
            last_val = curr_val;
        }
    }
    ret_vec.push_back(ValueCount{last_val, sorted_feature.size() - start_index});
    return ret_vec;
}

// for every value in the feature, we assign it a bin. return vec has size num_rows
std::vector<uint8_t> 
bin_feature(
    const std::vector<double>& edges, 
    const std::vector<double>& feature
){
    assert(!edges.empty());
    assert(edges.size() <= 256);

    std::vector<uint8_t> bin_assignments;
    bin_assignments.reserve(feature.size());

    std::ranges::transform(feature, std::back_inserter(bin_assignments), 
        [&edges](double feat){
            auto it = std::ranges::lower_bound(edges, feat);
            return static_cast<uint8_t>(it - edges.begin());    
        }
    );
    return bin_assignments;
}

// get back the edges for each bin, length is num_bins
std::vector<double> 
compute_feature_edges(
    std::span<const ValueCount> pairs, 
    std::size_t max_bin){
    assert(max_bin != 0);
    assert(!pairs.empty());
    if(pairs.size() <= max_bin){
        std::vector<double> edges;
        for(size_t i = 0; i < pairs.size() - 1; i++){
            edges.push_back(std::midpoint(pairs[i].value, pairs[i+1].value));
        }
        edges.push_back(std::numeric_limits<double>::infinity());
        return edges;
    }  

    size_t total_rows = std::accumulate(
        pairs.begin(),
        pairs.end(),
        std::size_t{0},
        [](size_t acc, const ValueCount& pair){
            return acc + pair.count;
        }
    );

    double target = static_cast<double>(total_rows)/max_bin;
    std::vector<bool> is_big(pairs.size());
    size_t big_rows = 0;
    size_t num_big = 0;
    for(size_t i = 0; i < pairs.size(); i++){
        if(static_cast<double>(pairs[i].count) >= target){
            is_big[i] = 1;
            big_rows += pairs[i].count;
            num_big++;
        }
    }
    assert(num_big <= max_bin);
    size_t rows_left = total_rows - big_rows;
    size_t bins_left = max_bin - num_big;
    assert(bins_left != 0);
    target = static_cast<double>(rows_left)/bins_left;

    size_t bin_count = 0;
    std::vector<double> edges;
    for(size_t i = 0; i < pairs.size() - 1; i++){
        bin_count += pairs[i].count;
        if(!is_big[i]) rows_left -= pairs[i].count;
        bool should_close = static_cast<double>(bin_count) >= target || is_big[i] || (is_big[i + 1] && static_cast<double>(bin_count) >= std::fmax(1.0, target/2));
        if(should_close){
            edges.push_back(std::midpoint(pairs[i].value, pairs[i+1].value));
            bin_count = 0;
            if(bins_left != 0 && !is_big[i]){
                --bins_left;
                if(bins_left > 0) target = static_cast<double>(rows_left)/bins_left;
            }
            if(edges.size() >= max_bin - 1) break;
        }
    }
    edges.push_back(std::numeric_limits<double>::infinity());
    return edges;
}
}

// Returns the bin edges vector for each feature using max_bin(max is 256)
// No NaNs, valid max_bin(0-256)
std::vector<std::vector<double>> compute_all_feature_edges(std::span<const std::vector<double>> features, size_t max_bin){
    assert(max_bin <= 256);
    assert(max_bin > 0);
    std::vector<std::vector<double>> all_feature_edges;
    all_feature_edges.reserve(features.size());
    for(const auto& feature: features){
        all_feature_edges.push_back(compute_feature_edges(make_valuecount_feature(feature), max_bin));
    }
    return all_feature_edges;
}

// No NaNs, all_feature_edges and features must be parallel
std::vector<std::vector<uint8_t>> bin_all_features(std::span<const std::vector<double>> all_feature_edges, std::span<const std::vector<double>> features){
    assert(all_feature_edges.size() == features.size());
    
    std::vector<std::vector<uint8_t>> all_feature_bin_assignments;
    all_feature_bin_assignments.reserve(features.size());
    
    for(size_t i = 0; i < all_feature_edges.size(); i++){
        all_feature_bin_assignments.push_back(bin_feature(all_feature_edges[i], features[i]));
    }
    return all_feature_bin_assignments;
}



