/* cf-test
purpose = "Use a fold over concepts during constraint satisfaction."
clauses = ["temp.arg.template", "temp.variadic", "temp.constr.concept"]
mode = "run"
result = 42
years = [26]
*/
template <class>
concept Yes = true;
template <class T>
concept Four = sizeof(T) == 4;
template <template <class> concept... C>
  requires(C<int> && ...)
int f() {
  return 42;
}
int main() { return f<Yes, Four>(); }
