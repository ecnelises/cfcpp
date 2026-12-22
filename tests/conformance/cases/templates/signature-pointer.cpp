/* cf-test
purpose = "A function pointer parameter deduces its result and argument types"
clauses = ["temp.deduct.type"]
mode = "run"
result = 42
*/
template <class R, class... A> constexpr int size(R (*p)(A...)) {
  return sizeof...(A);
}
int g(char, long) { return 0; }
static_assert(size(&g) == 2);
int main() { return 42; }
