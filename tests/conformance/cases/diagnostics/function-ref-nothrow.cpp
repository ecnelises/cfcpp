/* cf-test
purpose = "A potentially throwing function cannot initialize a nonthrowing view"
clauses = ["func.wrap.ref.ctor"]
mode = "diagnose"
years = [26]
code = "E.overload.none"
*/
#include <functional>
int g() { return 42; }
int main() {
  std::function_ref<int() noexcept> f = g; // cf-fail
  return f();
}
