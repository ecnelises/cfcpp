/* cf-test
purpose = "Extract multi-level qualified pointers, array decays, and noexcept-dropped function pointers via std::meta::extract while rejecting unsafe qualification conversions."
clauses = ["meta.reflection.extract", "conv.qual"]
years = [26]
mode = "run"
result = 42
*/
#include <meta>

int target_val = 42;
int *target_ptr = &target_val;
constexpr int **target_pp = &target_ptr;
constexpr int *arr_ptrs[2] = {&target_val, &target_val};
int arr[2] = {20, 22};

constexpr int add_noexcept(int a, int b) noexcept { return a + b; }

consteval bool test_invalid_qual() {
  try {
    (void)std::meta::extract<const int **>(^^target_pp);
    return false;
  } catch (const std::meta::exception &) {
    return true;
  }
}

static_assert(test_invalid_qual());

int main() {
  constexpr const int *const *pp =
      std::meta::extract<const int *const *>(^^target_pp);
  constexpr const int *const *app =
      std::meta::extract<const int *const *>(^^arr_ptrs);
  constexpr const int *ap = std::meta::extract<const int *>(^^arr);
  constexpr int (*fp)(int, int) =
      std::meta::extract<int (*)(int, int)>(^^add_noexcept);
  if (**pp != 42 || **app != 42)
    return 1;
  if (ap[0] + ap[1] != 42)
    return 2;
  return fp(19, 23);
}
