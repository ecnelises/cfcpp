/* cf-test
purpose = "An offsetof designator must name an accessible member."
clauses = ["support.types.layout","class.access"]
mode = "diagnose"
code = "E.member.access"
*/
#include <cstddef>
class R {
  int a;
};
int main() {
  return offsetof(R, a); // cf-fail
}
