/* cf-test
purpose = "Recognize a braced conversion marked with a redundant namespace template prefix."
clauses = ["basic.lookup.qual", "expr.type.conv"]
mode = "run"
result = 42
*/
namespace S {
template<class> struct A {
  int x = 42;
};
} // namespace S
int main() { return S::template A<int>{}.x; }
