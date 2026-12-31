/* cf-test
purpose = "A globally disambiguated template can be the defining type of an alias."
clauses = ["basic.lookup.qual", "temp.names"]
mode = "run"
result = 42
*/
template<class> struct A {
  int x = 42;
};
using U = ::template A<int>;
int main() { return U{}.x; }
