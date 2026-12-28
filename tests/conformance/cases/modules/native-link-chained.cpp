/* cf-test
purpose = "Use a parameter type from a re-exported named module in a second module."
clauses = ["module.unit", "module.import", "module.interface", "basic.link"]
units = ["units/native_link_core.cppm", "units/native_link_reader.cppm"]
mode = "run"
result = 42
*/
import interop.reader;
int main() {
  wire::Item a{8};
  return read(a, {8});
}
