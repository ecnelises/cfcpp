/* cf-test
purpose = "Expand two type packs in the initializer of a member variable template."
clauses = ["temp.variadic", "temp.mem"]
mode = "run"
result = 42
*/
template<class... U> struct A {
  template<class... V>
  static constexpr int total = ((sizeof(U) + sizeof(V)) + ... + 30);
};
int main() { return A<int, short>::total<short, int>; }
