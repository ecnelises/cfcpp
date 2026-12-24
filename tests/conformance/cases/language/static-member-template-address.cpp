/* cf-test
purpose = "Materialize the specialization named by a static function pointer"
clauses = ["temp.inst", "temp.point", "class.static.data"]
mode = "run"
result = 42
*/
struct A {
  template <class T> static int f(T x) { return x + 2; }
  inline static auto p = &A::f<int>;
};
int main() { return A::p(40); }
