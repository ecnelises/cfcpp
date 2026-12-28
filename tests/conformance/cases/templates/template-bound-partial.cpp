/* cf-test
purpose = "Match a template template parameter during partial specialization deduction."
clauses = ["temp.arg.template", "temp.param"]
mode = "run"
result = 42
*/
template <class T, class U> struct A {
  static constexpr int value = 1;
};
template <class T, template <T> class F> struct A<T, F<42>> {
  static constexpr int value = 42;
};
template <int> struct B {};
int main() { return A<int, B<42>>::value; }
