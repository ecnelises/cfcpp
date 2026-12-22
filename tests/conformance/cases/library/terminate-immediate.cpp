/* cf-test
purpose = "Immediate exit skips both automatic and static destructors."
clauses = ["support.start.term"]
mode = "run"
result = 42
hosted = true
*/
#include <exception>
#include <cstdlib>
struct Guard {
  ~Guard() { std::_Exit(1); }
};
Guard g;
int main() {
  Guard x;
  std::_Exit(42);
}
