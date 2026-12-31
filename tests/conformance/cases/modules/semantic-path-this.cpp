/* cf-test
purpose = "Substitute a dependent base after this and an arrow."
clauses = ["module.import", "expr.ref", "temp.dep"]
mode = "run"
result = 42
units = ["units/semantic_path_this.cppm"]
*/
import semantic_path_this;

struct A {
  int fetch(int x) { return x + 2; }
};
int main() {
  Derived<A> v{};
  return v.read();
}
