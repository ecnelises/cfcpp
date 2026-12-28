/* cf-test
purpose = "Use the converted value of a structural template argument to index all three kinds of packs."
clauses = ["expr.prim.pack.index", "dcl.type.pack.index", "expr.const.const", "class.conv.fct"]
years = [26]
mode = "run"
result = 42
*/
namespace expr_test {
struct Index {
  int pos;
  constexpr operator int() const { return pos; }
};
template<Index I, int... Ns> constexpr auto pick() { return Ns...[I]; }
int run() { return pick<Index{1}, 0, 42, 3>(); }
} // namespace expr_test
namespace method_test {
struct Index {
  int pos;
  constexpr operator int() const { return pos; }
};
template<Index I, class... Ts> constexpr auto pick(Ts... xs) {
  return xs...[I];
}
int run() { return pick<Index{1}>(0, 42, 3); }
} // namespace method_test
namespace bound_test {
struct Index {
  int pos;
  constexpr operator int() const { return pos; }
};
template<Index I, class... Ts> using Pick = Ts...[I];
int run() {
  return sizeof(Pick<Index{1}, char, int, long long>) == sizeof(int) ? 42 : 0;
}
} // namespace bound_test
int main() {
  return expr_test::run() == 42 && method_test::run() == 42 &&
                 bound_test::run() == 42
             ? 42
             : 1;
}
