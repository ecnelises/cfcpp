/* cf-test
purpose = "The compatibility module makes C library declarations visible in the global namespace"
clauses = ["std.modules","module.import"]
mode = "run"
result = 42
years = [23,26]
hosted = true
stdout = "compat\n"
reference_requires = {"__cpp_lib_modules" = 202207}
*/
import std.compat;
int main() {
  ::puts("compat");
  return std::strlen("42") + 40;
}
