/* cf-test
purpose = "Apply an inner default to a concept template parameter."
clauses = ["temp.arg.template", "temp.param"]
mode = "run"
result = 42
years = [26]
*/
template <class T>
concept Four = sizeof(T) == 4;
template <template <class = int> concept C> int f() { return C<> ? 42 : 1; }
int main() { return f<Four>(); }
