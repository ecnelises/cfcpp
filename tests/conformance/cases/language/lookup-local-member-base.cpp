/* cf-test
purpose = "Inherited fields of a local class are found before variables of the enclosing block"
clauses = ["basic.lookup.unqual", "class.member.lookup"]
mode = "run"
result = 42
*/
struct Base { int n; };
int f(int n) {
  struct Derived : Base {
    int read() { return n; }
  } d{{42}};
  return d.read();
}
int main() { return f(0); }
