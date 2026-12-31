/* cf-test
purpose = "Find an unscoped enumerator in a base type through a pointer."
clauses = ["module.import", "expr.ref", "dcl.enum"]
mode = "run"
result = 42
units = ["units/semantic_path_enum.cppm"]
*/
import semantic_path_enum;

struct Base {
  enum Kind { active = 42 };
};
struct D : Base {
  int active = 1;
};
int main() {
  D d;
  return mode(&d);
}
