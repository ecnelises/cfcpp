/* cf-test
purpose = "A local variable declared through a dependent type alias requires an accessible destructor."
clauses = ["class.dtor", "temp.inst"]
mode = "diagnose"
code = "E.member.access"
*/
template<class T> int create() {
  using A = T;
  A value{42}; // cf-fail
  return 42;
}
class Element {
public:
  explicit Element(int) {}
private:
  ~Element() = default;
};
int main() { return create<Element>(); }
