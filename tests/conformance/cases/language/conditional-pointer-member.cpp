/* cf-test
purpose = "A base member pointer can select its offset in a derived-class conditional"
clauses = ["expr.type","conv.mem","expr.cond"]
mode = "run"
result = 42
*/
struct A {
  int first;
};
struct B {
  int second;
};
struct D : A, B {
  int third;
};
int main() {
  D d{{1}, {42}, 7};
  auto p = true ? &B::second : &D::third;
  return d.*p;
}
