/* cf-test
purpose = "Read a member pattern of an explicitly specialized enclosing class."
clauses = ["temp.mem"]
mode = "run"
result = 42
*/
template<class X> struct A;
template<> struct A<int> {
  template<class U> static constexpr int v = 0;
};
template<class U> constexpr int A<int>::v<U *> = 42;
int main() { return A<int>::v<char *> + A<int>::v<int>; }
