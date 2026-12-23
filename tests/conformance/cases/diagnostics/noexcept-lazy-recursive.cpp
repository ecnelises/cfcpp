/* cf-test
purpose = "Reject an exception specification depending on itself."
clauses = ["temp.inst","except.spec"]
mode = "diagnose"
code = "E.noexcept.recursive"
*/
template <class T> struct X {
  int run() noexcept(noexcept(run())) { return 42; } // cf-fail
};
int main() {
  X<int> x;
  return x.run();
}
