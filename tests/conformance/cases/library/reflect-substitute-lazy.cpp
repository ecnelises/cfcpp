/* cf-test
purpose = "Naming a class specialization leaves its body uninstantiated"
clauses = ["meta.reflection.substitute"]
mode = "run"
result = 42
years = [26]
*/
#include <meta>
using namespace std::meta;
template <class T> struct X {
  static_assert(sizeof(T) == 0);
};
static_assert(can_substitute(^^X, {^^int}));
int main() { return 42; }
