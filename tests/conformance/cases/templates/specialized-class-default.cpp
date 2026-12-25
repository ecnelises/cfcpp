/* cf-test
purpose = "A specialized class with an omitted default and an explicit argument list names the same static member."
clauses = ["temp.expl.spec", "temp.arg"]
mode = "run"
result = 42
*/
struct Number { int n; };
template<class T, class = void> struct Printer;
template<> struct Printer<Number> { static int convert(const Number &); };
int Printer<Number, void>::convert(const Number &value) { return value.n; }
int main() { Number n{42}; return Printer<Number>::convert(n); }
