/* cf-test
purpose = "Treat a failed conversion or out-of-range value as a failed indexing requirement."
clauses = ["expr.prim.pack.index", "expr.const.const", "class.conv.fct"]
years = [26]
mode = "run"
result = 42
*/
namespace cond_test {
struct Yes {
  constexpr operator int() const { return 1; }
};
struct No {
  explicit constexpr operator int() const { return 1; }
};
template<class I, class... T>
concept Fits = requires(T... x) { x...[I{}]; };
static_assert(!Fits<No, int, long> && Fits<Yes, char, int> && !Fits<Yes, char>);
int run() { return 42; }
} // namespace cond_test
namespace take_test {
struct Index {
  constexpr operator unsigned() const { return 1; }
};
template<class... T>
concept Fits = requires(T... x) { x...[Index{}]; };
int run() { return Fits<int, char> && !Fits<int> ? 42 : 0; }
} // namespace take_test
int main() { return cond_test::run() == 42 && take_test::run() == 42 ? 42 : 1; }
