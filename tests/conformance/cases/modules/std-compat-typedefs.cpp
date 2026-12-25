/* cf-test
purpose = "The compatibility module exposes the global spelling of C typedefs"
clauses = ["headers", "std.modules", "module.import"]
mode = "run"
result = 42
years = [23,26]
hosted = true
reference_requires = {__cpp_lib_modules = 202207}
*/
import std.compat;
int main() {
  ::uint32_t n = 40;
  ::size_t m = 2;
  return std::uint32_t(n + m);
}
