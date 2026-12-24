/* cf-test
purpose = "Select a concept by indexing its parameter pack."
clauses = ["temp.arg.template", "temp.variadic"]
mode = "run"
result = 42
years = [26]
*/
template <class>
concept Yes = true;
template <class>
concept No = false;
template <template <class> concept... C> int f() {
  return C...[1]<int> ? 42 : 1;
}
int main() { return f<No, Yes>(); }
