/* cf-test
purpose = "Check exception specifications for ordinary and nothrow forms."
clauses = ["new.delete.single"]
mode = "run"
result = 42
hosted = true
*/
#include <new>
int main() {
  static_assert(noexcept(::operator delete(nullptr)));
  static_assert(noexcept(::operator new(4, std::nothrow)));
  static_assert(!noexcept(::operator new(4)));
  return 42;
}
