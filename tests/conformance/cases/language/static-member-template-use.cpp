/* cf-test
purpose = "Retain a member template instantiated in an inline variable initializer"
clauses = ["temp.inst", "temp.point", "class.static.data"]
mode = "run"
result = 42
*/
struct A {
  template <class T> static int f(T x) { return x + 2; }
  inline static int n = f(40);
};
int main() { return A::n; }
