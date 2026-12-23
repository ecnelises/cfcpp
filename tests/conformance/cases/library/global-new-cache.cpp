/* cf-test
purpose = "Provide the two implementation-defined interference sizes."
clauses = ["hardware.interference"]
mode = "run"
result = 42
hosted = true
*/
#include <new>
#include <cstddef>
int main() {
  static_assert(std::hardware_destructive_interference_size >=
                alignof(std::max_align_t));
  static_assert(std::hardware_constructive_interference_size >=
                alignof(std::max_align_t));
  return 42;
}
