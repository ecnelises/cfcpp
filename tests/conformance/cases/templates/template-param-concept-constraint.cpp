/* cf-test
purpose = "Use a concept parameter in a type constraint."
clauses = ["temp.arg.template", "temp.constr.decl"]
mode = "run"
result = 42
years = [26]
*/
template <class T>
concept Four = sizeof(T) == 4;
template <template <class> concept C, C T> int f(T n) { return n; }
int main() { return f<Four>(42); }
