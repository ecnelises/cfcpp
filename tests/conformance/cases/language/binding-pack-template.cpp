/* cf-test
purpose = "A templated entity can bind either a leading or a trailing pack with zero, one or several elements."
clauses = ["dcl.pre", "dcl.struct.bind", "temp.pre", "temp.variadic"]
mode = "constexpr"
years = [26]
*/
struct Three { int x, y, z; };
template<class T> constexpr int split(T t) {
  auto [x, y, z, ...empty] = t;
  auto [...first, last] = t;
  auto [head, ...rest] = t;
  static_assert(sizeof...(empty) == 0);
  static_assert(sizeof...(first) == 2 && sizeof...(rest) == 2);
  return (first + ...) + last + head + (rest + ...);
}
static_assert(split(Three{7, 9, 5}) == 42);
