#include <atomic>
void worker(unsigned char *p) {
  std::atomic_ref<unsigned char> v(*p);
  for (int i = 0; i < 8; i += 2) {
    v.wait(i);
    v.store(i + 2);
    v.notify_one();
  }
}
