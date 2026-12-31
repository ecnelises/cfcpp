/* cf-test
purpose = "Substitute a template parameter as the base class qualifier."
clauses = ["module.import", "expr.ref", "temp.dep"]
mode = "run"
result = 42
units = ["units/semantic_path_dependent.cppm"]
*/
import semantic_path_dependent;

struct Base {
  int answer() { return 42; }
};
struct D : Base {
  int answer() { return 0; }
};
int main() {
  D d;
  return call<Base>(d);
}
