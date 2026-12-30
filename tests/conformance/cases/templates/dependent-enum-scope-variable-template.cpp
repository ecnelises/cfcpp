/* cf-test
purpose = "Instantiate an enumerator as the initializer of a variable template."
clauses = ["basic.lookup.qual"]
mode = "run"
result = 42
*/
enum class Color : unsigned { red = 42, blue = 0 };
template<class T> inline constexpr T value = T::red;
int main() { return int(value<Color>); }
