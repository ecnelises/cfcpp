/* cf-test
purpose = "Avoid instantiating a discarded concept-dependent operand."
clauses = ["temp.arg.template", "temp.constr.concept"]
mode = "run"
result = 42
years = [26]
*/
template <class>
concept No = false;
template <template <class> concept C, class T>
concept Check = C<T> && sizeof(typename T::bad) > 0;
static_assert(!Check<No, int>);
int main() { return 42; }
