/* cf-test
purpose = "Expand the arguments of a member template used by a static initializer"
clauses = ["temp.inst", "temp.point", "class.static.data"]
mode = "run"
result = 42
*/
struct A {
  template <class... T> static int f(T... x) { return (x + ...); }
  inline static int n = f(36, 5, 1);
};
int main() { return A::n; }
