/* cf-test
purpose = "Allow an alias in the qualifier of an enum name."
clauses = ["dcl.type.elab", "dcl.typedef"]
mode = "run"
result = 42
*/
struct A {
  enum E { v = 42 };
};
using B = A;
using X = enum B::E;
int main() {
  X x = B::v;
  return x;
}
