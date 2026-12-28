/* cf-test
purpose = "Accept a structural class argument for the enclosing constant parameter type."
clauses = ["temp.arg.template", "temp.param"]
mode = "run"
result = 42
*/
struct Count {
  int n;
};
template <Count C> struct Box {
  static constexpr int value = C.n;
};
template <class T, template <T> class F> int run() { return F<T{42}>::value; }
int main() { return run<Count, Box>(); }
