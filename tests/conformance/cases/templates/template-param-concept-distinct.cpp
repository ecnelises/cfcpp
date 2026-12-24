/* cf-test
purpose = "Keep concept and variable template parameters distinct."
clauses = ["temp.arg.template", "temp.over.link"]
mode = "run"
result = 42
years = [26]
*/
template <class> constexpr bool v = true;
template <class>
concept Yes = true;
template <template <class> auto V> int f() { return 2; }
template <template <class> concept C> int f() { return 40; }
int main() { return f<v>() + f<Yes>(); }
