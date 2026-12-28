/* cf-test
purpose = "Implicit allocation functions do not introduce the library alignment type name in an importer."
clauses = ["basic.stc.dynamic", "module.import"]
units = ["units/implicit_storage_palias.cppm"]
mode = "diagnose"
code = "E.lookup.type"
*/
import implicit_storage_palias;
int main() {
  using V = std::align_val_t; // cf-fail
  return 42;
}
