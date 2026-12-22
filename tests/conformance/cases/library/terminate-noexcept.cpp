/* cf-test
purpose = "A handler entered after a noexcept violation can recover and rethrow the active exception."
clauses = ["except.terminate","propagation"]
mode = "run"
result = 42
hosted = true
*/
#include <exception>
#include <cstdlib>
void stop() {
  auto e = std::current_exception();
  if (e) {
    try {
      std::rethrow_exception(e);
    } catch (int i) {
      std::_Exit(i);
    }
  }
  std::_Exit(1);
}
void fail() { throw 42; }
void contract() noexcept { fail(); }
int main() {
  std::set_terminate(stop);
  contract();
  return 1;
}
