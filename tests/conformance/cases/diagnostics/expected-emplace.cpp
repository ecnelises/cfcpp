/* cf-test
purpose = "The emplacement overload requires nonthrowing construction."
clauses = ["expected.object.assign"]
mode = "diagnose"
code = "E.overload.none"
years = [23,26]
*/
#include <expected>
struct X {
  X(int);
};
int main() {
  std::expected<X, int> r(std::unexpect, 42);
  r.emplace(1); // cf-fail
}
