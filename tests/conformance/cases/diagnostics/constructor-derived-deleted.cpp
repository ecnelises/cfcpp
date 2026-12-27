/* cf-test
purpose = "A deleted copy constructor still wins over a constructor requiring a conversion function on the derived source."
clauses = ["over.match.ctor", "over.ics.rank", "class.copy.ctor"]
mode = "diagnose"
code = "E.overload.deleted"
*/
struct Base {
  Base(int);
  Base(const Base &) = delete;
};
struct Derived : Base {
  operator int() const;
};
Base copy(const Derived &source) {
  return Base(source); // cf-fail
}
