/* cf-test
purpose = "Bypass the override when a dependent call selects a named base."
clauses = ["module.import", "class.virtual", "expr.ref"]
mode = "run"
result = 42
units = ["units/semantic_path_virtual.cppm"]
*/
import semantic_path_virtual;

struct Base {
  virtual int read(int value) { return value + 2; }
};
struct Final : Base {
  int read(int) override { return -1; }
};
int main() {
  Final obj;
  return via_base(obj);
}
