/* cf-test
purpose = "Repeat the receiver class name in a qualified member access."
clauses = ["class.qual"]
mode = "run"
result = 42
*/
struct C {
  int i = 42;
};
int main() { return C{}.C::C::i; }
