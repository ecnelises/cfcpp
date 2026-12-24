/* cf-test
purpose = "Evaluate a bound concept at two different types."
clauses = ["temp.arg.template", "temp.constr.concept"]
mode = "run"
result = 42
years = [26]
*/
template <class T>
concept Four = sizeof(T) == 4;
template <template <class> concept C> struct Test {
  static_assert(C<int>);
  static_assert(!C<char>);
};
int main() {
  Test<Four> t;
  return 42;
}
