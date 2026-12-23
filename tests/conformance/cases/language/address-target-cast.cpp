/* cf-test
purpose = "Select the return type of an implicit function address in a static cast."
clauses = ["over.over","temp.deduct.funcaddr"]
mode = "run"
result = 42
*/
template <class T> T create() { return T(42); }
int main() {
  auto p = static_cast<int (*)()>(create);
  return p();
}
