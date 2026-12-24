/* cf-test
purpose = "Evaluate the conjunction over an empty pack of concepts."
clauses = ["temp.arg.template", "temp.variadic"]
mode = "run"
result = 42
years = [26]
*/
template <template <class> concept... C> int f() {
  return (C<int> && ...) ? 42 : 1;
}
int main() { return f<>(); }
