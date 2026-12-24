/* cf-test
purpose = "Forward a concept parameter as a template argument."
clauses = ["temp.arg.template", "temp.param"]
mode = "run"
result = 42
years = [26]
*/
template <class T>
concept Test = sizeof(T) == 2;
template <template <class> concept Q> int check() { return Q<short> ? 42 : 1; }
template <template <class> concept P> int f() { return check<P>(); }
int main() { return f<Test>(); }
