/* cf-test
purpose = "Pointer extraction rejects conversions to unrelated types including void pointers, while similar qualifications are allowed."
clauses = ["meta.reflection.extract", "conv.qual", "meta.reflection.exception"]
years = [26]
mode = "run"
result = 42
*/
#include <meta>
using namespace std::meta;
int value = 42;
constexpr int *p = &value;
constexpr int data[3] = {1, 2, 3};
template<class T> consteval bool rejected(info item) {
  try {
    (void)extract<T>(item);
    return false;
  } catch (const exception &) { return true; }
}
static_assert(rejected<void *>(^^p));
static_assert(rejected<const void *>(^^data));
static_assert(rejected<const void *>(reflect_constant(p)));
static_assert(rejected<const volatile long *>(^^p));
static_assert(extract<const int *>(^^p) == p);
int main() { return *extract<const int *>(reflect_constant(p)); }
