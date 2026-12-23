/* cf-test
purpose = "Evaluate each constant in a template pack under decltype."
clauses = ["temp.arg.nontype", "dcl.type.decltype", "temp.variadic"]
mode = "run"
result = 42
*/
template <int... N> struct Values {
  static constexpr int sum = (0 + ... + N);
};
template <int N> struct Source {
  static constexpr int read() { return N; }
};
template <class T>
using Result = decltype(Values<T::read(), Source<2>::read()>{});
int main() { return Result<Source<40>>::sum; }
