/* cf-test
purpose = "An alias with a fixed head deduces only the remaining types as a pack"
clauses = ["temp.alias","temp.deduct.type"]
mode = "run"
result = 42
*/
#include <utility>
template <class... T> struct List {};
template <class... T> using Head = List<int, T...>;
template <class... T> int f(Head<T...>) { return sizeof...(T) + 40; }
int main() { return f(List<int, double, long>{}); }
