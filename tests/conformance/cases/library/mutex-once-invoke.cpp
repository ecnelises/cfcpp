/* cf-test
purpose = "Invoke a member pointer on the active call and leave a passive move-only argument untouched."
clauses = ["thread.once.callonce", "func.invoke"]
mode = "run"
result = 42
hosted = true
*/
#include <memory>
#include <mutex>
struct Sink {
  int value = 0;
  void add(std::unique_ptr<int> p) { value += *p; }
};
int main() {
  std::once_flag f;
  Sink s;
  std::call_once(f, &Sink::add, s, std::make_unique<int>(42));
  auto p = std::make_unique<int>(8);
  std::call_once(f, &Sink::add, s, std::move(p));
  return p ? s.value : 1;
}
