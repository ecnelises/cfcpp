/* cf-test
purpose = "Constrain the invented parameter of an abbreviated function."
clauses = ["temp.arg.template", "dcl.spec.auto"]
mode = "run"
result = 42
years = [26]
*/
template <class T>
concept Four = sizeof(T) == 4;
template <template <class> concept C> int f(C auto value) { return value; }
int main() { return f<Four>(42); }
