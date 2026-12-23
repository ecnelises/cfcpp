/* cf-test
purpose = "The default constructor requires both elements to be default constructible"
clauses = ["pairs.pair"]
mode = "diagnose"
code = "E.overload.none"
*/
#include <utility>
struct X {
  X(int) {}
};
int main() {
  std::pair<X, int> p; // cf-fail
}
