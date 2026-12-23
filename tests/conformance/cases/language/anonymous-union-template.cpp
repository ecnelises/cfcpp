/* cf-test
purpose = "Lay out a dependent anonymous union variant at instantiation."
clauses = ["class.union.anon","temp.inst"]
mode = "run"
result = 42
*/
template <class T> struct S {
  int tag;
  union {
    int i;
    T t;
  };
};
int main() {
  S<long> a{.tag = 2, .t = 40};
  return a.tag + a.t;
}
