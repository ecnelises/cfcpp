/* cf-test
purpose = "Substitute a dependent enum base in a for initializer."
clauses = ["stmt.pre", "stmt.for", "temp.inst"]
mode = "run"
result = 42
*/
template<class T> int answer() {
  for (enum : T{v = 42} i = v;;)
    return i;
}
int main() { return answer<short>(); }
