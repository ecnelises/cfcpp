/* cf-test
purpose = "Instantiate an unnamed union alias in a class template."
clauses = ["class.union.anon", "temp.inst"]
mode = "run"
result = 42
*/
template<class T> struct C {
  using A = union {
    T x;
    long y;
  };
  A v;
};
int main() {
  C<int> c{{42}};
  return c.v.x;
}
