/* cf-test
purpose = "Report the zero-based failure index and release every earlier acquisition."
clauses = ["thread.lock.algorithm"]
mode = "run"
result = 42
hosted = true
*/
#include <mutex>
struct M {
  int n = 0;
  bool ok = true;
  bool try_lock() {
    if (!ok)
      return false;
    ++n;
    return true;
  }
  void lock() { ++n; }
  void unlock() { --n; }
};
int main() {
  M a, b, c;
  c.ok = false;
  if (std::try_lock(a, b, c) != 2 || a.n || b.n || c.n)
    return 1;
  a.ok = false;
  if (std::try_lock(a, b, c) != 0 || a.n || b.n || c.n)
    return 2;
  return 42;
}
