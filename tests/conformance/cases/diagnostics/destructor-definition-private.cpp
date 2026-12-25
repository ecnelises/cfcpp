/* cf-test
purpose = "A destructor definition names a private member destructor even when no object is constructed."
clauses = ["class.dtor", "class.access"]
mode = "diagnose"
code = "E.member.access"
*/
struct Part {
private:
  ~Part() = default;
};
struct Owner {
  Part part;
  ~Owner() {} // cf-fail
};
