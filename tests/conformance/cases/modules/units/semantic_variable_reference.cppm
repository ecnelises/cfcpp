export module semantic_variable_reference;
export int left = 1;
export int right = 1;
export template<int &R> constexpr int score = 2;
template<> constexpr int score<left> = 40;
