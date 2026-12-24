/* cf-test
purpose = "Bypass overloaded address operators in the atomic value and waiter locks."
clauses = ["util.smartptr.atomic.shared"]
mode = "run"
result = 42
hosted = true
*/
#include <memory>
namespace user {
struct Value {
  int number;
};
using P = std::shared_ptr<Value>;
void operator&(P &) = delete;
void operator&(const P &) = delete;
} // namespace user
int main() {
  std::atomic<user::P> cell;
  cell = std::make_shared<user::Value>(42);
  cell.notify_all();
  cell.wait(nullptr);
  return cell.load()->number;
}
