/* cf-test
purpose = "Apply a concept parameter to every type of a parameter pack."
clauses = ["temp.arg.template", "temp.variadic"]
mode = "run"
result = 42
years = [26]
*/
template <class T>
concept Four = sizeof(T) == 4;
template <template <class> concept C, C... T> int f(T... xs) {
  return (xs + ...);
}
int main() { return f<Four>(40, 2); }
