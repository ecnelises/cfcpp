/* cf-test
purpose = "Joining or detaching an empty handle reports invalid_argument and preserves the empty state."
clauses = ["thread.thread.member", "syserr"]
mode = "run"
result = 42
hosted = true
*/
#include <thread>

#include <system_error>
int main() {
  std::thread a;
  int n = 0;
  try {
    a.join();
  } catch (const std::system_error &e) {
    if (e.code() == std::errc::invalid_argument)
      n += 20;
  }
  try {
    a.detach();
  } catch (const std::system_error &e) {
    if (e.code() == std::errc::invalid_argument)
      n += 22;
  }
  return !a.joinable() ? n : 1;
}
