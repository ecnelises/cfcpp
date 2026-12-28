export module semantic_deduced_variable;
export template<auto N> constexpr int score = 2;
template<> constexpr int score<42> = 40;
