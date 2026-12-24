/* cf-test
purpose = "Find a later class member from a static initializer template"
clauses = ["temp.inst", "temp.point", "class.static.data"]
mode = "run"
result = 42
*/
struct A {
  template <class T> static int f(T x) { return answer(x); }
  inline static int n = f(40);
  static int answer(int n) { return n + 2; }
};
int main() { return A::n; }
