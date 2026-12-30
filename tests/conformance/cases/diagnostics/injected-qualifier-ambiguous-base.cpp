/* cf-test
purpose = "Reject ambiguity between different inherited specializations."
clauses = ["temp.local"]
mode = "diagnose"
code = "E.class.ambiguous"
*/
template<class T> struct Box {
  using Value = T;
  static constexpr T k = 42;
  template<int I> static int f() { return I; }
};
struct D : Box<int>, Box<long> {};
int main() { return D::Box::k; } // cf-fail
