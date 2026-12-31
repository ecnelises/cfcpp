/* cf-test
purpose = "Prefer a specific qualified class template and member type."
clauses = ["temp.deduct.partial"]
mode = "run"
result = 42
*/
namespace ns {
template<class> struct S {
  int m;
};
} // namespace ns
template<class M, class T> int choose(M T::*) { return 1; }
template<class T> int choose(int ns::S<T>::*) { return 42; }
int main() { return choose(&ns::S<char>::m); }
