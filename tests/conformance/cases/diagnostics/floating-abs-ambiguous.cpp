/* cf-test
purpose = "Diagnose competing conversions to int and float."
clauses = ["c.math.abs", "over.match"]
mode = "diagnose"
code = "E.overload.ambiguous"
*/
#include <cstdlib>
struct S {
  operator float() const;
  operator int() const;
};
int main() { return std::abs(S{}); } // cf-fail
