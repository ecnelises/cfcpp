/* cf-test
purpose = "Bind a member of a namespace-qualified specialization."
clauses = ["temp.expl.spec", "basic.lookup.qual"]
mode = "run"
result = 42
*/
namespace N {
template<class T> struct A {
  int operator*() { return 0; }
};
} // namespace N
template<> int N::A<int>::operator*() { return 42; }
int main() { return *N::A<int>{}; }
