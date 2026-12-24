/* cf-test
purpose = "Atomic references bypass overloaded equality and address operators."
clauses = ["atomics.ref.ops", "atomics.wait"]
mode = "run"
result = 42
*/
#include <atomic>
struct Data {
  char x;
  long y;
  char z[32];
  bool operator==(const Data &) const = delete;
  Data *operator&() = delete;
};
int main() {
  Data d{'A', 4};
  std::atomic_ref<Data> ref(d);
  Data next{'B', 42};
  Data old{'A', 4};
  if (!ref.compare_exchange_strong(old, next))
    return 1;
  ref.wait(old);
  ref.notify_one();
  return ref.load().y;
}
