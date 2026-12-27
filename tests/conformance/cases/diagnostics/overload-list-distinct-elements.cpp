/* cf-test
purpose = "Different conversion functions cannot break a tie between two initializer lists."
clauses = ["over.ics.list", "over.ics.rank"]
mode = "diagnose"
code = "E.overload.ambiguous"
*/
#include <initializer_list>
struct Source {
  operator int() const;
  operator long() const;
};
void pick(std::initializer_list<int>);
void pick(std::initializer_list<long>);
void use(Source s) { pick({s}); } // cf-fail
