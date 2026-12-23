/* cf-test
purpose = "A losing member overload does not instantiate its exception condition."
clauses = ["temp.inst","except.spec"]
mode = "run"
result = 42
hosted = false
*/
template <class T> struct X {
  int pick(long) noexcept(T::missing);
  int pick(int n) { return n; }
};
int main() {
  X<int> x;
  return x.pick(42);
}
