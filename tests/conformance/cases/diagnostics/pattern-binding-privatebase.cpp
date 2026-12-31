/* cf-test
purpose = "A public type alias reached via private inheritance is not an accessible binding."
clauses = ["class.access.base", "temp.res"]
mode = "diagnose"
code = "E.member.access"
*/
struct Base { using Key = int; };
struct Hidden : private Base {};
template<class T> struct Model {
  using Value = Hidden::Key; // cf-fail
  Value value;
};
int main() { return Model<char>{42}.value; }
