/* cf-test
purpose = "A contained integer can be extracted by value"
clauses = ["any.cons","any.nonmembers"]
mode = "run"
result = 42
hosted = true
*/
#include <any>
int main() {
  std::any a = 42;
  return std::any_cast<int>(a);
}
