/* cf-test
purpose = "A class template member used only from a static aggregate initializer has a callable definition"
clauses = ["temp.inst","class.static.data"]
mode = "run"
result = 42
*/
struct Ops {
  int (*run)(int) noexcept;
};
template <class T> struct Value {
  static int calc(int i) noexcept { return i + 2; }
  static inline constexpr Ops ops{&calc};
};
int main() { return Value<long>::ops.run(40); }
