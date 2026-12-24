/* cf-test
purpose = "Select a viable overload using a concept argument."
clauses = ["temp.arg.template", "temp.constr.concept"]
mode = "run"
result = 42
years = [26]
*/
template <class T>
concept Four = sizeof(T) == 4;
template <template <class> concept C, class T> int f(T) { return 2; }
template <template <class> concept C, class T>
  requires C<T>
int f(T) {
  return 40;
}
int main() { return f<Four>(0) + f<Four>(0.0); }
