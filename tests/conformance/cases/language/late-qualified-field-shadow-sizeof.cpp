/* cf-test
purpose = "Select the directly declared field in sizeof."
clauses = ["expr.prim.id", "expr.sizeof"]
mode = "run"
result = 42
*/
template<class T> struct K {
  static constexpr int n = sizeof(T::x);
};
struct B {
private:
  int x;
};
struct A : B {
  int x;
};
int main() { return K<A>::n == sizeof(int) ? 42 : 0; }
