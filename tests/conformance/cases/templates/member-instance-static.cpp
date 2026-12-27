/* cf-test
purpose = "A static member template specialization retains its declaration's storage class when explicitly instantiated."
clauses = ["temp.explicit", "temp.deduct.decl", "class.static.mfct"]
mode = "run"
result = 42
*/
struct Operations {
  template<class T> static T identity(T value) { return value; }
};
template int Operations::identity(int);
int main() {
  int (*p)(int) = &Operations::identity<int>;
  return p(42);
}
