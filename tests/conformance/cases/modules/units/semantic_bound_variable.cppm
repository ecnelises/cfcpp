export module semantic_bound_variable;
export template<class T, T N> constexpr T score = 2;
template<> constexpr int score<int, 2> = 40;
