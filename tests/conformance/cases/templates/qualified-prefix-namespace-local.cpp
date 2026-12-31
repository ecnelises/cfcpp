/* cf-test
purpose = "A namespace-qualified template can introduce a block declaration with an explicit disambiguator."
clauses = ["basic.lookup.qual", "temp.names"]
mode = "run"
result = 42
*/
namespace S {
template<class> struct A {
  int x = 42;
};
} // namespace S
int main() {
  S::template A<int> v;
  return v.x;
}
