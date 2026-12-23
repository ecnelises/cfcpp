/* cf-test
purpose = "The C++20 and C++23 constexpr rules exclude constructors with virtual bases."
clauses = ["dcl.constexpr","class.mi"]
mode = "diagnose"
code = "E.constexpr.virtual-base"
years = [20,23]
*/
struct V {};
struct X : virtual V {
  constexpr X() {} // cf-fail
};
