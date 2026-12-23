/* cf-test
purpose = "Check an unevaluated function call without invoking the result destructor."
clauses = ["temp.inst","class.dtor"]
mode = "run"
result = 42
*/
template <class T> struct X {
  ~X() { T::missing(); }
};
X<int> g();
static_assert(requires { g(); });
int main() { return 42; }
