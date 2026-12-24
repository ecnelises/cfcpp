/* cf-test
purpose = "Share a promoted structural object with an ordinary template parameter"
clauses = ["meta.define.static", "temp.param"]
mode = "run"
result = 42
years = [26]
units = ["units/reflect-object.cc"]
*/
#include <meta>
struct X {
  int n;
};
const X *other();
constexpr const X *p = std::define_static_object(X{42});
int main() { return p == other() ? p->n : 0; }
