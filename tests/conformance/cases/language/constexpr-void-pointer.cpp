/* cf-test
purpose = "Restore typed pointers from void in C++26 constant expressions, including stored addresses and nested qualifications."
clauses = ["expr.const.core", "expr.static.cast", "conv.qual"]
mode = "run"
result = 42
years = [26]
*/
constexpr int value = 42;
constexpr const void *global = &value;
constexpr const int *restored = static_cast<const int *>(global);
static_assert(restored == &value);
template <const void *P> constexpr int read() {
  return *static_cast<const int *>(P);
}
static_assert(read<global>() == 42);
constexpr int through_void(int n) {
  int data[2] = {n, 1};
  void *array = &data;
  int *p = *static_cast<int (*)[2]>(array);
  void *pointer = &p;
  return **static_cast<const int *const *>(pointer);
}
static_assert(through_void(42) == 42);
static_assert(static_cast<int *>(static_cast<void *>(nullptr)) == nullptr);
int main() { return through_void(*restored); }
