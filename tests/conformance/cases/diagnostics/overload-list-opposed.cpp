/* cf-test
purpose = "A promotion for one element cannot settle the opposite preference of another element in CWG 2492."
clauses = ["over.ics.list", "over.ics.rank"]
mode = "diagnose"
code = "E.overload.ambiguous"
*/
#include <initializer_list>
struct A { operator short() const; };
struct B { operator bool() const; };
void pick(std::initializer_list<int>);
void pick(std::initializer_list<bool>);
void use() { pick({A{}, B{}}); } // cf-fail
