/* cf-test
purpose = "An alias with an unused trailing type pack still substitutes every nested pointer and reference."
clauses = ["temp.alias", "temp.deduct.type", "temp.variadic"]
mode = "run"
result = 42
*/
template<class...> using Void = void;
template<class T> using Pointer = T *;
template<class T> using Check = Void<Pointer<T>, const T *, T &>;
template<class T, class = void> struct Test { static constexpr int n = 7; };
template<class T> struct Test<T, Check<T>> { static constexpr int n = 28; };
int main() { return Test<int &>::n + Test<void>::n + Test<int>::n; }
