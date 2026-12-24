/* cf-test
purpose = "Atomic objects require trivially copyable values."
clauses = ["atomics.types.generic"]
mode = "diagnose"
code = "E.static_assert"
*/
#include <atomic>
struct Entry {
  int n;
  ~Entry() {}
};
std::atomic<Entry> value; // cf-fail
