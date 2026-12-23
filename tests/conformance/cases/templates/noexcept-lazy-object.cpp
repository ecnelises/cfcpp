/* cf-test
purpose = "Preserve the implicit object of a const member while evaluating its exception condition."
clauses = ["temp.inst","except.spec"]
mode = "run"
result = 42
hosted = false
*/
template <class T> struct X {
  T x;
  int get() const noexcept(sizeof(this->x) == sizeof(T)) { return x; }
};
int main() {
  X<int> x{42};
  static_assert(noexcept(x.get()));
  return x.get();
}
