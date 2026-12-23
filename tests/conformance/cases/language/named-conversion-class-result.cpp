/* cf-test
purpose = "Access a member of the class prvalue returned by the named conversion."
clauses = ["expr.ref","class.conv.fct"]
mode = "run"
result = 42
hosted = false
*/
struct Num {
  int data;
};
struct X {
  operator Num() const { return Num{42}; }
};
int main() {
  X x;
  return x.operator Num().data;
}
