/* cf-test
purpose = "Preserve the other class and member specializations."
clauses = ["temp.expl.spec"]
mode = "run"
result = 42
*/
template<class T> struct A {
  template<class U> static constexpr int n = 0;
};
template<> template<> constexpr int A<int>::n<int> = 42;
int main() { return A<int>::n<int> + A<int>::n<char> + A<char>::n<int>; }
