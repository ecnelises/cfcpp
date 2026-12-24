/* cf-test
purpose = "Constrain the return type with a concept parameter."
clauses = ["temp.arg.template", "dcl.spec.auto"]
mode = "run"
result = 42
years = [26]
*/
template <class T>
concept Four = sizeof(T) == 4;
template <template <class> concept C> C auto f() { return 42; }
int main() { return f<Four>(); }
