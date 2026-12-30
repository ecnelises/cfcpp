/* cf-test
purpose = "Ignore an unrelated global object with the same name."
clauses = ["basic.lookup.qual"]
mode = "run"
result = 42
*/
enum class Color : unsigned { red = 42, blue = 0 };
constexpr int red = 1;
template<class T> constexpr auto get() { return T::red; }
int main() { return int(get<Color>()); }
