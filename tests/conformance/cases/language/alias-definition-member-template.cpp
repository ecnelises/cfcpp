/* cf-test
purpose = "Use the enclosing template parameter in an ordinary member alias."
clauses = ["dcl.typedef", "temp.inst"]
mode = "run"
result = 42
*/
template<class T> struct C {
  using A = struct {
    T x;
  };
  A v;
};
int main() {
  C<int> c{{42}};
  return c.v.x;
}
