/* cf-test
purpose = "Fold sizeof on the field in a class template."
clauses = ["expr.prim.id", "expr.sizeof"]
mode = "run"
result = 42
*/
template<class T> struct K {
  static constexpr int n = sizeof(T::x);
};
struct A {
  int x;
};
int main() { return K<A>::n == sizeof(int) ? 42 : 0; }
