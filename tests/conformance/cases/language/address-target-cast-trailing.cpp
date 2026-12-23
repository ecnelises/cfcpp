/* cf-test
purpose = "Deduce a trailing return type when casting an explicit function address."
clauses = ["over.over","temp.deduct.funcaddr"]
mode = "run"
result = 42
*/
template <class T> auto get() -> T { return T(42); }
int main() {
  auto p = static_cast<int (*)()>(&get);
  return p();
}
