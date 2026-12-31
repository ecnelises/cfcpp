/* cf-test
purpose = "Deduce a class template specialization in a namespace."
clauses = ["temp.deduct.type"]
mode = "run"
result = 42
*/
namespace ns {
template<class> struct S {
  int m;
};
} // namespace ns
template<class M, class T> int choose(M ns::S<T>::*) { return 42; }
int main() { return choose(&ns::S<char>::m); }
