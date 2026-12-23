/* cf-test
purpose = "Discard a constrained-out specialization before requesting its exception condition."
clauses = ["temp.inst","except.spec"]
mode = "run"
result = 42
hosted = false
*/
template <class T> struct X {
  T a;
  int f() noexcept(T::missing)
    requires false;
  int f() noexcept { return a; }
};
int main() {
  X<int> x{42};
  static_assert(noexcept(x.f()));
  return x.f();
}
