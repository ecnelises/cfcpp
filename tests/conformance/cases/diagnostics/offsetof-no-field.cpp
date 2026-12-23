/* cf-test
purpose = "An offsetof designator cannot name a missing member."
clauses = ["support.types.layout","class.member.lookup"]
mode = "diagnose"
code = "E.offsetof.field"
*/
#include <cstddef>
struct R {
  int value;
};
int main() {
  return offsetof(R, absent); // cf-fail
}
