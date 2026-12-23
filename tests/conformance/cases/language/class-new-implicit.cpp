/* cf-test
purpose = "Call implicitly declared allocation functions without a standard header."
clauses = ["basic.stc.dynamic","new.delete.single"]
mode = "run"
result = 42
hosted = true
*/
int main() {
  auto p = ::operator new(4);
  ::operator delete(p);
  return 42;
}
