/* cf-test
purpose = "Call the correct cv-ref overload even for an unqualified rvalue wrapper"
clauses = ["func.wrap.move.inv"]
mode = "run"
result = 42
hosted = true
years = [23,26]
*/
#include <functional>
struct Fn {
  int operator()() & { return 1; }
  int operator()() && { return 2; }
  int operator()() const & { return 3; }
  int operator()() const && { return 4; }
};
int main() {
  std::move_only_function<int()> a = Fn{};
  std::move_only_function<int() &&> b = Fn{};
  std::move_only_function<int() const> c = Fn{};
  std::move_only_function<int() const &&> d = Fn{};
  return std::move(a)() == 1 && std::move(b)() == 2 && std::move(c)() == 3 &&
                 std::move(d)() == 4
             ? 42
             : 0;
}
