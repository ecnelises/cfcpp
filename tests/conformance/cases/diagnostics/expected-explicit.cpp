/* cf-test
purpose = "An explicit payload constructor cannot initialize a result through implicit conversion."
clauses = ["expected.object.cons"]
mode = "diagnose"
code = "E.overload.none"
years = [23,26]
*/
#include <expected>
struct X {
  explicit X(int);
};
std::expected<X, int> a = 42; // cf-fail
