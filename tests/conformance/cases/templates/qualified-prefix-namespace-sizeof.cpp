/* cf-test
purpose = "Treat a namespace template-id as a type operand even with an explicit prefix."
clauses = ["basic.lookup.qual", "expr.sizeof"]
mode = "run"
result = 42
*/
namespace S {
template<class> struct A {
  int x = 42;
};
} // namespace S
int main() { return sizeof(S::template A<int>) == sizeof(int) ? 42 : 1; }
