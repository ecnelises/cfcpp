/* cf-test
purpose = "A member initializer can request a subsequently defined function template."
clauses = ["temp.inst", "class.base.init"]
mode = "run"
result = 42
*/
struct S {
  int value = 42;
};
template<class T> int leaf(T);
template<class T> struct Data {
  int i = leaf(T{});
};
int use() { return Data<S>{}.i; }
template<class T> int leaf(T t) { return t.value; }
int main() { return use(); }
