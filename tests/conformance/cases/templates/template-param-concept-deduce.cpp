/* cf-test
purpose = "Deduce a concept argument from a specialization."
clauses = ["temp.arg.template", "temp.deduct.type"]
mode = "run"
result = 42
years = [26]
*/
template <class>
concept Yes = true;
template <template <class> concept> struct Box {};
template <template <class> concept C> int f(Box<C>) { return C<char> ? 42 : 1; }
int main() { return f(Box<Yes>{}); }
