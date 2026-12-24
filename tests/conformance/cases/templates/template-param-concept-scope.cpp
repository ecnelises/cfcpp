/* cf-test
purpose = "Prefer the argument concept over the global declaration of the same name."
clauses = ["temp.arg.template", "basic.lookup.unqual"]
mode = "run"
result = 42
years = [26]
*/
template <class>
concept C = false;
template <class>
concept Yes = true;
template <template <class> concept C> int f() { return C<int> ? 42 : 1; }
int main() { return f<Yes>(); }
