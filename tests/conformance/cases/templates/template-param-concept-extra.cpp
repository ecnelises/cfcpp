/* cf-test
purpose = "Honor an additional defaulted argument on a concept."
clauses = ["temp.arg.template", "temp.param"]
mode = "run"
result = 42
years = [26]
*/
template <class T, class U = T>
concept SameSize = sizeof(T) == sizeof(U);
template <template <class> concept P> int f() { return P<int> ? 42 : 1; }
int main() { return f<SameSize>(); }
