/* cf-test
purpose = "An explicit class alignment cannot weaken the natural alignment."
clauses = ["dcl.align"]
mode = "diagnose"
code = "E.sema"
*/
struct alignas(1) V { // cf-fail
  int n;
};
