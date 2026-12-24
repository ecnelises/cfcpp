/* cf-test
purpose = "Share a member function specialization between two initializers"
clauses = ["temp.inst", "temp.point", "class.static.data"]
mode = "run"
result = 42
*/
struct A {
  template <class T> static int f(T x) { return x + 2; }
  inline static int a = f(40), b = f(40);
};
int main() { return A::a == 42 ? A::b : 0; }
