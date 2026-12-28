/* cf-test
purpose = "Bind a dependent constant parameter of a concept template parameter."
clauses = ["temp.arg.template", "temp.param"]
years = [26]
mode = "run"
result = 42
*/
template <int N>
concept Answer = N == 42;
template <class T, template <T> concept C> constexpr bool Test = C<42>;
static_assert(Test<int, Answer>);
int main() { return 42; }
