/* cf-test
purpose = "Reject a storage class on a friend function."
clauses = ["class.friend", "dcl.stc"]
mode = "diagnose"
code = "E.friend.type"
years = [20, 23, 26]
*/
struct X {
  friend static int f(); // cf-fail
};
