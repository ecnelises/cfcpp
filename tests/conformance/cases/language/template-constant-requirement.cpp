/* cf-test
purpose = "Evaluate a constant template argument inside an unevaluated requirement."
clauses = ["temp.arg.nontype", "expr.prim.req", "temp.inst"]
mode = "run"
result = 42
*/
template <bool> struct Test {
  static constexpr bool value = true;
};
template <int N> struct Policy {
  static constexpr bool usable() { return N > 0; }
  static constexpr bool unused() {
    static_assert(N == 0);
    return false;
  }
};
template <class T>
concept Enabled = requires {
  T::unused();
  Test<T::usable()>::value;
};
static_assert(Enabled<Policy<1>>);
int main() { return 42; }
