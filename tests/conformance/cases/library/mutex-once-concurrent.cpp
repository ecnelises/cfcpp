/* cf-test
purpose = "A throwing active call allows another caller to complete once initialization."
clauses = ["thread.once.onceflag", "thread.once.callonce"]
mode = "run"
result = 42
hosted = true
*/
#include <mutex>
#include <thread>
constinit std::once_flag flag;
int main() {
  int count = 0;
  auto activate = [&] {
    if (!count++) {
      throw 3;
    }
    count = 42;
  };
  auto call = [&] {
    try {
      std::call_once(flag, activate);
    } catch (int) {
    }
  };
  std::thread a(call), b(call);
  call();
  a.join();
  b.join();
  return count;
}
