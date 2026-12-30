/* cf-test
purpose = "Keep a constexpr initializer usable in a static assertion despite extern template."
clauses = ["temp.inst"]
mode = "run"
result = 42
*/
template<class T> constexpr T v = 42;
extern template const int v<int>;
static_assert(v<int> == 42);
int main() { return v<int>; }
