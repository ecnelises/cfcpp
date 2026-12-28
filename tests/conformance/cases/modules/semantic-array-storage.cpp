/* cf-test
purpose = "Round-trip class array allocation and sized deallocation with the original allocation pointer and array cookie."
clauses = ["module.interface", "expr.new", "expr.delete", "class.free"]
units = ["units/semantic_array_storage.cppm"]
mode = "run"
result = 42
*/
import semantic_array_storage;
int main() {
  Item *p = new Item[3];
  p[0].n = 1;
  p[1].n = 4;
  p[2].n = 7;
  delete[] p;
  return history();
}
