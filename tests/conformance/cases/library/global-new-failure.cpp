/* cf-test
purpose = "Report a failed oversized allocation with bad_alloc."
clauses = ["new.delete.single"]
mode = "run"
result = 42
hosted = true
*/
#include <new>
int main() {
  try {
    auto p = ::operator new(static_cast<std::size_t>(-1));
  } catch (const std::bad_alloc &) {
    return 42;
  }
  return 1;
}
