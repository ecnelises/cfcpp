/* cf-test
purpose = "Before C++26 a destructor for a class with a virtual base cannot be declared constexpr."
clauses = ["dcl.constexpr","class.mi"]
mode = "diagnose"
code = "E.constexpr.virtual-base"
years = [20,23]
*/
struct V {};
struct X : virtual V {
  constexpr ~X() {} // cf-fail
};
