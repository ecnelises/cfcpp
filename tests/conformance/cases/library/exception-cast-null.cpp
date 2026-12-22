/* cf-test
purpose = "A null exception_ptr and a nonmatching exception both produce empty optionals."
clauses = ["propagation","version.syn"]
mode = "run"
result = 42
hosted = true
years = [26]
*/
#include <exception>
static_assert(__cpp_lib_exception_ptr_cast == 202603L);
constexpr bool f() {
  std::exception_ptr p;
  if (std::exception_ptr_cast<int>(p))
    return false;
  p = std::make_exception_ptr('X');
  return !std::exception_ptr_cast<int>(p);
}
static_assert(f());
int main() { return f() ? 42 : 0; }
