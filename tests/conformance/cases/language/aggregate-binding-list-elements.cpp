/* cf-test
purpose = "Extend scalar temporaries bound to reference members in the backing array."
clauses = ["dcl.init.list"]
mode = "run"
result = 42
*/
#include <initializer_list>
struct R {
  const int &n;
};
constexpr std::initializer_list<R> xs = {{42}};
static_assert(xs.begin()->n == 42);
int main() { return xs.begin()->n; }
