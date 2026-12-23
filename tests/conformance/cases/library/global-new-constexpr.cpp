/* cf-test
purpose = "Allow calling the standard placement overload in constant evaluation."
clauses = ["new.delete.placement"]
mode = "run"
result = 42
hosted = true
years = [26]
*/
#include <new>
constexpr int f() {
  int n = 42;
  return ::operator new(sizeof(n), &n) == &n ? n : 1;
}
static_assert(f() == 42);
int main() { return f(); }
