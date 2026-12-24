/* cf-test
purpose = "Roll back a partial try_lock sequence and propagate the exception without consuming later locks."
clauses = ["thread.lock.algorithm"]
mode = "run"
result = 42
hosted = true
*/
#include <mutex>
struct Gate {
  int count = 0;
  bool fail = false;
  void lock() { ++count; }
  bool try_lock() {
    if (fail)
      throw 42;
    ++count;
    return true;
  }
  void unlock() { --count; }
};
int main() {
  Gate a, b, c;
  b.fail = true;
  try {
    std::try_lock(a, b, c);
  } catch (int k) {
    return a.count || b.count || c.count ? 1 : k;
  }
  return 2;
}
