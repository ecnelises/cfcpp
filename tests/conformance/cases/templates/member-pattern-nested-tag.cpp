/* cf-test
purpose = "Use an existing namespace tag inside a nested class with an unrelated alias."
clauses = ["dcl.type.elab"]
mode = "run"
result = 42
*/
struct S {};
template<class T> struct X {
  using Alias = T;
  struct Y {
    struct S *p;
  };
};
int main() {
  S s;
  X<int>::Y a{&s};
  return a.p ? 42 : 1;
}
