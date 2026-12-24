/* cf-test
purpose = "Use a concept name and a type in a single constrained argument list."
clauses = ["temp.arg.template", "temp.constr.concept"]
mode = "run"
result = 42
years = [26]
*/
template <class T>
concept Four = sizeof(T) == 4;
template <template <class> concept P, P T> struct A {
  T n;
};
int main() { return A<Four, int>{42}.n; }
