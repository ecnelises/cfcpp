/* cf-test
purpose = "Evaluate a bound concept in a function body."
clauses = ["temp.arg.template", "temp.constr.concept"]
mode = "run"
result = 42
years = [26]
*/
template <class T>
concept Four = sizeof(T) == 4;
template <template <class> concept P> int f() {
  if constexpr (P<int>)
    return 42;
  else
    return 0;
}
int main() { return f<Four>(); }
