/* cf-test
purpose = "Consult the current new handler again on each failed attempt."
clauses = ["set.new.handler","get.new.handler","new.delete.single"]
mode = "run"
result = 42
hosted = true
*/
#include <new>
int n = 0;
void retry() {
  n += 21;
  if (n == 42)
    std::set_new_handler(nullptr);
}
int main() {
  auto old = std::set_new_handler(retry);
  auto p = ::operator new[](static_cast<std::size_t>(-1), std::nothrow);
  return !p && !old && !std::get_new_handler() ? n : 1;
}
