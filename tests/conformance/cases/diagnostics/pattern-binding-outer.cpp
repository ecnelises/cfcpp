/* cf-test
purpose = "A nested class must not bind a namespace alias hidden by an enclosing member function."
clauses = ["basic.lookup.unqual", "temp.res"]
mode = "diagnose"
code = "E.lookup.type"
*/
using Key = int;
template<class T> struct Outer {
  static int Key() { return 0; }
  struct Inner {
    Key data; // cf-fail
  };
};
int main() { return sizeof(Outer<int>::Inner) ? 42 : 1; }
