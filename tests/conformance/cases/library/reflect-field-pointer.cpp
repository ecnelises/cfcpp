/* cf-test
purpose = "Extract a pointer to a non-initial data member"
clauses = ["meta.reflection.extract"]
mode = "run"
result = 42
years = [26]
*/
#include <meta>
using namespace std::meta;
struct X {
  int a;
  int b;
};
constexpr auto p = extract<int X::*>(^^X::b);
static_assert(X{1, 42}.*p == 42);
int main() { return X{1, 42}.*p; }
