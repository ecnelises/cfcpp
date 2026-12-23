/* cf-test
purpose = "Recover the referent type from a function reference result."
clauses = ["over.over","temp.deduct.funcaddr"]
mode = "run"
result = 42
*/
int object = 42;
template <class T> T &ref() { return object; }
int main() {
  int &(*p)() = &ref;
  return p();
}
