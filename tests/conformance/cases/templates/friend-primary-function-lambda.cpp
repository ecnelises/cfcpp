/* cf-test
purpose = "Propagate the enclosing specialization access to a closure."
clauses = ["class.friend"]
mode = "run"
result = 42
*/
class X {
  template<class T> friend int f(T);
  static constexpr int n = 42;
};
template<class T> int f(T) {
  return [] { return X::n; }();
}
int main() { return f(2); }
