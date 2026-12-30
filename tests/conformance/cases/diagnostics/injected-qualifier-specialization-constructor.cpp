/* cf-test
purpose = "Reject the terminal constructor name as a type."
clauses = ["temp.local"]
mode = "diagnose"
code = "E.lookup.type"
*/
template<class T> struct Box {
  using Value = T;
  static constexpr T k = 42;
  template<int I> static int f() { return I; }
};
int main() {
  Box<int>::Box b; // cf-fail
  return b.k;
}
