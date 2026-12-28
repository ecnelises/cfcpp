/* cf-test
purpose = "Reject an ambiguous base conversion while forming a structural template argument."
clauses = ["temp.arg.nontype", "conv.mem"]
mode = "diagnose"
code = "E.member.conversion"
*/
struct Base {
  int x;
  int get() const { return x; }
};
struct Left : Base {};
struct Right : Base {};
struct Both : Left, Right {};
using Fn = int (Both::*)() const;
struct Slot {
  Fn f;
};
template<Slot S> struct Key {};
Key<Slot{static_cast<Fn>(&Base::get)}> obj; // cf-fail
