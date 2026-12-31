/* cf-test
purpose = "Select distinct base subobjects with colliding field names."
clauses = ["module.import", "expr.ref", "class.member.lookup"]
mode = "run"
result = 42
units = ["units/semantic_path_bases.cppm"]
*/
import semantic_path_bases;

struct A {
  int n = 40;
};
struct B {
  int n = 2;
};
struct D : A, B {
  int n = -1;
};
int main() {
  D d;
  return sum(d);
}
