/* cf-test
purpose = "Substitute an enumerator value before incrementing it."
clauses = ["stmt.label", "temp.inst"]
mode = "run"
result = 42
*/
template<int I> int f() {
  enum : unsigned char { A = I, B };
  return B;
}
int main() { return f<41>(); }
