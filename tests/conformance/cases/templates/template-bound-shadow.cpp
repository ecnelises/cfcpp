/* cf-test
purpose = "Prefer an enclosing parameter to a global type of the same name in a nested head."
clauses = ["temp.arg.template", "temp.param"]
mode = "run"
result = 42
*/
using T = int;
template <class T, template <T> class F> struct A {
  int get() { return F<42>::value; }
};
template <long I> struct B {
  static constexpr int value = I;
};
int main() { return A<long, B>{}.get(); }
