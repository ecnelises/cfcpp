/* cf-test
purpose = "Allow a local class in the specialization to use its access."
clauses = ["class.friend"]
mode = "run"
result = 42
*/
class X {
  template<class T> friend int f(T);
  static constexpr int n = 42;
};
template<class T> int f(T) {
  struct B {
    int g() { return X::n; }
  };
  return B{}.g();
}
int main() { return f(2); }
