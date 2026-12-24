/* cf-test
purpose = "Reuse one imported address across repeated initializers in global and thread storage."
clauses = ["expr.call", "basic.stc.thread", "cstring.syn"]
mode = "run"
result = 42
hosted = true
*/
#include <cstring>
#include <thread>
using Fn = decltype(&std::strlen);
struct Entry {
  Fn length;
  int value;
};
Entry table[] = {{std::strlen, 12}, {std::strlen, 14}, {std::strlen, 16}};
thread_local Fn local = std::strlen;
int count() {
  int n = 0;
  for (const auto &e : table) {
    if (e.length != local || e.length("xy") != 2)
      return 0;
    n += e.value;
  }
  return n;
}
int main() {
  int result;
  std::thread worker([&] {
    result = count();
    local = nullptr;
  });
  worker.join();
  return count() == result ? result : 1;
}
