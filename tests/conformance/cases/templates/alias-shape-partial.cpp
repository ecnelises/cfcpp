/* cf-test
purpose = "A partial specialization matches the cv-qualified pointer resulting from nested aliases"
clauses = ["temp.alias", "temp.deduct.type", "temp.spec.partial"]
mode = "run"
result = 42
[cxx20]
clauses = ["temp.alias", "temp.deduct.type", "temp.class.spec"]
*/
template<class T> using Freeze = const T;
template<class T> using P = Freeze<T*>;
template<class T> struct Code { static constexpr int n = 0; };
template<class T> struct Code<P<T>> { static constexpr int n = 42; };
static_assert(Code<const int*>::n == 0);
int main() { return Code<int* const>::n; }
