/* cf-test
purpose = "A selected member's dependent exception condition is required by a call."
clauses = ["temp.inst","except.spec"]
mode = "diagnose"
code = "E.lookup.name"
*/
template <class T> struct X {
  int bad() noexcept(T::missing) { return 42; } // cf-fail
};
int main() {
  X<int> x;
  return x.bad();
}
