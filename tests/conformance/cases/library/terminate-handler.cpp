/* cf-test
purpose = "Setting a handler returns the previous value and get_terminate reports both replacements."
clauses = ["set.terminate","get.terminate","terminate.handler"]
mode = "run"
result = 42
hosted = true
*/
#include <exception>
#include <cstdlib>
void a() { std::_Exit(1); }
void b() { std::_Exit(2); }
int main() {
  auto before = std::get_terminate();
  if (std::set_terminate(a) != before || std::get_terminate() != a)
    return 1;
  if (std::set_terminate(b) != a || std::get_terminate() != b)
    return 2;
  if (std::set_terminate(before) != b || std::get_terminate() != before)
    return 3;
  return 42;
}
