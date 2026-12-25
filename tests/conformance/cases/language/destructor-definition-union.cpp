/* cf-test
purpose = "A user-provided union destructor has no implicit call to a variant destructor."
clauses = ["class.dtor", "class.union"]
mode = "accept"
*/
struct Part { ~Part() = delete; };
union Data {
  int n;
  Part part;
  ~Data() {}
};
