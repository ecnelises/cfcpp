/* cf-test
purpose = "Check a dependent template argument after function deduction in either argument order."
clauses = ["temp.arg.template", "temp.param"]
mode = "run"
result = 42
*/
template <int N> struct Box {
  static constexpr int value = N;
};
template <class T, template <T> class F> int select(T, F<10>) {
  return F<42>::value;
}
template <class T, template <T> class F> int reverse(F<10>, T) {
  return F<42>::value;
}
int main() {
  Box<10> b;
  return select(0, b) == 42 ? reverse(b, 0) : 1;
}
