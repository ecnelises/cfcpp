/* cf-test
purpose = "Reject substitution of a missing member type in an explicitly specified function template argument."
clauses = ["temp.arg.template", "temp.param"]
mode = "run"
result = 42
*/
template <class T, template <typename T::type> class F> int run(int) {
  return 1;
}
template <class T, template <int> class F> int run(...) { return 42; }
template <int> struct B {};
int main() { return run<int, B>(1); }
