/* cf-test
purpose = "Unwind prior acquisitions if a later try_lock throws during lock."
clauses = ["thread.lock.algorithm"]
mode = "run"
result = 42
hosted = true
*/
#include <mutex>
struct Lock {
  int n = 0;
  bool ok = true;
  void lock() { ++n; }
  bool try_lock() {
    if (!ok)
      throw 42;
    lock();
    return true;
  }
  void unlock() { --n; }
};
int main() {
  Lock a, b, c;
  c.ok = false;
  try {
    std::lock(a, b, c);
  } catch (int n) {
    return a.n || b.n || c.n ? 1 : n;
  }
  return 2;
}
