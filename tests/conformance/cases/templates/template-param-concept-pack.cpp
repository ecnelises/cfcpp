/* cf-test
purpose = "Fold over a pack of concept template parameters."
clauses = ["temp.arg.template", "temp.variadic", "temp.constr.concept"]
mode = "run"
result = 42
years = [26]
*/
template <class>
concept Yes = true;
template <class T>
concept Four = sizeof(T) == 4;
template <template <class> concept... C> int f() {
  return (C<int> && ...) ? 42 : 1;
}
int main() { return f<Yes, Four>(); }
