/* cf-test
purpose = "Instantiate a dependent member annotation"
clauses = ["meta.reflection.annotation", "dcl.attr.annotation"]
mode = "run"
result = 42
years = [26]
*/
#include <meta>
using namespace std::meta;
template <class T> struct X {
  [[=sizeof(T)]] T n;
};
static_assert(extract<std::size_t>(annotations_of(^^X<int>::n)[0]) == 4);
int main() { return 42; }
