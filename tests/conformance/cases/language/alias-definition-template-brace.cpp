/* cf-test
purpose = "Preserve a braced non-type argument in an elaborated class template-id."
clauses = ["dcl.typedef", "temp.arg.nontype"]
mode = "run"
result = 42
*/
struct N {
  int x;
};
template<N V> struct B {
  int get() { return V.x; }
};
template<class> using A = struct B<N{42}>;
int main() { return A<int>{}.get(); }
