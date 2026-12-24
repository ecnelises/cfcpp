/* cf-test
purpose = "Pass a bound variable template to another function template."
clauses = ["temp.arg.template", "temp.arg.explicit"]
mode = "run"
result = 42
years = [26]
*/
template <class> constexpr int value = 42;
template <template <class> auto W> int g() { return W<char>; }
template <template <class> auto V> int f() { return g<V>(); }
int main() { return f<value>(); }
