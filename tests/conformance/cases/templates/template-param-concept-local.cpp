/* cf-test
purpose = "Use a concept parameter as a placeholder constraint."
clauses = ["temp.arg.template", "dcl.spec.auto"]
mode = "run"
result = 42
years = [26]
*/
template <class T>
concept Four = sizeof(T) == 4;
template <template <class> concept C> int f() {
  C auto value = 42;
  return value;
}
int main() { return f<Four>(); }
