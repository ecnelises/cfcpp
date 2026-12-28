/* cf-test
purpose = "Define a C linkage function without repeating the language linkage in the importing global module unit."
clauses = ["dcl.link", "module.unit", "basic.link"]
units = ["units/semantic_c_callback.cppm"]
mode = "run"
result = 42
*/
import semantic_c_callback;

int c_adjust(int n) { return n + 2; }
int main() {
  if (c_adjust(1) != 3)
    return 1;
  return apply(40);
}
