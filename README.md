# GBDT

A gradient boosted decision tree library written from scratch in modern C++ (C++20), with a focus on cache-friendly data layout and fast histogram-based training.

This is a ground-up rewrite of [homemadeGBT](https://github.com/S-h-a-r-v-i-l/homemadeGBT), my Python/Numba implementation, using the same core design: second-order (gradient and Hessian) boosting, a log-cosh loss, quantile-style feature binning and histogram split search.

> **Status: work in progress.** Binning, the loss, gradient/Hessian histograms and split-gain computation are implemented. Split selection, tree construction and the boosting loop are next. The executable currently builds and runs as a stub.

## Design

**Log-cosh loss** (`src/Loss.cpp`). For a residual $r = \hat{y} - y$, the loss $\log\cosh(r)$ has gradient $g = \tanh(r)$ and Hessian $h = 1 - \tanh^2(r)$. Each row's pair is stored as a small `Jet2` struct (`src/Jet2.h`) that supports `+=` and `-`, so histograms and running sums are just sums of `Jet2`s.

**Binning** (`src/Binning.cpp`). Each feature is condensed into sorted (value, count) pairs, then bin edges are chosen greedily so bins hold roughly equal numbers of rows:

- If a feature has no more unique values than `max_bins`, every value gets its own bin.
- Values that appear often enough to fill a bin on their own are isolated into their own bin, and the remaining rows are spread evenly over the bins that are left.
- Edges sit at midpoints between neighbouring values, with $+\infty$ closing the last bin.

With at most 256 bins, every bin index fits in a `uint8_t`, which keeps the binned feature matrix small.

**Histograms** (`src/Histogram.h`). For a node, the histograms of all features are laid out back to back in one contiguous `std::vector<Jet2>`, with an offset table marking where each feature starts. Building them is a single pass over each feature's bin indices, and scanning them for splits walks memory in order.

**Split gain** (`src/Histogram.h`). For each bin boundary, a running prefix sum gives the left totals $(G_L, H_L)$ and the right totals follow by subtraction. The child term of the XGBoost gain is

$$
\frac{G_L^2}{H_L + \lambda} + \frac{G_R^2}{H_R + \lambda}
$$

computed for every candidate split of every feature into one flat buffer.

**Config** (`src/Config.h`). Hyperparameters (`max_bins`, `lambda`, `learning_rate`, `gamma`, `max_depth`, `num_rounds`) live in a `consteval` struct, so invalid settings are rejected at compile time.

`design.md` describes the full data pipeline and variable naming:

```
CSV -> features + y_raw -> y (scaled by std) -> bins + bin edges
y_pred + y -> row gradients/Hessians -> histograms -> split gains
-> best (feature, bin) -> node assignments -> ... -> leaf weights
```

## Roadmap

- [x] Feature binning (up to 256 bins, `uint8_t` bin indices)
- [x] Log-cosh gradients and Hessians
- [x] Contiguous per-node feature histograms
- [x] Child-gain computation for every candidate split
- [ ] Pick the best split across features and nodes
- [ ] Node assignment and full tree construction
- [ ] Leaf weights and the boosting loop
- [ ] CSV data loader
- [ ] Prediction

## Building

Requirements: a C++20 compiler with `<format>` support (for example GCC 13 or newer) and CMake 3.22+.

```bash
git clone https://github.com/S-h-a-r-v-i-l/GBDT.git
cd GBDT

# Release: optimized for the local CPU (-march=native)
cmake -S . -B build-release -DCMAKE_BUILD_TYPE=Release
cmake --build build-release
./build-release/GBT

# Debug: AddressSanitizer, UndefinedBehaviorSanitizer and libstdc++ bounds checks
cmake -S . -B build-debug -DCMAKE_BUILD_TYPE=Debug
cmake --build build-debug
```

Every build compiles with `-Wall -Wextra -Wconversion -Wshadow`. The repository's `.clangd` points clangd at `build-debug/compile_commands.json`.

## Project structure

```
src/
├── main.cpp        # entry point (stub for now)
├── Config.h        # compile-time validated hyperparameters
├── Jet2.h          # gradient/Hessian pair
├── Loss.cpp/.h     # log-cosh gradients and Hessians
├── Binning.cpp/.h  # bin edges and per-feature bin assignment
├── Histogram.h     # contiguous histograms and split-gain computation
├── Splitter.cpp    # best-split selection (in progress)
└── DataLoader.cpp  # CSV loading (planned)
design.md           # pipeline and naming notes
CMakeLists.txt
```

## References

- J. H. Friedman, "Greedy Function Approximation: A Gradient Boosting Machine," *Annals of Statistics*, 2001.
- T. Chen and C. Guestrin, "XGBoost: A Scalable Tree Boosting System," *KDD*, 2016.
- G. Ke et al., "LightGBM: A Highly Efficient Gradient Boosting Decision Tree," *NeurIPS*, 2017.
