/* cf-test
purpose = "Match a constexpr specialization by its const-qualified type."
clauses = ["temp.explicit"]
mode = "run"
result = 42
*/
template<class T> constexpr T v = 42;
template const int v<int>;
static_assert(v<int> == 42);
int main() { return v<int>; }
