/* cf-test
purpose = "A discarded record type argument forms references immediately and does not instantiate the class body."
clauses = ["temp.alias", "temp.deduct.type", "temp.inst"]
mode = "run"
result = 42
*/
template<class T> struct Box { static_assert(sizeof(T) == 0); };
template<class...> using Drop = void;
template<class T> using Probe = Drop<Box<T &>>;
template<class T, class = void> struct Pick { static constexpr int n = 20; };
template<class T> struct Pick<T, Probe<T>> { static constexpr int n = 22; };
int main() { return Pick<int>::n + Pick<void>::n; }
