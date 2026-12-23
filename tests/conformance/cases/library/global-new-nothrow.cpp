/* cf-test
purpose = "Return a null pointer on failure in a non-throwing overload."
clauses = ["new.delete.single"]
mode = "run"
result = 42
hosted = true
*/
#include <new>
int main() {
  auto p = ::operator new(static_cast<std::size_t>(-1), std::nothrow);
  return !p ? 42 : 1;
}
