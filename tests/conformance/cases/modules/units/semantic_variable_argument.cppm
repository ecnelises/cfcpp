export module semantic_variable_argument;
export namespace lib {
template<class T, auto V> constexpr int score = 2;
using Item = double;
} // namespace lib
using Item = int;
template<> constexpr int lib::score<Item, 42> = 40;
