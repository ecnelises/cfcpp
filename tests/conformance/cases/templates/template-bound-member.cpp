/* cf-test
purpose = "Resolve a member of a previously bound class as the type of an inner constant parameter."
clauses = ["temp.arg.template", "temp.param"]
mode = "run"
result = 42
*/
struct Kind {
  using type = int;
};
template <class T, template <typename T::type> class F> struct A {
  int get() { return F<42>::value; }
};
template <int I> struct B {
  static constexpr int value = I;
};
int main() { return A<Kind, B>{}.get(); }
