/* cf-test
purpose = "Use a member alias declared below the function body."
clauses = ["dcl.init", "class.mem"]
mode = "run"
result = 42
*/
template<class T> struct Stream {
  long seek() {
    pos_type fail(-1);
    return fail;
  }
  using pos_type = typename T::pos_type;
};
struct Traits {
  using pos_type = long;
};
int main() { return 43 + Stream<Traits>{}.seek(); }
