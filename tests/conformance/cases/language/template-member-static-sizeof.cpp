/* cf-test
purpose = "Keep a complete declared type visible without instantiating its initializer."
clauses = ["temp.inst","temp.static","expr.sizeof"]
mode = "run"
result = 42
*/
struct Good {
  static constexpr int value = 42;
};
template <class T> struct S {
  static int x;
};
template <class T> int S<T>::x = T::value;
static_assert(sizeof(S<int>::x) == sizeof(int));
int main() { return S<Good>::x; }
