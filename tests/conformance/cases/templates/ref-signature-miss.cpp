/* cf-test
purpose = "The false result of a dependent comparison matches only the corresponding boolean argument"
clauses = ["temp.spec.partial.match","temp.deduct.type"]
mode = "run"
result = 42
[cxx20]
clauses = ["temp.class.spec.match","temp.deduct.type"]
*/
template <class T, bool B> constexpr int result = 1;
template <class T> constexpr int result<T, (sizeof(T) < 3)> = 42;
static_assert(result<int, true> == 1);
int main() { return result<int, false>; }
