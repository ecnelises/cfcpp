/* cf-test
purpose = "Match concept parameters that take a type and a constant."
clauses = ["temp.arg.template", "temp.param"]
mode = "run"
result = 42
years = [26]
*/
template <class T, int N>
concept SizeIs = sizeof(T) == N;
template <template <class, int> concept C> int f() {
  return C<int, 4> ? 42 : 1;
}
int main() { return f<SizeIs>(); }
