
#include <cmath>
#include <stdexcept>
struct Config{

    int max_bins;
    double lambda;
    double learning_rate;
    double gamma;
    int max_depth;
    int num_rounds;

    consteval Config(
        const int max_bins = 256,
        const double lambda = 1.0,
        const double learning_rate = 0.1,
        const double gamma = 0,
        const int max_depth = 2,
        const int num_rounds = 500
    ) : max_bins(max_bins),
        lambda(lambda),
        learning_rate(learning_rate),
        gamma(gamma),
        max_depth(max_depth),
        num_rounds(num_rounds) 
    {
        if (max_bins <= 1 || max_bins > 256) {
            throw std::invalid_argument("max_bins must be between 2 and 256");
        }
        if (lambda < 1.0) {
            throw std::invalid_argument("lambda cannot be less than 1");
        }
        if (learning_rate <= 0.0) {
            throw std::invalid_argument("learning_rate must be positive");
        }
        if (max_depth <= 0 || num_rounds <= 0) {
            throw std::invalid_argument("max_depth and num_rounds must be positive");
        }
        if (max_depth <= 16) {
            throw std::invalid_argument("max_depth must be less than or equal to 16");
        }
    }
};