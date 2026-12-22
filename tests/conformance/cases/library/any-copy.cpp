/* cf-test
purpose = "A copy owns independent storage that survives overwriting the original"
clauses = ["any.cons","any.assign"]
mode = "run"
result = 42
hosted = true
*/
#include <any>
int main() {
  std::any a = 42, b = a;
  a = 41;
  return std::any_cast<int>(b);
}
