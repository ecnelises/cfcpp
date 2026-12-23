/* cf-test
purpose = "Stop trying when the new handler throws."
clauses = ["set.new.handler","get.new.handler","new.delete.single"]
mode = "run"
result = 42
hosted = true
*/
#include <new>
int count;
void stop() {
  ++count;
  throw std::bad_alloc{};
}
int main() {
  std::set_new_handler(stop);
  auto p = ::operator new(0 - std::size_t(1), std::nothrow);
  return count == 1 && !p ? 42 : 1;
}
