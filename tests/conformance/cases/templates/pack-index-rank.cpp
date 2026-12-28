/* cf-test
purpose = "Rank candidate conversion functions against size_t, including inherited functions."
clauses = ["expr.prim.pack.index", "expr.const.const", "class.conv.fct"]
years = [26]
mode = "run"
result = 42
*/
namespace pick_test {
using Size = decltype(sizeof(int));
struct Index {
  constexpr operator int() const { return 0; }
  constexpr operator Size() const { return 1; }
};
template<class... T> constexpr auto elem(T... args) { return args...[Index{}]; }
int run() { return elem(1, 42); }
} // namespace pick_test
namespace goodbase_test {
struct Base {
  constexpr operator unsigned() const { return 1; }
};
struct Index : Base {};
template<class... T> constexpr auto elem(T... args) { return args...[Index{}]; }
int run() { return elem(1, 42); }
} // namespace goodbase_test
int main() {
  return pick_test::run() == 42 && goodbase_test::run() == 42 ? 42 : 1;
}
