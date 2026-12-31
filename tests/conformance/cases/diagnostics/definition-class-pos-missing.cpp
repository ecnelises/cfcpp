/* cf-test
purpose = "Check the initializer of a local declared through a dependent alias."
clauses = ["dcl.init"]
mode = "diagnose"
code = "E.lookup.name"
*/
template<class T> struct Stream {
  using pos_type = typename T::pos_type;
  pos_type seek() {
    pos_type fail(missing()); // cf-fail
    return fail;
  }
};
struct Traits {
  using pos_type = long;
};
int main() { return 42; }
