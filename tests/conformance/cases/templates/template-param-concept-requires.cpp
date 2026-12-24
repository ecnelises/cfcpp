/* cf-test
purpose = "Use a dependent concept in a requires clause."
clauses = ["temp.arg.template", "temp.constr.concept"]
mode = "run"
result = 42
years = [26]
*/
template <class T>
concept Four = sizeof(T) == 4;
template <template <class> concept C, class T>
  requires C<T>
int f(T n) {
  return n;
}
int main() { return f<Four>(42); }
