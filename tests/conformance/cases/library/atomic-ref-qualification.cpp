/* cf-test
purpose = "Preserve volatile access through a const atomic reference and constrain mutations."
clauses = ["atomics.ref.ops", "atomics.ref.int"]
mode = "run"
result = 42
years = [26]
*/
#include <atomic>
template <class T>
concept Writable = requires(T t) { t.store(1); };
template <class T>
concept Notifiable = requires(T t) { t.notify_one(); };
static_assert(!Writable<std::atomic_ref<const int>>);
static_assert(!Notifiable<std::atomic_ref<const int>>);
static_assert(Writable<std::atomic_ref<volatile int>>);
static_assert(Notifiable<std::atomic_ref<volatile int>>);
int main() {
  volatile int v = 40;
  std::atomic_ref<volatile int> a(v);
  std::atomic_ref<const volatile int> b(a);
  static_assert(std::is_same_v<decltype(a.address()), volatile void *>);
  static_assert(std::is_same_v<decltype(b.address()), const volatile void *>);
  a += 2;
  return b;
}
