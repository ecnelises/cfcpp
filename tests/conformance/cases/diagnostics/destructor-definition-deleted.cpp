/* cf-test
purpose = "Defining an unused destructor requires the destructors of member array elements."
clauses = ["class.dtor", "dcl.array"]
mode = "diagnose"
code = "E.dtor.deleted"
*/
struct Part { ~Part() = delete; };
struct Owner {
  Part members[2];
  ~Owner() {} // cf-fail
};
