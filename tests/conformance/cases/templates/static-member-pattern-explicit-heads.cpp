/* cf-test
purpose = "Consume both empty template heads for a member of a class template."
clauses = ["temp.expl.spec"]
mode = "run"
result = 42
*/
template<class> struct D {
  template<class T> static constexpr int n = 1;
};
using A = D<char>;
template<> template<> constexpr int D<char>::n<int> = 42;
int main() { return D<char>::n<int> + D<char>::n<long> - 1; }
