/* cf-test
purpose = "Parse an unused constructor template without instantiating its initializer pack."
clauses = ["temp.variadic", "class.base.init"]
mode = "run"
result = 42
*/
struct X {
  X(int);
};
template <class... B> struct Mix : B... {
  template <class... T> Mix(T &&...v) : B(v)... {}
};
int main() { return sizeof(Mix<X>) > 0 ? 42 : 0; }
