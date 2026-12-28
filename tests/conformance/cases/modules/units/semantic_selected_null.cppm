export module semantic_selected_null;
template<decltype(nullptr) N> int get() { return N == nullptr ? 42 : 0; }
export inline int pick() { return get<nullptr>(); }
