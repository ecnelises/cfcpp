/* cf-test
purpose = "Establish a C++26 observable checkpoint between visible effects."
clauses = ["utility.undefined", "intro.abstract"]
mode = "run"
result = 42
years = [26]
reference_requires = {__cpp_lib_observable_checkpoint = 202506}
*/
#include <utility>
static_assert(__cpp_lib_observable_checkpoint >= 202506L);
static_assert(noexcept(std::observable_checkpoint()));
volatile int visible;
int main() {
  visible = 40;
  std::observable_checkpoint();
  void (*checkpoint)() noexcept = std::observable_checkpoint;
  checkpoint();
  return visible + 2;
}
