/* cf-test
purpose = "Keep block enumerator values separate across function specializations."
clauses = ["stmt.label", "temp.inst"]
mode = "run"
result = 42
*/
template<int N> int f() {
  enum : unsigned { A = N };
  return A;
}
int main() { return f<40>() + f<2>(); }
