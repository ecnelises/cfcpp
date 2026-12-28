/* cf-test
purpose = "Apply lvalue-to-rvalue conversion to a reference result or an index naming a constant object."
clauses = ["expr.prim.pack.index", "expr.const.const", "class.conv.fct"]
years = [26]
mode = "run"
result = 42
*/
namespace ref_test {
struct Index {
  unsigned n;
  constexpr operator const unsigned &() const { return n; }
};
constexpr Index slot{1};
template<class... T> constexpr auto elem(T... args) { return args...[slot]; }
int run() { return elem(1, 42); }
} // namespace ref_test
namespace var_test {
struct Index {
  constexpr operator unsigned() const { return 1; }
};
constexpr Index at{};
template<class... T> constexpr auto elem(T... args) { return args...[at]; }
int run() { return elem(1, 42); }
} // namespace var_test
int main() { return ref_test::run() == 42 && var_test::run() == 42 ? 42 : 1; }
