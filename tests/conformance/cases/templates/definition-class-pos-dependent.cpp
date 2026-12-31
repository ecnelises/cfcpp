/* cf-test
purpose = "Keep a local declaration in a class with a dependent base."
clauses = ["dcl.init"]
mode = "run"
result = 42
*/
template<class T> struct Base {};
template<class T> struct Stream : Base<T> {
  using pos_type = typename T::pos_type;
  pos_type seek() {
    pos_type fail(-1);
    return fail;
  }
};
struct Traits {
  using pos_type = long;
};
int main() { return 43 + Stream<Traits>{}.seek(); }
