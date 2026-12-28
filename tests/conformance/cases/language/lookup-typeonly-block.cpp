/* cf-test
purpose = "Find a type alias in an outer block despite a nearer local variable."
clauses = ["basic.lookup.qual", "basic.lookup.unqual"]
mode = "run"
result = 42
*/
struct Tag {
  static int value() { return 42; }
};
int main() {
  using Ref = Tag;
  {
    bool Ref = false;
    return Ref::value() + Ref;
  }
}
