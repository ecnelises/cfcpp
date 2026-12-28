/* cf-test
purpose = "Distinguish structural arguments with equal representations and different class types."
clauses = ["temp.expl.spec", "temp.type", "temp.arg.nontype"]
mode = "run"
result = 42
*/
struct A {
  int x;
};
struct B {
  int x;
};
template<auto N> constexpr int v = 2;
template<> constexpr int v<A{1}> = 40;
int main() { return v<A{1}> + v<B{1}>; }
