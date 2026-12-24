/* cf-test
purpose = "Keep pointer provenance while replacing an aggregate."
clauses = ["atomics.types.operations", "atomics.ref.ops"]
mode = "run"
result = 42
*/
#include <atomic>
struct View {
  int *data;
  int count;
};
int main() {
  int a[] = {1, 42};
  View v{a, 1};
  std::atomic_ref<View> r(v);
  View old = r.exchange({a + 1, 1});
  if (old.data != a || *old.data != 1)
    return 1;
  if (r.compare_exchange_strong(old, {nullptr, 0}))
    return 2;
  return *old.data;
}
