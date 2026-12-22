/* cf-test
purpose = "The standard module exports containers and algorithms without library macros"
clauses = ["std.modules","module.import","vector.overview","accumulate"]
mode = "run"
result = 42
years = [23,26]
hosted = true
reference_requires = {"__cpp_lib_modules" = 202207}
*/
import std;
#ifdef __cpp_lib_optional
#error A named standard module cannot import macros.
#endif
int main() {
  std::vector<int> xs{10, 11, 21};
  return std::accumulate(xs.begin(), xs.end(), 0);
}
