/* cf-test
purpose = "Check access when naming a private variable template."
clauses = ["temp.arg.template", "class.access.general"]
mode = "diagnose"
code = "E.member.access"
years = [26]
*/
class Source {
  template <class> static constexpr int value = 42;
};
template <template <class> auto V> struct T {};
T<Source::value> bad; // cf-fail
