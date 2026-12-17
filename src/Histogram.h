#pragma once
#include "Jet2.h"
#include <vector>
#include <cstddef>
#include <cstdint>
#include <cassert>

struct Histogram{

    /*
        all_feature_histograms is all the histograms for a leaf layed out in memory like this
        hist1, hist2, hist3
        and each hist is not its own vector object, its actually just the histogram layed out
        see that histograms are identical, just the values inside of them are arranged differnt/ are different
        we only need to know the number of bins, since histograms are just a row of jet2 objects
        so really the all_feature_histograms looks like this
        (bin1_bin2_bin3_bin4_bin5)(bin1_bin2_bin3_bin4_bin5)(bin1_bin2_bin3_bin4_bin5)
        all adjacent in memory
    */

    std::vector<Jet2> all_feature_histograms;
    std::vector<size_t> feature_starts;
    Jet2 totalJet2;
    size_t row_count;

    // Creates the space taken by each feature's histogram
    // we store the starts of all the features, and between 2 feature starts are where all the
    // bins for a given feature lie
    void allocate_all_feature_histograms(
        const std::vector<std::vector<double>>& all_feature_edges
    ){
        all_feature_histograms.clear();
        feature_starts.clear();
        feature_starts.reserve(all_feature_edges.size() + 1);

        size_t offset = 0;
        for(size_t i = 0; i < all_feature_edges.size(); i++){
            feature_starts.push_back(offset);
            offset += all_feature_edges[i].size();
        }
        feature_starts.push_back(offset);
        all_feature_histograms.resize(offset);
    }

    // takes in vector of vectors where each inner vector is an entire column from table
    // for each feature it creates the given histogram
    void populate_all_feature_histograms(
        const std::vector<std::vector<uint8_t>>& all_feature_bin_assignments,
        const std::vector<Jet2>& row_jets
    ){
        
        for(size_t i = 0; i < all_feature_bin_assignments.size(); i++){
            assert(all_feature_bin_assignments[i].size() == row_jets.size());
            for(size_t j = 0; j < all_feature_bin_assignments[i].size(); j++){
                all_feature_histograms[feature_starts[i] + all_feature_bin_assignments[i][j]] += row_jets[j];
            }
        }
    }
 
    // Returns the gains at eachs split point for a feature
    // IMPORTANT: THESE ARE CHILD GAINS, NOT FULL GAIN
    void compute_feature_child_gains(
        std::span<const Jet2> feature_histogram,
        std::span<double> child_gains,
        const double lambda
    ) const {
        assert(feature_histogram.size() > 0);
        assert(child_gains.size() == feature_histogram.size() - 1);
        
        Jet2 cumJet2;
        Jet2 totalJet2;
        for(size_t i = 0; i < feature_histogram.size(); i++){
            totalJet2 += feature_histogram[i];
        }
        for(size_t i = 0; i < feature_histogram.size()-1; i++){
            cumJet2 += feature_histogram[i];
            Jet2 rightJet2 = totalJet2 - cumJet2;
            child_gains[i] = (cumJet2.gradient * cumJet2.gradient)/(cumJet2.hessian + lambda)
                                + (rightJet2.gradient * rightJet2.gradient)/(rightJet2.hessian + lambda);
        }
    }

    std::pair<std::vector<double>, std::vector<size_t>>
    compute_histogram_child_gains(
        const double lambda
    ) const {
        std::vector<double> histogram_child_gains;
        std::vector<size_t> gain_feature_starts;
        histogram_child_gains.resize(feature_starts[feature_starts.size()-1] - feature_starts.size() + 1);
        gain_feature_starts.reserve(feature_starts.size());
        size_t buffer = 0;
        for(size_t i = 0; i < feature_starts.size() - 1; i++){
            gain_feature_starts.push_back(buffer);
            size_t distance = feature_starts[i+1] - feature_starts[i] - 1;
            compute_feature_child_gains(std::span(all_feature_histograms).subspan(feature_starts[i], feature_starts[i+1]),
                                        std::span(histogram_child_gains).subspan(buffer, distance), lambda);
            buffer += distance;
        }
        gain_feature_starts.push_back(buffer);
        return {std::move(histogram_child_gains), std::move(gain_feature_starts)};
    }

    //lets reformat the above so we dont continuously recompute gain_feature_starts

};
