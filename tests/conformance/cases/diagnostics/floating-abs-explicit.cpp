/* cf-test
purpose = "Exclude an explicit conversion from an ordinary call."
clauses = ["c.math.abs", "class.conv.fct"]
mode = "diagnose"
code = "E.overload.none"
*/
#include <cmath>
struct S {
  explicit operator float() const;
};
int main() { return std::abs(S{}); } // cf-fail
