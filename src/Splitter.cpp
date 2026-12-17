#include "Histogram.h"
#include "Config.h"
#include <cstddef>

template <typename T>
std::vector<T>& operator+=(std::vector<T>& lhs, const std::vector<T>& rhs) {
    assert(lhs.size() == rhs.size() && "Vectors must be the same size");
    for (std::size_t i = 0; i < lhs.size(); ++i) {
        lhs[i] += rhs[i];
    }
    return lhs;
}

std::pair<size_t, double>
compute_best_split(
    Config config,
    std::vector<Histogram>& histograms,
    double parent_score
){
    /*  histograms is a list of histograms
        Each histogram object has a vector called all_features_histograms
        for each feature, there are splits inside that feature
        I have to take a histogram, go through it
        Find all possible splits for each feature
        Then do the same for all other histograms
        Then I sum up each feature's gains
        Lets say I have 2 Histogram in histograms. each histogram has an "age" feature and a "sqft" feature
        I go through the first histogram, find all the splits in age feature and all the splits in sqft feature
        I go through the second histogram now. I find all the splits in age feature, and add them to my previous
        splits of the age feature. by that I mean we have the gains of age feature 1, add the gains of age feature 2 to them
        do this for all features

        ideas. we loop through histograms
        I have code in histogram.cpp that, when given an empty list and part of the all_feature_histograms,
        will give me back a list full of the gains at each split point
        I should first create a method that just goes through an entire histogram and compiles all of the "feature_splits"
        then I just have my splitter maintain that

        design wise, maybe this should be a strided vector

        I'll create an accumulate_gains function too, that will simplify everything
        
    */
}