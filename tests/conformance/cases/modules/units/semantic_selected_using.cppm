export module semantic_selected_using;
namespace inner {
template<class T> int plus(T n) { return int(n) + 2; }
} // namespace inner
using inner::plus;
export inline int call(int n) { return plus(n); }
