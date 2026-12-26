/* cf-test
purpose = "Release default array and aligned allocations in a different translation unit."
clauses = ["new.delete.single", "new.delete.array", "expr.delete"]
mode = "run"
result = 42
units = ["units/new-storage.cc"]
*/
#include <new>
#if __cplusplus >= 202603L
static_assert(__cpp_lib_freestanding_operator_new == 202306L);
#endif
int *make_values();
void release_aligned(void *);
int main() {
  auto a = make_values();
  auto b = ::operator new(64, std::align_val_t(128), std::nothrow);
  if (!b || static_cast<void *>(a) == b)
    return 1;
  release_aligned(b);
  auto sum = a[0] + a[1];
  delete[] a;
  return sum;
}
