export module semantic_deduced_variables;
export template<auto V> constexpr int score = 1;
template<> constexpr int score<42u> = 2;
template<> constexpr int score<42> = 40;
