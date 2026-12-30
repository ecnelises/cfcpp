/* cf-test
purpose = "An absent enumerator yields an unsatisfied requirement."
clauses = ["temp.deduct"]
mode = "run"
result = 42
*/
enum class Color : unsigned { red = 42, blue = 0 };
template<class T>
concept Has = requires { T::white; };
int main() { return Has<Color> ? 0 : 42; }
