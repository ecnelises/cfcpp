/* cf-test
purpose = "Select the befriended pointer overload."
clauses = ["class.friend"]
mode = "run"
result = 42
*/
class X {
  template<class T> friend int f(T *);
  static constexpr int n = 42;
};
template<class T> int f(T) { return 1; }
template<class T> int f(T *) { return X::n; }
int main() {
  int a;
  return f(&a);
}
