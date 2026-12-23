/* cf-test
purpose = "Discard a constrained-out member before checking its dependent exception specification"
clauses = ["temp.inst","except.spec","temp.constr"]
mode = "run"
result = 42
hosted = false
*/
template <class T> struct S {
  int read(T t) noexcept(noexcept(t.get()))
    requires requires { t.get(); }
  {
    return t.get();
  }
  int read(T t)
    requires(!requires { t.get(); })
  {
    return t;
  }
};
int main() {
  S<int> a;
  return a.read(42);
}
