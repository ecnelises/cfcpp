export module semantic_selected_real;
template<double N> int get() { return int(N); }
export inline int call() { return get<42.25>(); }
