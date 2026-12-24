/* cf-test
purpose = "Atomic references require trivially copyable values."
clauses = ["atomics.ref.generic"]
mode = "diagnose"
code = "E.static_assert"
*/
#include <atomic>
struct Entry {
  int n;
  ~Entry() {}
};
Entry e;
std::atomic_ref<Entry> view(e); // cf-fail
