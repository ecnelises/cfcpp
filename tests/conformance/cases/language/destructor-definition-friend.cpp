/* cf-test
purpose = "Check a private member destructor from the befriended owner when defining its destructor."
clauses = ["class.dtor", "class.access"]
mode = "accept"
*/
struct Part {
private:
  ~Part() = default;
  friend struct Owner;
};
struct Owner {
  Part part;
  ~Owner() {}
};
