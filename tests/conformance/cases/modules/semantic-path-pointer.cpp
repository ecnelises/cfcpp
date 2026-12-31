/* cf-test
purpose = "Evaluate a user-defined arrow exactly once before qualified lookup."
clauses = ["module.import", "expr.ref", "over.ref"]
mode = "run"
result = 42
units = ["units/semantic_path_pointer.cppm"]
*/
import semantic_path_pointer;

struct A {
  enum Kind { value = 40 };
};
struct Handle {
  int count = 1;
  A a;
  A *operator->() {
    ++count;
    return &a;
  }
};
int main() {
  Handle h{};
  int n = selected(h);
  return n + h.count;
}
