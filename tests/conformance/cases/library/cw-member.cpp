/* cf-test
purpose = "A wrapped object and data member pointer produce a wrapped scalar"
clauses = ["const.wrap.class"]
mode = "run"
result = 42
hosted = false
years = [26]
*/
#include <utility>
struct X {
  int n;
};
int main() { return std::cw<&X::n>(std::cw<X{42}>).value; }
