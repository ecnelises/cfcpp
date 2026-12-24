/* cf-test
purpose = "Use a concept with two type arguments."
clauses = ["temp.arg.template", "temp.param"]
mode = "run"
result = 42
years = [26]
*/
template <class T, class U>
concept Larger = sizeof(T) > sizeof(U);
template <template <class, class> concept C> int f() {
  return C<int, char> ? 42 : 1;
}
int main() { return f<Larger>(); }
