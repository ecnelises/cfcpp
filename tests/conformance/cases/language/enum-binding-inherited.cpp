/* cf-test
purpose = "Find an enum in a public base."
clauses = ["dcl.type.elab", "class.member.lookup"]
mode = "run"
result = 42
*/
struct A {
  enum E { v = 42 };
};
struct D : A {};
int main() {
  enum D::E e = D::v;
  return int(e);
}
