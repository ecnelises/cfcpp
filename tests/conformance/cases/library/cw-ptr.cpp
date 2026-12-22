/* cf-test
purpose = "Dereference a wrapped pointer to a static constexpr object"
clauses = ["const.wrap.class"]
mode = "run"
result = 42
hosted = false
years = [26]
*/
#include <utility>
constexpr int i = 42;
int main() { return (*std::cw<&i>).value; }
