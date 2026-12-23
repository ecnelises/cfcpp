/* cf-test
purpose = "Retain private access for a separately defined member template."
clauses = ["temp.mem","class.access"]
mode = "diagnose"
code = "E.member.access"
*/
class X {
  template <class T> int hidden(T);
};
template <class U> int X::hidden(U u) { return u; }
int main() {
  X x;
  return x.hidden(42); // cf-fail
}
