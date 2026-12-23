/* cf-test
purpose = "Select a partial specialization through a nested template-id."
clauses = ["temp.names","temp.spec.partial"]
mode = "run"
result = 42
[cxx20]
clauses = ["temp.names","temp.spec"]
*/
template <class T> struct A {};
template <class T> constexpr int number = 0;
template <class T> constexpr int number<A<A<T>>> = 42;
int main() { return number<A<A<int>>>; }
