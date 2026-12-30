/* cf-test
purpose = "Reject a range whose elements cannot be moved or exchanged."
clauses = ["sort", "alg.req.permutable"]
mode = "diagnose"
code = "E.overload.none"
*/
#include <algorithm>
struct X {
  int data;
  X() = default;
  X(X &&) = delete;
  X &operator=(X &&) = delete;
};
int main() {
  X a[3];
  std::ranges::sort(a, {}, &X::data); // cf-fail
  return 1;
}
