/* cf-test
purpose = "The parameter pack matched in a specialization supplies the call signature"
clauses = ["temp.deduct.type"]
mode = "run"
result = 42
*/
template <class... S> struct A;
template <class R, class... T> struct A<R(T...)> {
  R operator()(T... a) const { return (a + ...); }
};
int main() { return A<int(int, int)>{}(20, 22); }
