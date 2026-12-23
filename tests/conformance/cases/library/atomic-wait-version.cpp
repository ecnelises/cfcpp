/* cf-test
purpose = "Publish the C++20 wait and notification feature test through version and atomic."
clauses = ["atomics.wait", "atomics.syn", "version.syn"]
mode = "run"
result = 42
hosted = true
*/
#include <version>
static_assert(__cpp_lib_atomic_wait == 201907L);
#include <atomic>
int main() {
  std::atomic<unsigned short> a{42};
  a.wait(1);
  return a.load();
}
