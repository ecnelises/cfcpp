/* cf-test
purpose = "A function argument is stored as its corresponding function pointer"
clauses = ["any.cons","any.nonmembers"]
mode = "run"
result = 42
hosted = true
*/
#include <any>
int next(int x) { return x + 1; }
int main() {
  std::any a = next;
  auto p = std::any_cast<decltype(&next)>(a);
  return p(41);
}
