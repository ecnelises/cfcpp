/* cf-test
purpose = "Form a reference type through an introduced namespace alias for a type."
clauses = ["expr.reflect", "namespace.udecl"]
years = [26]
mode = "run"
result = 42
*/
#include <meta>
using namespace std::meta;
namespace lib {
using T = int;
}
namespace api {
using lib::T;
}
static_assert(^^api::T & == ^^int &);
int main() {
  api::T x = 42;
  return x;
}
