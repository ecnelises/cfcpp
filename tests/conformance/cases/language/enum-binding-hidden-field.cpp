/* cf-test
purpose = "Ignore the data member hiding an enum name."
clauses = ["dcl.type.elab", "basic.lookup.elab"]
mode = "run"
result = 42
*/
struct A {
  enum E { v = 42 };
  int E;
};
int main() {
  enum A::E e = A::v;
  return int(e);
}
