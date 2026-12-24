/* cf-test
purpose = "Use the completed layout in an inline variable initializer template"
clauses = ["temp.inst", "temp.point", "class.static.data"]
mode = "run"
result = 42
*/
struct A {
  template <class T> static int f(T x) { return x + sizeof(A); }
  inline static int n = f(0);
  int a[3];
};
int main() { return A::n == sizeof(A) ? 42 : 0; }
