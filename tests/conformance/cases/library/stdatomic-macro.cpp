/* cf-test
purpose = "Provide a separate C compatibility header with the atomic type macro."
clauses = ["stdatomic.h.syn", "atomics.alias"]
mode = "run"
result = 42
years = [23, 26]
*/
#include <stdatomic.h>
#include <type_traits>
static_assert(__cpp_lib_stdatomic_h == 202011L);
static_assert(std::is_same_v<_Atomic(unsigned short), atomic_ushort>);
static_assert(std::is_same_v<_Atomic(int *), std::atomic<int *>>);
static_assert(std::is_same_v<atomic_uintmax_t, std::atomic_uintmax_t>);
static_assert(std::is_same_v<atomic_char8_t, std::atomic<char8_t>>);
static_assert(std::is_same_v<atomic_int_least64_t, std::atomic_int_least64_t>);
int main() {
  _Atomic(int) x(40);
  atomic_fetch_add(&x, 2);
  return ::atomic_load_explicit(&x, memory_order_acquire);
}
