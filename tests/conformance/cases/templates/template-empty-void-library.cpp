/* cf-test
purpose = "Use the fixed result of std::void_t in a function template."
clauses = ["temp.alias", "dcl.fct"]
mode = "run"
result = 42
*/
#include <type_traits>
template<class T> int f(std::void_t<T>) { return 42; }
int main() { return f<int>(); }
