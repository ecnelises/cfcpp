/* cf-test
purpose = "A discarded nested alias must still form its reference argument before the specialization can match."
clauses = ["temp.alias", "temp.deduct.type", "dcl.ref"]
mode = "run"
result = 42
*/
template<class...> using Drop = void;
template<class T> using Ref = T &;
template<class T> using Test = Drop<Ref<T>>;
template<class T, class = void> struct Check { static constexpr int value = 20; };
template<class T> struct Check<T, Test<T>> { static constexpr int value = 22; };
int main() { return Check<void>::value + Check<int>::value; }
