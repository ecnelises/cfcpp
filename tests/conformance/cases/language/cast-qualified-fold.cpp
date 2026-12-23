/* cf-test
purpose = "Folding conversions over a qualified template call retains the expression interpretation"
clauses = ["expr.type.conv","expr.prim.fold"]
mode = "run"
result = 42
*/
namespace N {
template <int K> constexpr int g(int x) { return K + x; }
} // namespace N
template <int... I> constexpr bool valid() {
  return (bool(N::g<I>(1) > 0) && ...);
}
static_assert(valid<1, 2, 3>() && !valid<1, -1, 2>());
int main() { return 42; }
