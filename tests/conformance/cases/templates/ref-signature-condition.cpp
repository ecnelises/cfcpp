/* cf-test
purpose = "Parenthesized comparisons in a variable template pattern do not close its outer argument list"
clauses = ["temp.spec.partial","temp.deduct.type"]
mode = "run"
result = 42
[cxx20]
clauses = ["temp.class.spec","temp.deduct.type"]
*/
template <class T, bool> constexpr int val = 1;
template <class T> constexpr int val<T, (sizeof(T) < 8)> = 42;
int main() { return val<int, true>; }
