/* cf-test
purpose = "Operands of dependent expressions are not pointer or reference declarators."
clauses = ["temp.local"]
mode = "constexpr"
*/
struct Enabled { static constexpr bool value = true; };
template<class T, int N, int M> constexpr int multiply() {
  if (T::value && N) {
    if (N & M) return N * M;
  }
  return 0;
}
static_assert(multiply<Enabled, 6, 7>() == 42);
