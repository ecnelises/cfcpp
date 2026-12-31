/* cf-test
purpose = "A disambiguated global template-id remains a type operand of sizeof."
clauses = ["basic.lookup.qual", "expr.sizeof"]
mode = "run"
result = 42
*/
template<class> struct A {
  int x = 42;
};
int main() { return sizeof(::template A<int>) == sizeof(int) ? 42 : 1; }
