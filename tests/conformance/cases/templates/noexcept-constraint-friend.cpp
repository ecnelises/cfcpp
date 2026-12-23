/* cf-test
purpose = "Do not instantiate the exception specification of a discarded hidden friend"
clauses = ["temp.inst","except.spec","temp.constr"]
mode = "run"
result = 42
hosted = false
*/
template <class T> struct S {
  T v;
  friend void touch(const S &i) noexcept(noexcept(i.v.touch()))
    requires requires { i.v.touch(); }
  {
    i.v.touch();
  }
};
int main() {
  S<int> a{42};
  return a.v;
}
