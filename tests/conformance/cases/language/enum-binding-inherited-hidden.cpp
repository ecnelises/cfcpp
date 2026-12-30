/* cf-test
purpose = "Preserve base type lookup past a field in the derived class."
clauses = ["dcl.type.elab", "class.member.lookup"]
mode = "run"
result = 42
*/
struct A {
  enum E { v = 42 };
};
struct D : A {
  int E;
};
int main() {
  enum D::E e = A::v;
  return int(e);
}
