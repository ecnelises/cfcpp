/* cf-test
purpose = "The comma operator between wrapped constants is deleted"
clauses = ["const.wrap.class"]
mode = "diagnose"
years = [26]
code = "E.overload.deleted"
*/
#include <utility>
int main() {
  auto x = (std::cw<1>, std::cw<2>); // cf-fail
  return 0;
}
