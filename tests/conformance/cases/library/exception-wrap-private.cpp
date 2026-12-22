/* cf-test
purpose = "rethrow_if_nested does nothing for an inaccessible base."
clauses = ["except.nested"]
mode = "run"
result = 42
hosted = true
*/
#include <exception>
struct Tag : private std::nested_exception {};
int main() {
  Tag t;
  std::rethrow_if_nested(t);
  return 42;
}
