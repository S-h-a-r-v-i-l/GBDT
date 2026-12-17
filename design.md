Responsibilities:
- Handle bins
- Handle Gradients and Hessians
- Use both of the above to create histograms
- Use histograms to find split (gain formula)
- Use split to then get node assignments
- Eventually create a whole tree and find leaf weights

Function tree

main
- load_CSV(path): features, y_raw
    - Read CSV, extract columns and reformat to features and y_raw
- compute_all_feature_edges, bin_all_features: all_feature_edges, all_feature_bin_assignments
    - make_valuecount_feature
        - takes individual feature row, and condenses into vector of pairs of value and count
    - bin_feature
        - takes a feature and an edge and describes which bin each value in a feature falls in
    - compute_feature_edges
        - Greedily finds the edges for each bin, infinity used as sentinel for last bin
    - ValueCount
        - Struct used to represent a value and how many times it appears in the feature
- get_all_feature_histograms: all_feature_histograms
    - create_feature_histogram
        - using the bin_assignmetns of a feature, sum Jet2s, get back vector of Jet2


Variable names and meanings:

y_raw: The original target column, unscaled
all_features: A vector of vectors, each inner vector is its own feature
y: The target/output column, after scaling by std
scaling_factor: the standard deviation of y_raw

feature_bins: Same shape as all_features but all values are replaced by which bin they fall in
feature_bin_edges: number of rows equal to num features, each vector is of feature's bincount-1

y_pred: The predictions made by the model, initial value of mean y
Jet2: The gradient and hessian pair at a row, this is a struct
row_jets: a vector of Jet2, describing the gradient and hessian at every row

buffered_gram: preallocated vector of vectors that has strided data alloc
- quick design overview, for each feature there is a vector
- that vector has the histograms layed flat in the memory

split_bins: for each feature, the chosen bin to split. upperbound inclusive (so 5 would be >= 5)
split_gains: for each feature, the gain of the chosen bin

chosen_feature_index: Whichever feature was chosen, the index from all_features that corresponds
split_bin: The one bin that was chosen for the split
split_gain: The gain associated with the split
node_assignments: a vector that decides where each row of the tree goes (which node)


Data Pipeline:
CSV --(cleaning)--> all_features + y_raw
y_raw --(normalization)--> y(scale normalized directly) + scaling_factor
all_features --(binning step)--> feature_bins + feature_bin_edges
y_pred + y --(loss differentiating)--> row_jets
row_jets + feature_bins + node_assignments + depth --(histogram step)--> buffered_gram
buffered_gram + depth --(split step)--> split_bins + split_gains
split_bins + split_gains --(comparing gains step)--> chosen_feature_index + split_bin + split_gain
split_bin + chosen_feature_index + feature_bins + node_assignments --(node assignment step)--> node_assignments

Once it reaches max_depth/stop early --------------------------------------------------------------

(per node) 

