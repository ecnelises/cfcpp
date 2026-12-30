/* cf-test
purpose = "Substitute the underlying type from the function template."
clauses = ["stmt.label", "temp.inst"]
mode = "run"
result = 42
*/
template<class T> int f() {
  enum : T { A = 42 };
  return A;
}
int main() { return f<int>(); }
