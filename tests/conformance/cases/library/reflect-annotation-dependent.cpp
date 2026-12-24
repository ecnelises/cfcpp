/* cf-test
purpose = "Delay dependent function annotations until instantiation"
clauses = ["meta.reflection.annotation", "dcl.attr.annotation"]
mode = "run"
result = 42
years = [26]
*/
#include <meta>
using namespace std::meta;
template <class T>[[=sizeof(T)]] void f(T);
static_assert(extract<std::size_t>(annotations_of(^^f<int>)[0]) == 4);
int main() { return 42; }
