/* cf-test
purpose = "Publish alternating bytes through separate atomic references in two translation units."
clauses = ["atomics.wait", "atomics.ref.ops", "dcl.inline"]
mode = "run"
result = 42
hosted = true
units = ["units/atomic-wait.cc"]
*/
#include <atomic>
#include <thread>
void worker(unsigned char *);
int main() {
  unsigned char n = 0;
  std::atomic_ref<unsigned char> a(n);
  std::thread t(worker, &n);
  for (int i = 1; i < 8; i += 2) {
    a.store(i);
    a.notify_one();
    a.wait(i);
  }
  t.join();
  return a.load() == 8 ? 42 : 1;
}
