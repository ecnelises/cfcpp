/* cf-test
purpose = "Instantiate an inline constant after an extern declaration."
clauses = ["temp.explicit"]
mode = "run"
result = 42
*/
template<class T> inline constexpr T v = 42;
extern template const int v<int>;
template const int v<int>;
int main() { return v<int>; }
