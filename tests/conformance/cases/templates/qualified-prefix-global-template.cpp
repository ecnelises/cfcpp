/* cf-test
purpose = "A function template body can declare a local with a globally disambiguated type."
clauses = ["basic.lookup.qual", "temp.res"]
mode = "run"
result = 42
*/
template<class> struct A {
  int x = 42;
};
template<class> int g() {
  ::template A<int> v;
  return v.x;
}
int main() { return g<int>(); }
