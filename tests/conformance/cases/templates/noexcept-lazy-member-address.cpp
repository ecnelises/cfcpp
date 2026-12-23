/* cf-test
purpose = "Resolve an exception condition in a pointer to a nonthrowing const member."
clauses = ["temp.inst","except.spec"]
mode = "run"
result = 42
hosted = false
*/
template <bool B> struct X {
  int f() const noexcept(B) { return 42; }
};
int main() {
  int (X<true>::*p)() const noexcept = &X<true>::f;
  X<true> x;
  return (x.*p)();
}
