/* cf-test
purpose = "An explicitly default-constructible element makes the pair default constructor explicit"
clauses = ["pairs.pair","over.match.list"]
mode = "diagnose"
code = "E.init.explicit"
*/
#include <utility>
struct X {
  explicit X() {}
};
void take(std::pair<X, int> p) {}
int main() {
  take({}); // cf-fail
}
