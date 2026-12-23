/* cf-test
purpose = "Return the old handler and expose the current handler."
clauses = ["set.new.handler","get.new.handler","new.delete.single"]
mode = "run"
result = 42
hosted = true
*/
#include <new>
void f() {}
void g() {}
int main() {
  auto a = std::set_new_handler(f);
  auto b = std::set_new_handler(g);
  auto c = std::set_new_handler(a);
  return !a && b == f && c == g && std::get_new_handler() == a ? 42 : 1;
}
