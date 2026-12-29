/* cf-test
purpose = "Reject applying sizeof directly to an enclosing bit-field."
clauses = ["dcl.type.decltype", "expr.sizeof"]
mode = "diagnose"
code = "E.bitfield.sizeof"
*/
struct A {
  unsigned n : 2;
  struct B {
    int f() {
      return sizeof(n) + 38; // cf-fail
    }
  };
};
int main() {
  using X = A::B;
  return X{}.f();
}
