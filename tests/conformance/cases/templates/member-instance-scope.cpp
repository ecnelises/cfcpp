/* cf-test
purpose = "A member function template of a class template inside a namespace can be specialized in the enclosing namespace."
clauses = ["temp.expl.spec", "temp.deduct.decl"]
mode = "run"
result = 42
*/
namespace N {
template<class T> struct S {
  template<class U> int f(U) { return 0; }
};
}
template<> template<> int N::S<int>::f<int>(int n) { return n; }
int main() { return N::S<int>{}.f(42); }
