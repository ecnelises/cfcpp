/* cf-test
purpose = "A default argument may use a constant parameter of the surrounding template."
clauses = ["temp.local"]
mode = "constexpr"
*/
template<int N> constexpr int read(int x = N) {
  auto plus = [](int y = N) { return y; };
  return x + plus();
}
static_assert(read<21>() == 42);
